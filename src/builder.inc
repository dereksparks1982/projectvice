double visit=0;
string visitName;
bool club(){return samePlace(me().p,routines[1][4].p,68);}
bool nightOut(){return me().car<0&&!afloat()&&!file().stars&&(club()||samePlace(me().p,routines[0][4].p,68));}
bool available(int who){
 auto &n=s.fight.people[48+who];
 return n.hp>0&&n.scared<=0&&samePlace(n.p,routines[who][4].p,85);
}
void spendNight(){
 view=0;if(!nightOut())return;
 int cost=club()?15:40;
 if(me().money<cost){note("NOT ENOUGH CASH");return;}
 int who=club();
 if(!available(who)){note("CONTACT UNAVAILABLE   /   TRY LATER");return;}
 driver().contact[who]=true;
 me().money-=cost;visit=2.2;visitName=club()?"THE BLUE ROOM":"PALM COURT";
 bag().adrenaline=100;
}
int brush=0,operatorId=0,price=5,editMode=EditPaint,editLayer=0,selected=-1;
int brushRadius=0,paletteTop=0,editZoom=0;
bool outlineGuide=false;
ReferenceImage reference;
V referenceCenter;
double referenceWidth=5000;
bool referenceVisible=false;
double editorScale()const{return 1./(1<<editZoom);}
int maxZoom()const{return terrainOnly?10:5;}
void overview(){camera={MX*.5,MY*.5};editZoom=maxZoom();}
unsigned editVisible=15;
bool typing=false,editAnchorSet=false,editPlay=false;
bool editDragging=false,editDragRecorded=false,editDragErase=false;
bool importConfirm=false;
bool cityConfirm=false;
int cityPreset=0;
V cityAnchor;
bool pendingErase=false;
V editDragLast;
string filter;
V editAnchor;
vector<V> editPolygon,pendingWater;
bool wipeConfirm=false;
// Campaign state set aside while the blank map runs on a disposable copy.
shared_ptr<State> held;
vector<int> palette(){
 vector<int> list;
 for(int i=0;i<ToolsCount;i++)if(string(brushes[i]).find(filter)!=string::npos)list.push_back(i);
 return list;
}
int propLayer(int type){return terrainProp(type)||type==RoadPaint?0:type==Pine||type==ClearNature?1:type==Rock||type==TownBuilding?2:type<=Paving?0:type<=Flower?1:type<=Lamp?2:3;}
bool vegetationBrush(int type){return type==Palm||type==Pine||type==Bush||type==Flower;}
bool layerShown(int type){return editVisible&(1u<<propLayer(type));}
bool editCanvas(){return mouse.at.x>=184&&mouse.at.x<744&&mouse.at.y>=40&&mouse.at.y<458;}
const Prop* service(int kind){
 static const Prop publicPump{FuelPoint,{},0,5};
 if(kind==FuelPoint)for(auto p:fuelStops)if(!builderWorld()&&samePlace(p,me().p,100))return &publicPump;
 for(auto &a:world.objects)if(a.type==kind&&samePlace(a.p,me().p,74)&&clear(me().p,a.p))return &a;
 return nullptr;
}
bool customService(){
 if(me().car>=0){
  auto *a=service(FuelPoint);if(!a)return false;
  if(abs(car().v)>8){note("STOP AT THE PUMP");return true;}
  auto &tank=s.coast.fuel[me().car];int cost=min(me().money,int(ceil((100-tank)/a->price)));
  tank=min(100.,tank+cost*a->price);me().money-=cost;
  note(string(operators[a->owner])+"   /   GAS -"+money(cost));return true;
 }
 if(!afloat()&&service(Clinic)){
  if(belt().hp==100||me().money<10){note("NEED $10 AND MISSING HEALTH");return true;}
  me().money-=10;belt().hp=100;note("FIRST AID   -$10");return true;
 }
 return false;
}
vector<Prop> draft,editOriginal;
vector<vector<Prop>> history,future;
string editStatus;
Flight flight;
double rotor=0;
void editCheckpoint(){
 if(history.size()>=64)history.erase(history.begin());
 history.push_back(draft);future.clear();
}
void startEdit(){
 mouse.cancel();view=8;filter.clear();typing=false;editAnchorSet=false;editDragging=false;editDragRecorded=false;pendingWater.clear();importConfirm=false;cityConfirm=false;wipeConfirm=false;
 if(editPlay){editPlay=false;editStatus="BACK FROM PLAYTEST";return;}
 draft=world.objects;editOriginal=world.objects;history.clear();future.clear();selected=-1;editStatus="DRAFT";
 applyTerrain(draft);
}
V spot(){
 V q=camera+(mouse.at-center)*(1/editorScale());
 return {floor(q.x/32)*32+16,floor(q.y/32)*32+16};
}
int propAt(V q,bool sameLayer=false){
 int mask=-1;
 for(int i=int(draft.size())-1;i>=0;i--)
  if(draft[i].type!=WorldWipe&&layerShown(draft[i].type)&&(!sameLayer||(terrainProp(draft[i].type)==terrainProp(brush)&&(draft[i].type==RoadPaint)==(brush==RoadPaint)&&(draft[i].type==ClearNature)==(brush==ClearNature)&&(draft[i].type==TownBuilding)==(brush==TownBuilding)&&propLayer(draft[i].type)==propLayer(brush)))&&samePlace(draft[i].p,q,3)){
   if(!sameLayer&&draft[i].type==ClearNature){if(mask<0)mask=i;continue;}
   return i;
  }
 return mask;
}
bool cityBuildingBlocked(V q){
 if(!openAt(q,16)||baseSurface(q)==SurfaceHard)return true;
 if(!terrainOnly)for(auto &h:s.h)if(samePlace(h.p,q,64))return true;
 for(int j=0;j<s.count;j++)if((!worldWiped||s.cars[j].owner>=0||occupied(j))&&samePlace(s.cars[j].p,q,75))return true;
 if(!builderWorld())for(int j=0;j<crowd;j++)if(samePlace(s.fight.people[j].p,q,40))return true;
 return false;
}
bool editOne(V q,bool erase){
 if(q.x<0||q.y<0||q.x>=MX||q.y>=MY)return false;
 if(!layerShown(brush)){editStatus="LAYER LOCKED";return false;}
 int hit=propAt(q,true);
 if(erase){
  if(hit>=0){draft.erase(draft.begin()+hit);selected=-1;return true;}
  if(brush==LandPaint&&land(q)&&draft.size()<20000){draft.push_back({WaterPaint,q,0,5});return true;}
  if(vegetationBrush(brush)&&draft.size()<20000){
   for(auto &a:draft)if(a.type==ClearNature&&samePlace(a.p,q,3))return false;
   draft.push_back({ClearNature,q,0,5});return true;
  }
  return false;
 }
 if(brush>=Dealer&&brush<=Clinic&&!openAt(q)){editStatus="NEED OPEN LAND";return false;}
 if(brush==TownBuilding&&hit<0){
  if(cityBuildingBlocked(q)){editStatus="BUILDING NEEDS CLEAR GROUND";return false;}
  for(auto &a:draft)if(a.type!=WorldWipe&&!terrainProp(a.type)&&a.type!=ClearNature&&a.type!=TownBuilding&&
   samePlace(a.p,q,a.type>=Dealer&&a.type<=Clinic?96:32)){
   editStatus="BUILDING NEEDS CLEAR GROUND";return false;
  }
 }
 if(draft.size()>=20000&&hit<0){editStatus="LAYER FULL";return false;}
 if(hit>=0)draft.erase(draft.begin()+hit);
 draft.push_back({brush,q,operatorId,price});selected=int(draft.size())-1;editLayer=propLayer(brush);editVisible|=1u<<editLayer;return true;
}
bool waterHazard(const vector<V> &cells){
 for(auto q:cells){
  if(q.x<0||q.x>=MX||q.y<0||q.y>=MY)continue;
  if(!worldWiped&&q.y>=shoreY&&terrain(q).street)return true;
  if(!builderWorld()&&q.y<shoreY&&land(q)){
   if(mainlandStreet(q,112))return true;
  }
  if(!worldWiped)for(auto &s:sites)if(s.r.covers(q,32))return true;
  for(auto &a:draft)if(a.type!=WorldWipe&&!terrainProp(a.type)&&a.type!=ClearNature&&samePlace(a.p,q,32))return true;
 }
 return false;
}
bool roadHazard(const vector<V> &cells){
 for(auto q:cells){
  if(!worldWiped)for(auto &s:sites)if(s.r.covers(q,32))return true;
  for(auto &a:draft)if(a.type!=WorldWipe&&a.type>Paving&&!terrainProp(a.type)&&a.type!=RoadPaint&&a.type!=ClearNature&&samePlace(a.p,q,32))return true;
 }
 return false;
}
void editCells(vector<V> cells,bool erase=false,bool confirmed=false){
 if(cells.empty())return;
 unordered_set<int> visited;
 vector<V> unique;unique.reserve(cells.size());
 for(auto q:cells)if(q.x>=0&&q.x<MX&&q.y>=0&&q.y<MY&&visited.insert(terrainKey(q)).second)unique.push_back(q);
 cells.swap(unique);
 if(cells.empty())return;
 bool hazardous=!erase?((brush==WaterPaint&&waterHazard(cells))||(brush==RoadPaint&&roadHazard(cells))):
  (brush==LandPaint&&waterHazard(cells));
 if(!confirmed&&hazardous){
  pendingWater=move(cells);editDragging=false;
  pendingErase=erase;
  editStatus=erase?"ERASE LAND UNDER OBJECT: Y YES N NO":
   brush==WaterPaint?"WATER UNDER ROAD/OBJECT: Y YES N NO":"ROAD UNDER OBJECT: Y YES N NO";return;
 }
 if(!erase||brush==LandPaint||vegetationBrush(brush)){
  unordered_set<int> added;
  for(auto q:cells)if(q.x>=0&&q.x<MX&&q.y>=0&&q.y<MY&&propAt(q,true)<0)added.insert(terrainKey(q));
  if(draft.size()+added.size()>20000){editStatus="LAYER FULL";return;}
 }
 bool checkpointed=!editDragging||!editDragRecorded;
 if(checkpointed)editCheckpoint();
 bool changed=false;
 for(auto q:cells)changed=editOne(q,erase)||changed;
 if(!changed){if(checkpointed){draft=move(history.back());history.pop_back();}return;}
 if(editDragging)editDragRecorded=true;
 applyTerrain(draft);
 editStatus=erase?"ERASED":"UNSAVED";
}
vector<V> brushCells(V q){
 vector<V> out;
 for(int y=-brushRadius;y<=brushRadius;y++)for(int x=-brushRadius;x<=brushRadius;x++)
  if(x*x+y*y<=brushRadius*brushRadius)out.push_back(q+V{x*32.,y*32.});
 return out;
}
vector<V> editStroke(V a,V z,bool boxFill){
 int ax=(int(a.x)-16)/32,ay=(int(a.y)-16)/32,bx=(int(z.x)-16)/32,by=(int(z.y)-16)/32;
 vector<V> out;
 if(boxFill){
  int cells=(abs(bx-ax)+1)*(abs(by-ay)+1);
  if(cells>4096){editStatus="BOX TOO LARGE";return out;}
  for(int y=min(ay,by);y<=max(ay,by);y++)for(int x=min(ax,bx);x<=max(ax,bx);x++)out.push_back({x*32.+16,y*32.+16});
 }else{
  int x=ax,y=ay,dx=abs(bx-ax),sx=ax<bx?1:-1,dy=-abs(by-ay),sy=ay<by?1:-1,error=dx+dy;
  for(;;){out.push_back({x*32.+16,y*32.+16});if(x==bx&&y==by)break;int e=2*error;if(e>=dy){error+=dy;x+=sx;}if(e<=dx){error+=dx;y+=sy;}}
 }
 return out;
}
vector<V> expandedStroke(V a,V z){
 auto line=editStroke(a,z,false);
 if(!brushRadius)return line;
 vector<V> result;
 for(auto p:line){
  auto area=brushCells(p);
  if(result.size()+area.size()>250000){editStatus="STROKE TOO LARGE";return {};}
  result.insert(result.end(),area.begin(),area.end());
 }
 return result;
}
 vector<V> polygonCells(){
  vector<V> result;
  if(editPolygon.size()<3){editStatus="POLYGON NEEDS 3 POINTS";return result;}
  double minX=MX,maxX=0,minY=MY,maxY=0;
  for(auto p:editPolygon){minX=min(minX,p.x);maxX=max(maxX,p.x);minY=min(minY,p.y);maxY=max(maxY,p.y);}
  int x0=max(0,int(minX)/32),x1=min(MX/32-1,int(maxX)/32);
  int y0=max(0,int(minY)/32),y1=min(MY/32-1,int(maxY)/32);
  if((x1-x0+1)*(y1-y0+1)>20000){editStatus="POLYGON TOO LARGE";return result;}
  Clipper2Lib::Path64 polygon;
  for(auto p:editPolygon)polygon.emplace_back(int64_t(p.x),int64_t(p.y));
  for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
   V p{x*32.+16,y*32.+16};
   auto relation=Clipper2Lib::PointInPolygon(Clipper2Lib::Point64(int64_t(p.x),int64_t(p.y)),polygon);
   bool inside=relation==Clipper2Lib::PointInPolygonResult::IsInside;
   if(relation==Clipper2Lib::PointInPolygonResult::IsOn){
    for(size_t i=0,j=editPolygon.size()-1;i<editPolygon.size();j=i++){
     V a=editPolygon[i],b=editPolygon[j];
     if((a.y>p.y)!=(b.y>p.y)&&p.x<(b.x-a.x)*(p.y-a.y)/(b.y-a.y)+a.x)inside=!inside;
    }
   }
   if(inside)result.push_back(p);
  }
  if(result.empty())editStatus="POLYGON EMPTY";
  return result;
 }
