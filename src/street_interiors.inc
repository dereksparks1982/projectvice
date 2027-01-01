// Derived from the draft only for street play. Doors are closed collision cells
// until F moves the player between their two landings.
unordered_map<int,int> roofIds;
unordered_map<int,V> doorAxes;
unordered_set<int> booths;
bool phoneOpen=false;
int callingFrom=-1,deliveryTo=-1,ringing=-1;
double nextCall=0,ringUntil=0;

int streetKey(V p)const{
 return p.x<0||p.x>=MX||p.y<0||p.y>=MY?-1:terrainKey(p);
}
V cellCenter(int key)const{
 int width=MX/TerrainCell;
 return {double(key%width*TerrainCell+16),double(key/width*TerrainCell+16)};
}
int roofAt(V p)const{
 auto i=roofIds.find(streetKey(p));
 return i==roofIds.end()?0:i->second;
}
void prepareInteriors(){
 roofIds.clear();doorAxes.clear();booths.clear();
 phoneOpen=false;callingFrom=deliveryTo=ringing=-1;nextCall=s.time+12;
 unordered_set<int> floors,walls;
 for(auto &a:world.objects){
  int key=terrainKey(a.p);
  if(floorTool(a.type))floors.insert(key);
  if(a.type==WallPanel||a.type==WindowPanel)walls.insert(key);
  if(a.type==DoorFrame)doorAxes[key]=directions[(a.owner+1)%4];
  if(a.type==PhoneBooth)booths.insert(key);
 }
 for(int key:walls)floors.erase(key);
 for(auto &[key,axis]:doorAxes){
  floors.erase(key);
  V p=cellCenter(key);
  if(walls.count(streetKey(p+V{0,32}))&&walls.count(streetKey(p-V{0,32})))axis={1,0};
  else if(walls.count(streetKey(p+V{32,0}))&&walls.count(streetKey(p-V{32,0})))axis={0,1};
  buildingEdits.insert(key);
 }
 // Adjacent floor cells and rooms joined by an internal door share one roof.
 for(int key:floors)roofIds[key]=0;
 int id=0;
 vector<int> region;
 while(!floors.empty()){
  region.assign(1,*floors.begin());floors.erase(region.front());
  bool sealed=true,entrance=false;
  for(size_t i=0;i<region.size();i++){
   V p=cellCenter(region[i]);
   for(V d:directions){
    int next=streetKey(p+d*32);
    if(walls.count(next))continue;
    auto door=doorAxes.find(next);
    if(door!=doorAxes.end()){
     if(door->second.dot(d)==0)continue;
     next=streetKey(p+d*64);
     if(!roofIds.count(next)){entrance=true;continue;}
    }
    if(floors.erase(next))region.push_back(next);
    else if(!roofIds.count(next))sealed=false;
   }
  }
  int roof=sealed&&entrance?++id:0;
  for(int key:region)roofIds[key]=roof;
 }
}
bool useDoor(){
 auto &p=me();
 V here=cellCenter(terrainKey(p.p));
 for(V d:directions){
  auto door=doorAxes.find(streetKey(here+d*32));
  if(door==doorAxes.end()||door->second.dot(d)==0)continue;
  for(auto &v:parking)if((v.p-p.p).len()<(here+d*32-p.p).len()&&openAt((p.p+v.p)*.5))return false;
  V target=here+d*64;
  if(!walk(target)){note("DOOR BLOCKED");return true;}
  p.p=target;p.a=atan2(d.y,d.x);ttl=0;return true;
 }
 return false;
}
string streetBearing(int key){
 V d=cellCenter(key)-me().p;
 return to_string(int(round(abs(d.x)/32)))+(d.x<0?" WEST  ":" EAST  ")+
        to_string(int(round(abs(d.y)/32)))+(d.y<0?" NORTH":" SOUTH");
}
void phoneCall(int key){
 phoneOpen=false;
 if(key=='1'){
  int spot=-1;double nearest=256;
  for(int roadKey:roadEdits){
   V p=cellCenter(roadKey);double d=(p-me().p).len();
   if(d<40||d>=nearest||!openAt(p,14))continue;
   if(any_of(parking.begin(),parking.end(),[&](auto &v){return samePlace(v.p,p,64);}))continue;
   nearest=d;spot=roadKey;
  }
  if(spot<0){note("DISPATCH / NO CLEAR ROAD NEARBY");return;}
  auto cab=find_if(parking.begin(),parking.end(),[](auto &v){return v.cab;});
  if(cab==parking.end())parking.push_back({ParkedCar,cellCenter(spot),0,0,0,true});
  else{cab->p=cellCenter(spot);cab->speed=0;}
  note("CAB READY / "+streetBearing(spot)+" / F TO DRIVE",6);return;
 }
 if(key=='2'){
  const Prop *closest=nullptr;
  for(auto &a:world.objects)if(facilityTool(a.type)&&
   (!closest||(a.p-me().p).len()<(closest->p-me().p).len()))closest=&a;
  if(!closest){note("INFORMANT / NO LOCAL LEADS");return;}
  note(string("TIP / ")+brushes[closest->type]+" / "+streetBearing(terrainKey(closest->p)),6);return;
 }
 if(deliveryTo<0){
  for(int booth:booths)if(booth!=callingFrom&&openAt(cellCenter(booth))&&
    (deliveryTo<0||(cellCenter(booth)-me().p).len()<(cellCenter(deliveryTo)-me().p).len()))deliveryTo=booth;
 }
 if(deliveryTo<0){note("NO JOB / PLACE A SECOND PHONE");return;}
 note("RELAY THE MESSAGE / PHONE "+streetBearing(deliveryTo),7);
}
void checkIncomingCall(){
 if(ringing>=0&&s.time>=ringUntil)ringing=-1;
 if(booths.size()<2||mounted>=0||deliveryTo>=0||s.time<nextCall)return;
 nextCall=s.time+2;
 double nearest=128;
 for(int key:booths){
  V q=cellCenter(key);double distance=(me().p-q).len();
  if(distance<nearest&&openAt(q)){nearest=distance;ringing=key;}
 }
 if(ringing>=0){ringUntil=s.time+10;nextCall=s.time+60;tone=1;}
}
void streetInteract(){
 if(mounted>=0){note("F TO EXIT FIRST");return;}
 V p=me().p;
 int phone=-1;double nearest=48;
 V here=cellCenter(terrainKey(p));
 for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){
  V q=here+V{x*32.,y*32.};int key=streetKey(q);
  double d=(q-p).len();
  if(booths.count(key)&&d<nearest&&openAt(q)&&openAt((p+q)*.5)&&roofAt(q)==roofAt(p)){phone=key;nearest=d;}
 }
 int speaker=-1;
 for(auto &r:riders)if(r.type==Walker||r.type==PatrolFoot){
  double d=(r.p-p).len();
  if(d<nearest&&openAt((p+r.p)*.5)&&roofAt(r.p)==roofAt(p)){speaker=r.type;nearest=d;}
 }
 if(speaker>=0){note(speaker==PatrolFoot?"OFFICER / KEEP THE CROSSWALK CLEAR":"LOCAL / TRY THE BLUE PHONES FOR WORK");return;}
 if(phone<0){note("MOVE CLOSER TO A PERSON OR PHONE");return;}
 if(phone==deliveryTo){deliveryTo=-1;me().money+=5;note("MESSAGE DELIVERED / +$5");return;}
 callingFrom=phone;
 if(phone==ringing){ringing=-1;phoneCall('3');return;}
 ringing=-1;phoneOpen=true;ttl=0;
}