string editorExport(){
 const char *home=getenv("HOME");
 return string(home&&*home?home:".")+"/Documents/ProjectVice/Peninsula-City.pvmap";
}
string referencePath(){
 const char *home=getenv("HOME");
 return string(home&&*home?home:".")+"/Documents/ProjectVice/Key-West-reference.bmp";
}
bool loadReference(const string &path){
 ReferenceImage image;
 if(!readReferenceBmp(path,image)){editStatus="REFERENCE MISSING OR INVALID BMP";return false;}
 reference=move(image);referenceCenter=camera;referenceVisible=true;
 editStatus="REFERENCE LOADED / N TO HIDE";return true;
}
bool importDraft(const string &path){
 if(!filesystem::exists(path)){editStatus="IMPORT FILE NOT FOUND";return false;}
 Canvas incoming;
 if(!incoming.read(path)){editStatus="INVALID MAP FILE";return false;}
 editCheckpoint();draft=move(incoming.objects);applyTerrain(draft);
 selected=-1;editAnchorSet=false;editPolygon.clear();editStatus="IMPORTED / U TO UNDO";
 return true;
}
bool saveDraft(bool leave){
 // Keep the last map from before a wipe beside the world file.
 if(wipedList(draft)&&!wipedList(editOriginal)&&filesystem::exists(world.path)){
  // Take the first free name so no earlier backup is ever replaced.
  error_code ec;string backup=world.path+".bak";
  for(int n=1;filesystem::exists(filesystem::symlink_status(backup,ec));n++)backup=world.path+".bak."+to_string(n);
  filesystem::copy_file(world.path,backup,ec);
  if(ec){editStatus="BACKUP FAILED / NOT SAVED";return false;}
 }
 if(!world.write(draft)){editStatus="WRITE FAILED";return false;}
 world.objects=draft;applyTerrain(draft);editOriginal=draft;history.clear();future.clear();editStatus="SAVED";
 if(leave){view=0;camera=focus();note("WORLD SAVED");}
 return true;
}
void playDraft(){
 world.objects=draft;applyTerrain(draft);editPlay=true;view=0;camera=focus();note("BUILDER PLAYTEST   /   F12 TO RETURN",5);
}
void discardDraft(){
 world.objects=editOriginal;applyTerrain(editOriginal);editPlay=false;view=0;camera=focus();note("DRAFT DISCARDED",2);
}
bool generateCity(V anchor,int preset){
 if(preset<0||preset>=int(size(cityPresets))){editStatus="INVALID CITY";return false;}
 if((editVisible&7)!=7){editStatus="SHOW GROUND NATURE AND PROPS";return false;}
 const auto &layout=cityPresets[preset];
 unordered_set<int> roadBlocked,buildingBlocked;
 for(auto &a:draft)if(a.type!=WorldWipe&&a.type!=LandPaint&&a.type!=ClearNature){
  int radius=a.type>=Dealer&&a.type<=Clinic?3:1;
  for(int y=-radius;y<=radius;y++)for(int x=-radius;x<=radius;x++){
   V p=a.p+V{x*32.,y*32.};
   if(p.x<0||p.y<0||p.x>=MX||p.y>=MY)continue;
   int key=terrainKey(p);buildingBlocked.insert(key);
   if(a.type!=RoadPaint)roadBlocked.insert(key);
  }
 }
 unordered_set<int> blockedGroups;
 auto location=[&](const CityTile &tile){return anchor+V{tile.x*32.,tile.y*32.};};
 for(size_t i=0;i<layout.count;i++){
  auto tile=layout.tiles[i];V q=location(tile);
  if(q.x<16||q.y<16||q.x>=MX-16||q.y>=MY-16){editStatus="CITY OUTSIDE MAP";return false;}
  int key=terrainKey(q);
  if(!tile.kind){
   if(!openAt(q,16)||roadBlocked.count(key)){editStatus="CITY ROAD BLOCKED";return false;}
  }else{
   if(cityBuildingBlocked(q)||buildingBlocked.count(key))blockedGroups.insert(tile.group);
  }
 }
 vector<Prop> added;
 unordered_set<int> seenNature=clearedNature;
 int roofs=0;
 for(size_t i=0;i<layout.count;i++){
  auto tile=layout.tiles[i];if(tile.kind&&blockedGroups.count(tile.group))continue;
  V q=location(tile);int key=terrainKey(q);
  if(seenNature.insert(key).second)added.push_back({ClearNature,q,0,5});
  if(tile.kind){added.push_back({TownBuilding,q,0,5});roofs++;}
  else if(!roadEdits.count(key))added.push_back({RoadPaint,q,0,5});
 }
 if(!roofs){editStatus="NO CLEAR BUILDING SITES";return false;}
 if(draft.size()+added.size()>20000){editStatus="CITY EXCEEDS LAYER LIMIT";return false;}
 editCheckpoint();draft.insert(draft.end(),added.begin(),added.end());applyTerrain(draft);
 selected=-1;editAnchorSet=false;editPolygon.clear();
 editStatus=blockedGroups.empty()?"CITY ADDED / U UNDO":"CITY ADDED / "+to_string(blockedGroups.size())+" BUILDINGS SKIPPED";
 return true;
}
void paint(bool erase){
 if(!pendingWater.empty()||importConfirm||cityConfirm||wipeConfirm)return;
 if(mouse.at.x<184&&mouse.at.y>=69&&mouse.at.y<437){auto choices=palette();int idx=int(mouse.at.y-69)/23+paletteTop;
  if(idx<int(choices.size())){brush=choices[idx];editLayer=propLayer(brush);editVisible|=1u<<editLayer;editMode=EditPaint;}
  return;}
 if(mouse.at.x>=744){
  if(mouse.at.y>=69&&mouse.at.y<69+28*EditModes){editMode=clamp(int(mouse.at.y-69)/28,0,EditModes-1);editAnchorSet=false;editPolygon.clear();return;}
  if(mouse.at.y>=239&&mouse.at.y<239+28*4){editLayer=clamp(int(mouse.at.y-239)/28,0,3);editVisible^=1u<<editLayer;return;}
 }
 if(!editCanvas())return;
 V q=spot();
 if(erase){editCells(brushCells(q),true);return;}
 if(editMode==EditSelect){selected=propAt(q);editStatus=selected>=0?"SELECTED":"EMPTY CELL";return;}
 if(editMode==EditPolygon){
  if(editPolygon.size()>=64){editStatus="POLYGON POINT LIMIT";return;}
  editPolygon.push_back(q);editStatus="ADD POINTS / ENTER FILLS";return;
 }
 if(editMode==EditLine||editMode==EditBox){
  if(!editAnchorSet){editAnchor=q;editAnchorSet=true;editStatus="CHOOSE END";return;}
  editCells(editMode==EditBox?editStroke(editAnchor,q,true):expandedStroke(editAnchor,q));editAnchorSet=false;return;
 }
 editCells(brushCells(q));
}
void toggleWipe(){
 editCheckpoint();
 if(wipedList(draft)){
  for(size_t i=draft.size();i--;)if(draft[i].type==WorldWipe)draft.erase(draft.begin()+i);
  editStatus="ORIGINAL MAP RESTORED / U UNDO";
 }else{draft={{WorldWipe,{}}};editStatus="WIPED / U UNDO / S SAVES";}
 applyTerrain(draft);selected=-1;editAnchorSet=false;editPolygon.clear();
}
void enterBlank(){
 held=make_shared<State>(s);
 s.earth={};s.county.shut=false;
 for(int i=0;i<s.count;i++){
  auto &a=s.cars[i];a.traffic=0;a.v=0;s.coast.fuel[i]=100;
  // Only the protagonists' own rides survive; no other car may block the void.
  if(a.owner<0&&!occupied(i))a.p={-1000,-1000};
 }
 for(int i=0;i<2;i++){s.h[i].heat=0;s.fight.heroes[i].evade=0;}
 mouse.cancel();tires={};flight={};visit=0;speech={};answer=-1;rack=power=0;ttl=0;
}
void syncWorld(){
 if(terrainOnly)return;
 if(worldWiped){
  if(!held&&view!=8)enterBlank();
  // Campaign screens such as the intro or phone do not exist here.
  if(view!=0&&view!=1&&view!=5&&view!=8)view=0;
 }
 else if(held){s=*held;held.reset();tires={};if(view!=8)camera=focus();}
}
void blankUpdate(Controls c,double dt){
 ttl-=dt;s.time+=dt;
 auto &p=me();
 if(afloat())sail(c,dt);else if(p.car>=0)drive(p,c,dt);else stride(c,dt);
 V z=me().p;z.x=clamp(z.x,250.,MX-250.);z.y=clamp(z.y,180.,MY-180.);
 camera=camera+(z-camera)*min(1.,dt*6);
}
// Keys that cannot reach a built-in service, character or landmark.
void blankKey(int key){
 syncWorld();
 if(key==27){view=view?0:1;return;}
 if(terrainOnly){
  if(key==1073741893)startEdit();
  return;
 }
 if(view==1&&key=='n'){view=5;return;}
 if(view)return;
 if(key==1073741893)startEdit();
 if(key==9){s.active=1-s.active;camera=me().p;}
 if(key=='e')enter();
 if(key=='f')customService();
 if(key=='v')muted=!muted;
}
void editKey(int key){
 if(cityConfirm){
  if(key=='y'){cityConfirm=false;generateCity(cityAnchor,cityPreset);}
  else if(key=='n'||key==27){cityConfirm=false;editStatus="CITY CANCELLED";}
  return;
 }
 if(wipeConfirm){
  if(key=='y'){wipeConfirm=false;toggleWipe();}
  else if(key=='n'||key==27){wipeConfirm=false;editStatus="CANCELLED / MAP UNCHANGED";}
  return;
 }
 if(importConfirm){
  if(key=='y'){importConfirm=false;importDraft(editorExport());}
  else if(key=='n'||key==27){importConfirm=false;editStatus="IMPORT CANCELLED";}
  return;
 }
 if(!pendingWater.empty()){
  if(key=='y'){auto cells=move(pendingWater);pendingWater.clear();editCells(move(cells),pendingErase,true);}
  else if(key=='n'||key==27){pendingWater.clear();editStatus="EDIT CANCELLED";}
  return;
 }
 if(typing){
  if(key==27||key==13){typing=false;if(key==27)filter.clear();return;}
  if(key==8&&!filter.empty())filter.pop_back();
  if(filter.size()<12&&(key==' '||(key>='a'&&key<='z')))filter+=char(toupper(key));
  auto choices=palette();if(!choices.empty())brush=choices.front();
  return;
 }
 if(key=='/'){filter.clear();paletteTop=0;typing=true;return;}
 if(key=='z'){cityPreset=(cityPreset+1)%int(size(cityPresets));editStatus=string("CITY PRESET: ")+cityPresets[cityPreset].name;return;}
 if(key=='q'){
  if(!editCanvas()){editStatus="POINT INSIDE MAP FIRST";return;}
  cityAnchor=spot();cityConfirm=true;editStatus=string("ADD ")+cityPresets[cityPreset].name+" HERE? Y/N";return;
 }
 if(key=='['||key==']'){brushRadius=clamp(brushRadius+(key==']'?1:-1),0,12);editStatus="BRUSH "+to_string(brushRadius*64+32);return;}
 if(key==','||key=='.'){editZoom=clamp(editZoom+(key==','?1:-1),0,maxZoom());editStatus="ZOOM 1/"+to_string(1<<editZoom);return;}
 if(terrainOnly&&key=='m'){overview();return;}
 if(key=='k'){camera=parrotCoveCenter*(terrainOnly?terrainScale:1.);editZoom=terrainOnly?6:3;outlineGuide=true;editStatus="ISLAND OUTLINE GUIDE";return;}
 if(key=='c'){outlineGuide=!outlineGuide;return;}
 if(key=='f'){loadReference(referencePath());return;}
 if(key=='n'){
  if(reference.pixels.empty())editStatus="F LOADS REFERENCE BMP";
  else{referenceVisible=!referenceVisible;editStatus=referenceVisible?"REFERENCE SHOWN":"REFERENCE HIDDEN";}
  return;
 }
 if(key==';'||key=='\''){
  if(reference.pixels.empty())editStatus="F LOADS REFERENCE BMP";
  else{referenceWidth=clamp(referenceWidth*(key==';'?.9:1.1),128.,32000.);editStatus="REFERENCE WIDTH "+to_string(int(referenceWidth));}
  return;
 }
 if(key=='j'){paletteTop=paletteTop?0:max(0,int(palette().size())-16);return;}
 if(key>='1'&&key<='5'){editMode=key-'1';editAnchorSet=false;editPolygon.clear();editStatus=editModes[editMode];return;}
 if(key==13&&editMode==EditPolygon&&!editPolygon.empty()){
  auto cells=polygonCells();if(!cells.empty()){editCells(move(cells));editPolygon.clear();}return;
 }
 if(key=='o'){
  if(selected>=0&&selected<int(draft.size())){editCheckpoint();draft[selected].owner=(draft[selected].owner+1)%4;operatorId=draft[selected].owner;editStatus="UNSAVED";}
  else operatorId=(operatorId+1)%4;
 }
 if(key=='-'||key=='='){
  int delta=key=='-'?-1:1;
  if(selected>=0&&selected<int(draft.size())){editCheckpoint();draft[selected].price=clamp(draft[selected].price+delta,1,9);price=draft[selected].price;editStatus="UNSAVED";}
  else price=clamp(price+delta,1,9);
 }
 if(key=='p'){
  int i=propAt(spot());if(i>=0){auto &a=draft[i];brush=a.type;operatorId=a.owner;price=a.price;editLayer=propLayer(brush);filter.clear();editStatus="SAMPLED";return;}
  editStatus="EMPTY CELL";
 }
 if(key==27){discardDraft();return;}
 if(key==13){saveDraft(true);return;}
 if(key=='s'){saveDraft(false);return;}
 if(key=='e'){editStatus=world.write(draft,editorExport())?"EXPORTED TO DOCUMENTS":"EXPORT FAILED";return;}
 if(key=='0'){wipeConfirm=true;editDragging=false;editStatus=wipedList(draft)?"RESTORE ORIGINAL MAP? Y/N":"WIPE ENTIRE MAP? Y/N";return;}
 if(key=='b'){importConfirm=true;editStatus="REPLACE DRAFT FROM EXPORT? Y/N";return;}
 if(key=='v'||key==1073741893){playDraft();return;}
 if(key=='l'){editLayer=(editLayer+1)%4;editStatus=editLayers[editLayer];return;}
 if(key=='h'){editVisible^=1u<<editLayer;editStatus=(editVisible&(1u<<editLayer))?"LAYER SHOWN":"LAYER HIDDEN";return;}
 if(key=='a'){editVisible=15;editStatus="ALL LAYERS SHOWN";return;}
 if(key=='x'&&selected>=0&&selected<int(draft.size())){
  if(terrainProp(draft[selected].type)||draft[selected].type==RoadPaint||draft[selected].type==ClearNature||draft[selected].type==TownBuilding){
   brush=draft[selected].type;editCells({draft[selected].p},true);return;
  }
  editCheckpoint();draft.erase(draft.begin()+selected);applyTerrain(draft);selected=-1;editStatus="UNSAVED";return;
 }
 if(selected>=0&&selected<int(draft.size())&&(terrainProp(draft[selected].type)||draft[selected].type==RoadPaint||draft[selected].type==ClearNature||draft[selected].type==TownBuilding)&&
    (key=='d'||key==1073741904||key==1073741903||key==1073741906||key==1073741905)){
  editStatus="PAINT OR ERASE MAP CELLS";return;
 }
 if(key=='d'&&selected>=0&&selected<int(draft.size())){
  Prop copy=draft[selected];V q=spot();if(samePlace(copy.p,q,2))q.x+=32;
  if(q.x>=0&&q.x<MX&&q.y>=0&&q.y<MY&&draft.size()<20000){editCheckpoint();copy.p=q;draft.push_back(copy);applyTerrain(draft);selected=int(draft.size())-1;editStatus="DUPLICATED";}return;
 }
 if(selected>=0&&selected<int(draft.size())&&(key==1073741904||key==1073741903||key==1073741906||key==1073741905)){
  V delta{double((key==1073741903)-(key==1073741904))*32,double((key==1073741905)-(key==1073741906))*32};
  V q=draft[selected].p+delta;if(q.x>=0&&q.x<MX&&q.y>=0&&q.y<MY){editCheckpoint();draft[selected].p=q;applyTerrain(draft);editStatus="UNSAVED";}return;
 }
 if(key=='u'||key=='r'){
  auto &from=key=='u'?history:future;auto &to=key=='u'?future:history;
  if(!from.empty()){to.push_back(move(draft));draft=move(from.back());from.pop_back();applyTerrain(draft);selected=-1;editAnchorSet=false;editStatus="UNSAVED";}
 }
 if(key=='g')invincible=!invincible;
 if(key=='i')masterKeys=!masterKeys;
 if(key=='t'){
  if(worldWiped&&!terrainOnly&&!held)enterBlank();
  V q=spot();
  if(me().car<0&&!afloat()&&walk(q)){me().p=q;editStatus="TELEPORTED";}
  else if(worldWiped&&me().car>=0&&space(q,me().car,car().a)){car().p=me().p=q;editStatus="TELEPORTED WITH CAR";}
 }
}
void fly(Controls c,double dt){
 if(view)return;
 auto &f=flight;rotor+=dt*24;
 double top=f.kind==1?340:f.kind==2?475:605;
 f.angle+=dt*c.x*(f.kind==3?1.65:2.35);
 f.speed=clamp(f.speed-dt*c.y*240,0.,top);
 if(c.fast)f.speed=max(0.,f.speed-dt*380);
 if(f.kind==3)f.speed=max(110.,f.speed);
 V q=me().p+dir(f.angle)*(dt*f.speed);
 if(q.x<18||q.x>MX-18||q.y<18||q.y>MY-18){f.angle+=PI;return;}
 camera=me().p=q;
}
void landFlight(){
 if(view|| (flight.kind==3&&!nearService(Helipad)))return;
 if(flight.speed>125||!openAt(me().p,22)||!walk(me().p))return;
 flight={};camera=focus();note("TOUCHDOWN");
}
void endInvite(){
 auto &m=s.motors;m.inviting=-1;m.accepted=false;m.watch=0;m.nextInvite=s.time+105;
}
void invitation(int key){
 auto &m=s.motors;if(m.inviting<0)return;
 if(key=='n'){endInvite();note("ANOTHER TIME");}
 if(key=='y'&&!m.accepted){m.accepted=true;m.expires=s.time+240;note("MEET AT THE GOLD RING ON M");}
}
void inviteTick(){
 auto &m=s.motors;int id=1-s.active;
 if(m.inviting>=0){
  if(s.time>m.expires||file().stars||s.h[id].heat||s.fight.heroes[id].dead>0||belt().dead>0){endInvite();return;}
  if(m.accepted&&me().car<0&&!afloat()&&samePlace(me().p,m.meet,58)&&clear(me().p,m.meet)){
   m.watch+=1./60;
   if(m.watch<4)return;
   for(auto &h:s.h)h.money+=45;
   note("JOINT LOOKOUT   /   +$45 EACH",4);endInvite();
  }else m.watch=0;
  return;
 }
 if(s.time<m.nextInvite||file().stars||file().busted>0||belt().dead>0||s.h[id].heat||
    s.h[id].breakTime<=0||s.h[id].car>=0||s.h[id].job>=0||s.fight.heroes[id].dead>0||
    s.coast.trip[id].boat>=0||s.guest==id||s.county.file[id].busted>0)return;
 m.inviting=id;m.meet=s.h[id].p;m.expires=s.time+18;
}
