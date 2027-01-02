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
int brushRadius=0,paletteTop=0,editZoom=0,catalogue=0;
static constexpr int brushRadii[]={0,1,2,3,4,5,6,7,8,9,10,11,12,16,24,32,48,64,96,128,192,256,384,512};
V brushPreview;
bool brushPreviewSet=false;
array<bool,ToolsCount> favorites{};
int finish=5,brushFacing=0,vehicleSprite=1,vehiclePage=0;
bool vehicleBrowser=false;
vector<Prop> blockCopy;
vector<V> roadDraftNodes;
int roadDraftKind=0,roadSelected=-1,roadNode=-1;
bool roadNodeDragging=false,roadNodeRecorded=false;
struct InkRun{V start,step;int length,color;};
vector<InkRun> blockInk;
int cityView=0;
unsigned statsRevision=0;
int residents=0,jobs=0;
unordered_map<int,int> zoning;
unordered_map<int,int> trafficVisits;
unordered_map<int,unsigned> networks;
int connectedBuildings[3]{},buildingCount=0;
void cityStats(){
 if(statsRevision==terrainRevision)return;
 statsRevision=terrainRevision;residents=jobs=buildingCount=0;zoning.clear();networks.clear();
 vector<pair<V,unsigned>> pending;
 for(auto &a:draft){
  if(zoneTool(a.type))zoning[terrainKey(a.p)]=a.type;
  if(utilityTool(a.type))networks[terrainKey(a.p)]|=1u<<(a.type-PowerLine);
  if(facilityTool(a.type))for(int n=0;n<3;n++)if(a.type==sources[n])pending.push_back({a.p,1u<<n});
 }
 // Low bits mark installed lines; high bits mark connections to a source.
 while(!pending.empty()){
  auto [p,bit]=pending.back();pending.pop_back();
  for(V d:directions){
   V q=p+d*TerrainCell;
   if(q.x<0||q.x>=MX||q.y<0||q.y>=MY)continue;
   auto it=networks.find(terrainKey(q));
   if(it==networks.end()||!(it->second&bit)||(it->second&(bit<<3)))continue;
   it->second|=bit<<3;pending.push_back({q,bit});
  }
 }
 for(int &count:connectedBuildings)count=0;
 for(auto &a:draft)if(a.type==TownBuilding){
  buildingCount++;
  auto line=networks.find(terrainKey(a.p));
  if(line!=networks.end())for(int n=0;n<3;n++)if(line->second&(8u<<n))connectedBuildings[n]++;
  auto z=zoning.find(terrainKey(a.p));if(z==zoning.end())continue;
  switch(z->second){
  case Residential:residents+=a.price*4;break;
  case Commercial:jobs+=a.price*6;break;
  case Industrial:jobs+=a.price*3;break;
  case FarmZone:jobs+=2;break;
  case MixedUse:residents+=a.price*2;jobs+=a.price*2;break;
  }
 }
}
void developZones(){
 if((editVisible&5)!=5){editStatus="SHOW GROUND AND PROPS";return;}
 unordered_set<int> taken;
 for(auto &a:draft)if(a.type!=WorldWipe&&!zoneTool(a.type)&&!utilityTool(a.type)&&a.type!=LandPaint&&a.type!=ClearNature&&a.type>Paving)
  taken.insert(terrainKey(a.p));
 vector<Prop> additions;
 for(auto &a:draft)if(zoneTool(a.type)&&a.type!=ParkZone&&!taken.count(terrainKey(a.p))){
  if(!openAt(a.p,15)||samePlace(a.p,me().p,36))continue;
  bool access=false;
  for(V d:directions)if(editedRoad(a.p+d*32)||(streetAt(a.p+d*32).surface==Sidewalk&&editedRoad(a.p+d*64)))access=true;
  if(!access)continue;
  additions.push_back({TownBuilding,a.p,0,a.type==FarmZone?1:a.price});
  taken.insert(terrainKey(a.p));
 }
 if(additions.empty()){editStatus="NO VACANT ROADSIDE ZONES";return;}
 editCheckpoint();draft.insert(draft.end(),additions.begin(),additions.end());applyTerrain(draft);
 selected=-1;editStatus=to_string(additions.size())+" NEW BUILDING CELLS / U UNDO";
}
bool bendSet=false;
V bend;
bool outlineGuide=false;
ReferenceImage reference;
V referenceCenter;
double referenceWidth=5000;
bool referenceVisible=false;
double editorScale()const{return 1./(1<<editZoom);}
int maxZoom()const{
 if(!terrainOnly)return 5;
 int zoom=0;
 while(zoom<11&&(mapArea.w>(560<<zoom)||mapArea.h>(418<<zoom)))zoom++;
 return zoom;
}
void centerPreview(){brushPreview={floor(camera.x/32)*32+16,floor(camera.y/32)*32+16};brushPreviewSet=true;}
void overview(){camera={mapArea.x+mapArea.w*.5,mapArea.y+mapArea.h*.5};editZoom=maxZoom();centerPreview();}
void workingView(){
 camera={MX*.5,MY*.5};
 if(terrainOnly&&countyBase==CountyBase::Reference&&!imageMap.pixels.empty())camera.y+=21*imageScale*2;
 editZoom=terrainOnly?(countyBase==CountyBase::Reference&&!imageMap.pixels.empty()?9:7):0;centerPreview();
}
unsigned editVisible=15;
bool typing=false,editAnchorSet=false,editPlay=false;
bool placingStart=false,startSet=false;
V playStart;
bool editDragging=false,editDragRecorded=false;
bool panHeld=false,roadDragActive=false;
V roadDragStart;
unordered_set<int> erasedCells;
V panStart,panCamera;
bool importConfirm=false;
bool cityConfirm=false;
int cityPreset=0;
V cityAnchor;
bool pendingErase=false,pendingContinuesStroke=false;
V editDragLast;
string filter;
V editAnchor;
vector<V> editPolygon,pendingWater;
bool wipeConfirm=false,forceWipe=false,wipeBackup=false,bucket=false;
struct BucketFill{
 TerrainImage image;
 vector<int> seeds;
 int source=0,target=0,count=0;
 bool edge=false,obstacle=false;
} fillJob;
bool paintPrompt()const{return !pendingWater.empty()||fillJob.target;}
static constexpr Rect acceptPaint{218,290,244,48},cancelPaint{498,290,244,48};
static constexpr Rect confirmWipeButton{218,357,244,40},cancelWipeButton{498,357,244,40};
static constexpr Rect startButton{755,460,96,20};
void paintPromptClick(V p){
 if(acceptPaint.covers(p))editKey('y');
 else if(cancelPaint.covers(p))editKey('n');
}
// Campaign state set aside while the blank map runs on a disposable copy.
shared_ptr<State> held;
vector<int> palette(){
 vector<int> list;
 auto add=[&](int i){
  bool show=typing||!filter.empty()||(!terrainOnly&&!catalogue)||(catalogue==favoriteTab?favorites[i]:brushCategory(i)==catalogue);
  if(!terrainOnly&&i>=DirtPaint)return;
  if(show&&string(brushes[i]).find(filter)!=string::npos)list.push_back(i);
 };
 if(terrainPanel()){
  for(int i=1;i<int(size(inkBrushes));i++)add(inkBrushes[i]);
  return list;
 }
 for(int i=0;i<ToolsCount;i++)if(!riderTool(i))add(i);
 for(int i=Cyclist;i<=MotorCop;i++)add(i);
 if(!typing&&filter.empty()){
  if(catalogue==BuildingsTab)stable_partition(list.begin(),list.end(),[](int t){return t>=PlankFloor&&t<=GateFrame;});
  if(catalogue==RoadsTab){
   auto rank=[](int t){return t==RoadTwo?0:t==RoadFour?1:t==RoadSix?2:t==RoadDirt?3:markingTool(t)?4:5;};
   stable_sort(list.begin(),list.end(),[&](int a,int b){return rank(a)<rank(b);});
  }
 }
 return list;
}
int lastPaletteRow(int count){return max(0,((count+1)/2)*2-cardCount);}
void scrollPalette(int rows){paletteTop=clamp(paletteTop+2*rows,0,lastPaletteRow(int(palette().size())));}
bool hasSelection()const{return selected>=0&&selected<int(draft.size());}
Prop activeProp()const{
 if(hasSelection())return draft[selected];
 return studioTool(brush)?Prop{brush,{},brushFacing,finish}:Prop{brush,{},operatorId,brush==SpriteCar?vehicleSprite:price};
}
void setFinish(int value){
 if(hasSelection()){
  auto &a=draft[selected];
  if(!layerShown(a.type)){editStatus="LAYER LOCKED";return;}
  if(a.price!=value){editCheckpoint();a.price=value;editStatus="UNSAVED";}
 }
 finish=value;
}
void pickBrush(int type){
 if(!roadDraftNodes.empty()&&type!=brush){editStatus="FINISH OR CANCEL THE ROAD FIRST";return;}
 if(typing||!filter.empty()){catalogue=brushCategory(type);filter.clear();paletteTop=0;}
 if(type==PhoneBooth)finish=6;
 brush=type;selected=-1;typing=false;editLayer=propLayer(type);editVisible|=1u<<editLayer;chooseTool(EditPaint);
}
int propLayer(int type){
 if(studioTool(type))return floorTool(type)?0:2;
 if(terrainInk(type)||terrainProp(type)||type==RoadPaint||networkTool(type)||markingTool(type)||type==RunwayMarking||type<=Paving||streetTool(type)||zoneTool(type))return 0;
 if(type==Pine||type==ClearNature||type<=Flower)return 1;
 if(type==Rock||buildingTool(type)||actorTool(type)||type<=Lamp)return 2;
 return 3;
}
int placementSlot(int t){
 if(studioTool(t))return floorTool(t)?0:2;
 if(terrainProp(t))return LandPaint;
 if(markingTool(t))return MarkYellow;
 if(t==RoadPaint||t==ClearNature||t==OneWay||t==SpeedLimit||t==RunwayMarking||(t>=NoLeft&&t<=BusStop)||utilityTool(t))return t;
 if(buildingTool(t))return TownBuilding;
 if(facilityTool(t))return PowerPlant;
 if(zoneTool(t))return Residential;
 if(streetTool(t))return roadControl(t)?TrafficLight:Sidewalk;
 if(actorTool(t))return Cyclist;
 return propLayer(t);
}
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
struct EditSnapshot{vector<Prop> objects;TerrainImage image;vector<RoadPath> roads;bool backup;};
vector<EditSnapshot> history,future;
TerrainImage originalImage;
vector<RoadPath> originalRoads;
string editStatus;
Flight flight;
double rotor=0;
void editCheckpoint(){
 future.clear();
 // Large maps use fewer snapshots, rather than keeping 64 full copies.
 auto bytes=[](const vector<Prop> &objects,const TerrainImage &image,const vector<RoadPath> &roads){
  size_t total=objects.size()*sizeof(Prop)+image.rows.size()*sizeof(shared_ptr<TerrainImage::Row>)+image.painted+roads.size()*sizeof(RoadPath);
  for(const auto &road:roads)total+=road.nodes.size()*sizeof(V);
  return total;
 };
 size_t memory=bytes(draft,terrainImage,roadPaths);
 for(auto &undo:history)memory+=bytes(undo.objects,undo.image,undo.roads);
 while(!history.empty()&&(history.size()>=64||memory>128*1024*1024)){
  memory-=bytes(history.front().objects,history.front().image,history.front().roads);history.erase(history.begin());
 }
 history.push_back({draft,terrainImage,roadPaths,wipeBackup});
}
void startEdit(){
 if(view!=8)autosave();
 phoneOpen=false;
 placingStart=false;
 bendSet=false;blockCopy.clear();blockInk.clear();roadDraftNodes.clear();roadSelected=roadNode=-1;roadNodeDragging=false;fillJob={};bucket=forceWipe=false;
 panHeld=roadDragActive=false;
 mouse.cancel();view=8;filter.clear();typing=false;editAnchorSet=false;editDragging=false;editDragRecorded=false;pendingWater.clear();importConfirm=false;cityConfirm=false;wipeConfirm=false;vehicleBrowser=false;
 if(editPlay){applyTerrain(draft);editPlay=false;editStatus="BACK FROM PLAYTEST";return;}
 draft=world.objects;editOriginal=world.objects;history.clear();future.clear();selected=-1;editStatus="DRAFT";
 terrainImage=originalImage=world.image;
 roadPaths=originalRoads=world.roads;
 wipeBackup=false;
 if(terrainOnly){catalogue=TerrainTab;paletteTop=0;pickBrush(LandPaint);}
 applyTerrain(draft);
}
bool switchCountyBase(CountyBase next){
 if(next==countyBase)return true;
 if(!history.empty()||!roadDraftNodes.empty()||!pendingWater.empty()||fillJob.target){
  editStatus="SAVE OR DISCARD MAP EDITS FIRST";return false;
 }
 CountyBase previous=countyBase;
 if(!loadCounty(next)){editStatus="MAP DATA INVALID / BASE UNCHANGED";return false;}
 countyBase=next;setup();world={};
 if(!readEditorWorld(world,worldName())){
  countyBase=previous;loadCounty(previous);setup();world={};
  if(!readEditorWorld(world,worldName())){
   world.path.clear();editStatus="MAP LAYERS INVALID / SAVE DISABLED";return false;
  }
  editStatus="MAP LAYER INVALID / BASE UNCHANGED";return false;
 }
 startEdit();workingView();
 editStatus=string("BASE: ")+countyBaseName(countyBase)+" / MAP EDITS SEPARATE";
 return true;
}
V spot(){
 V q=camera+(mouse.at-center)*(1/editorScale());
 return {floor(q.x/32)*32+16,floor(q.y/32)*32+16};
}
int propAt(V q,bool sameLayer=false){
 int mask=-1;
 for(int i=int(draft.size())-1;i>=0;i--)
  if(draft[i].type!=WorldWipe&&layerShown(draft[i].type)&&(!sameLayer||placementSlot(draft[i].type)==placementSlot(brush))&&samePlace(draft[i].p,q,3)){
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
  if(brush==LandPaint&&land(q)){draft.push_back({WaterPaint,q,0,5});return true;}
  if(vegetationBrush(brush)){
   for(auto &a:draft)if(a.type==ClearNature&&samePlace(a.p,q,3))return false;
   draft.push_back({ClearNature,q,0,5});return true;
  }
  return false;
 }
 if(needsRoad(brush)&&!editedRoad(q)){editStatus="PAINT ROAD FIRST";return false;}
 if(studioTool(brush)){
  bool replacingWall=hit>=0&&solidPanel(draft[hit].type);
  if(!land(q)||(!replacingWall&&editedBuilding(q))){editStatus="NEED CLEAR LAND";return false;}
  if((solidPanel(brush)||brush==DoorFrame)&&samePlace(me().p,q,27)){editStatus="MOVE PLAYER WITH T FIRST";return false;}
 }
 if(brush==CityBus&&!streetAt(q).bus){editStatus="PAINT BUS ROUTE FIRST";return false;}
 if((brush==ParkedHelicopter||brush==ParkedPlane)&&!openAt(q,32)){editStatus="AIRCRAFT NEEDS CLEAR LAND";return false;}
 if(((brush>=Dealer&&brush<=Clinic)||actorTool(brush)||streetTool(brush))&&!rideGround(q,brush)){editStatus="NEED OPEN LAND";return false;}
 if(zoneTool(brush)&&!land(q)){editStatus="ZONE NEEDS LAND";return false;}
 if((buildingTool(brush)||facilityTool(brush))&&hit<0){
  if(cityBuildingBlocked(q)){editStatus="BUILDING NEEDS CLEAR GROUND";return false;}
  for(auto &a:draft)if(a.type!=WorldWipe&&!terrainProp(a.type)&&a.type!=ClearNature&&!buildingTool(a.type)&&
   !zoneTool(a.type)&&!utilityTool(a.type)&&samePlace(a.p,q,a.type>=Dealer&&a.type<=Clinic?96:32)){
   editStatus="BUILDING NEEDS CLEAR GROUND";return false;
  }
 }
 if(hit>=0)draft.erase(draft.begin()+hit);
 Prop item=studioTool(brush)?Prop{brush,q,brushFacing,finish}:Prop{brush,q,operatorId,brush==SpriteCar?vehicleSprite:price};
 selected=int(draft.size());
 if(floorTool(brush)){
  for(int i=0;i<int(draft.size());i++)if(draft[i].type!=WorldWipe&&propLayer(draft[i].type)!=0&&samePlace(q,draft[i].p,3)){
   selected=i;break;
  }
 }
 draft.insert(draft.begin()+selected,item);
 editLayer=propLayer(brush);editVisible|=1u<<editLayer;return true;
}
// Draft offsets survive vector growth. Rebuild after undo/import or other structural edits.
unordered_map<int,size_t> paintOffsets;
unordered_set<int> paintObstacles;
unsigned paintRevision=0;
int paintSlot=-1;
void indexPaint(){
 int slot=placementSlot(brush);
 if(paintRevision==terrainRevision&&paintSlot==slot)return;
 paintOffsets.clear();paintObstacles.clear();
 for(size_t i=0;i<draft.size();i++){
  auto &a=draft[i];int t=a.type;
  if(t==WorldWipe)continue;
  if(placementSlot(t)==slot)paintOffsets[terrainKey(a.p)]=i;
  if(terrainProp(t)||t==ClearNature)continue;
  if(brush==RoadPaint&&(t<=Paving||t==RoadPaint||zoneTool(t)||streetTool(t)||utilityTool(t)))continue;
  if(!terrainProp(brush)&&brush!=RoadPaint)continue;
  // Legacy objects may be off-grid and overlap more than one snapped brush cell.
  V center{floor(a.p.x/32)*32+16,floor(a.p.y/32)*32+16};
  if(center.x==a.p.x&&center.y==a.p.y){paintObstacles.insert(terrainKey(a.p));continue;}
  for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){
   V p=center+V{x*32.,y*32.};
   if(streetKey(p)>=0&&samePlace(a.p,p,32))paintObstacles.insert(terrainKey(p));
  }
 }
 paintRevision=terrainRevision;paintSlot=slot;
}
bool paintHazard(const vector<V> &cells,bool water){
 for(auto q:cells){
  if(paintObstacles.count(terrainKey(q)))return true;
  if(water&&!worldWiped&&q.y>=shoreY&&terrain(q).street)return true;
  if(water&&!builderWorld()&&q.y<shoreY&&land(q)&&mainlandStreet(q,112))return true;
  if(!worldWiped)for(auto &s:sites)if(s.r.covers(q,32))return true;
 }
 return false;
}
void editCells(vector<V> cells,bool erase=false,bool confirmed=false,bool continuesStroke=false){
 if(cells.empty())return;
 if(int color=terrainInk(brush)){
  if(!layerShown(brush)){editStatus="LAYER LOCKED";return;}
  if(erase)color=NaturalInk;
  if(!confirmed&&waterInk(color)){
   indexPaint();
   for(V p:cells)if(streetKey(p)>=0&&terrainImage.get(terrainKey(p))!=color&&paintObstacles.count(terrainKey(p))){
    pendingContinuesStroke=editDragging&&editDragRecorded;
    pendingWater=move(cells);pendingErase=false;panHeld=editDragging=false;
    editStatus="WATER UNDER ROAD/OBJECT: Y YES N NO";return;
   }
  }
  bool changed=false;
  for(V p:cells){
   int key=streetKey(p);
   if(key<0||terrainImage.get(key)==color)continue;
   if(!changed&&!continuesStroke&&(!editDragging||!editDragRecorded))editCheckpoint();
   terrainImage.set(key,color);changed=true;
  }
  if(changed){
   if(editDragging)editDragRecorded=true;
   selected=-1;editLayer=0;editStatus="UNSAVED";
  }
  return;
 }
 unordered_set<int> visited;
 vector<V> unique;unique.reserve(cells.size());
 for(auto q:cells)if(q.x>=0&&q.x<MX&&q.y>=0&&q.y<MY&&visited.insert(terrainKey(q)).second)unique.push_back(q);
 cells.swap(unique);
 if(cells.empty())return;
 bool indexed=markingTool(brush)||terrainProp(brush)||brush==RoadPaint||brush<=Lamp||brush==Pine||brush==Rock||brush==ClearNature||
              zoneTool(brush)||streetTool(brush)||utilityTool(brush);
 if(indexed)indexPaint();
 bool water=erase?brush==LandPaint:brush==WaterPaint;
 if(!confirmed&&(water||(!erase&&brush==RoadPaint))&&paintHazard(cells,water)){
  pendingContinuesStroke=editDragging&&editDragRecorded;
  pendingWater=move(cells);panHeld=editDragging=false;
  pendingErase=erase;
  editStatus=erase?"ERASE LAND UNDER OBJECT: Y YES N NO":
   brush==WaterPaint?"WATER UNDER ROAD/OBJECT: Y YES N NO":"ROAD UNDER OBJECT: Y YES N NO";return;
 }
 if(!erase&&indexed){
  if(!layerShown(brush)){editStatus="LAYER LOCKED";return;}
  size_t changed=0;
  for(V p:cells){
   if(zoneTool(brush)&&!land(p)){editStatus="ZONE NEEDS LAND";return;}
   if(streetTool(brush)&&!openAt(p)){editStatus="NEED OPEN LAND";return;}
   if(needsRoad(brush)&&!editedRoad(p)){editStatus="PAINT ROAD FIRST";return;}
   auto it=paintOffsets.find(terrainKey(p));
   if(it!=paintOffsets.end()){
    auto &a=draft[it->second];
    if(a.type==brush&&a.owner==operatorId&&a.price==price)continue;
   }
   cells[changed++]=p;
  }
  if(!changed)return;
  cells.resize(changed);
  if(!continuesStroke&&(!editDragging||!editDragRecorded))editCheckpoint();
  if(editDragging)editDragRecorded=true;
  for(V p:cells){
   int key=terrainKey(p);
   auto [i,added]=paintOffsets.try_emplace(key,draft.size());
   selected=int(i->second);
   Prop a{brush,p,operatorId,price};
   if(added)draft.push_back(a);
   else{
    if(solidPanel(draft[i->second].type))buildingEdits.erase(key);
    draft[i->second]=a;
   }
   if(terrainProp(brush))terrainEdits[key]=brush==LandPaint;
   else if(brush==RoadPaint){roadEdits.insert(key);paintedRoadEdits.insert(key);}
   else if(markingTool(brush))roadMarks[key]=(operatorId<<2)|(brush==MarkYellow?1:brush==MarkWhite?2:0);
   else if(brush==ClearNature)clearedNature.insert(key);
   else if(streetTool(brush))applyStreet(a);
  }
  paintRevision=++terrainRevision;
  editLayer=propLayer(brush);editStatus="UNSAVED";return;
 }
 bool checkpointed=!editDragging||!editDragRecorded;
 if(checkpointed)editCheckpoint();
 bool changed=false,rebuild=false;
 auto affectsTerrain=[](int t){
  return terrainProp(t)||t==RoadPaint||t==ClearNature||buildingTool(t)||
   facilityTool(t)||solidPanel(t)||streetTool(t)||markingTool(t);
 };
 for(auto q:cells){
  int old=propAt(q,true);
  bool affects=(old>=0&&affectsTerrain(draft[old].type))||
   (!erase&&affectsTerrain(brush))||(erase&&old<0&&(vegetationBrush(brush)||brush==LandPaint));
  if(editOne(q,erase)){changed=true;rebuild|=affects;}
 }
 if(!changed){if(checkpointed){draft=move(history.back().objects);history.pop_back();}return;}
 if(editDragging)editDragRecorded=true;
 if(rebuild)applyTerrain(draft);
 else{fitMapArea(draft);++terrainRevision;}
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
  for(;;){
   out.push_back({x*32.+16,y*32.+16});if(x==bx&&y==by)break;
   int e=2*error;
   if(e>=dy){error+=dy;x+=sx;}
   if(e<=dx){
    if(e>=dy&&pathTool(brush)&&editMode!=EditErase)out.push_back({x*32.+16,y*32.+16});
    error+=dx;y+=sy;
   }
  }
 }
 return out;
}
vector<V> expandedStroke(V a,V z,bool omitFirst=false){
 double reach=brushRadius*TerrainCell;
 if(max(a.x,z.x)+reach<0||max(a.y,z.y)+reach<0||min(a.x,z.x)-reach>=MX||min(a.y,z.y)-reach>=MY)return {};
 auto line=editStroke(a,z,false);
 if(!brushRadius){
  if(omitFirst&&!line.empty())line.erase(line.begin());
  return line;
 }
 vector<V> result;
 // Emit only the leading edge of overlapping brush disks along the stroke.
 vector<int> spans(2*brushRadius+1);
 for(int y=-brushRadius;y<=brushRadius;y++)spans[y+brushRadius]=int(sqrt(brushRadius*brushRadius-y*y));
 for(size_t i=0;i<line.size();i++){
  if(omitFirst&&!i)continue;
  V p=line[i],delta=i?(p-line[i-1])*(1./32):V{};
  for(int y=-brushRadius;y<=brushRadius;y++){
   int r=spans[y+brushRadius],previous=y+int(delta.y);
   int overlap=i&&abs(previous)<=brushRadius?spans[previous+brushRadius]:-1;
   if(p.y+y*32<0||p.y+y*32>=MY)continue;
   for(int x=-r;x<=r;x++){
    if(abs(x+int(delta.x))<=overlap){x=overlap-int(delta.x);continue;}
    if(p.x+x*32<0||p.x+x*32>=MX)continue;
    if(!terrainInk(brush)&&result.size()>=250000){editStatus="STROKE TOO LARGE";return {};}
    result.push_back(p+V{x*32.,y*32.});
   }
  }
 }
 return result;
}
vector<V> shapeCells(V q){
 if(editMode==EditBox)return editStroke(editAnchor,q,true);
 if(editMode!=EditRing&&(editMode!=EditCurve||!bendSet))return expandedStroke(editAnchor,q);
 bool ring=editMode==EditRing;
 double radius=(q-editAnchor).len();
 double length=ring?2*PI*radius:(bend-editAnchor).len()+(q-bend).len();
 if(length>32*50000){editStatus="SHAPE TOO LARGE";return {};}
 int steps=max(1,int(ceil(length/16)));
 vector<V> result;V last{};
 for(int i=0;i<=steps;i++){
  double t=double(i)/steps;
  V p=ring?editAnchor+dir(2*PI*t)*radius:editAnchor*((1-t)*(1-t))+bend*(2*t*(1-t))+q*(t*t);
  p={floor(p.x/32)*32+16,floor(p.y/32)*32+16};
  if(i&&samePlace(p,last,1))continue;
  auto segment=expandedStroke(i?last:p,p);
  if(!terrainInk(brush)&&result.size()+segment.size()>250000){editStatus="SHAPE TOO LARGE";return {};}
  result.insert(result.end(),segment.begin(),segment.end());last=p;
 }
 return result;
}
void blockClick(V q){
 if(blockCopy.empty()&&blockInk.empty()){
  if(!editAnchorSet){editAnchor=q;editAnchorSet=true;editStatus="CHOOSE OPPOSITE CORNER";return;}
  editAnchorSet=false;
  for(auto a:draft)if(a.type!=WorldWipe&&layerShown(a.type)&&
   a.p.x>=min(q.x,editAnchor.x)&&a.p.x<=max(q.x,editAnchor.x)&&
   a.p.y>=min(q.y,editAnchor.y)&&a.p.y<=max(q.y,editAnchor.y)){
   a.p=a.p-editAnchor;blockCopy.push_back(a);
  }
  if(terrainOnly&&layerShown(LandPaint)&&terrainImage.painted){
   int x0=max(0,int(min(q.x,editAnchor.x)/32)),x1=min(terrainWidth()-1,int(max(q.x,editAnchor.x)/32));
   int y0=max(0,int(min(q.y,editAnchor.y)/32)),y1=min(terrainHeight()-1,int(max(q.y,editAnchor.y)/32));
   for(int y=y0;y<=y1;y++)if(terrainImage.rows[y]){
    auto &row=*terrainImage.rows[y];
    for(int x=x0;x<=x1;){
     int start=x,color=row[x++];
     while(x<=x1&&row[x]==color)++x;
     if(color)blockInk.push_back({cellCenter(y*terrainWidth()+start)-editAnchor,{32,0},x-start,color});
    }
   }
  }
  editStatus=blockCopy.empty()&&blockInk.empty()?"EMPTY SELECTION":"CLICK TO PASTE / Y ROTATE / I MIRROR";return;
 }
 unordered_set<int> occupiedCells,copiedLand,copiedRoad;
 for(auto &a:draft)if(a.type!=WorldWipe)occupiedCells.insert(terrainKey(a.p));
 if(!blockInk.empty()&&!layerShown(LandPaint)){editStatus="SHOW COPIED LAYERS";return;}
 TerrainImage pastedImage=terrainImage;
 for(auto &run:blockInk)for(int i=0;i<run.length;i++){
  int key=streetKey(q+run.start+run.step*i);
  if(key<0||occupiedCells.count(key)||terrainImage.get(key)){editStatus="PASTE NEEDS EMPTY SPACE";return;}
  pastedImage.set(key,run.color);
 }
 for(auto &a:blockCopy){
  if(a.type==LandPaint)copiedLand.insert(terrainKey(q+a.p));
  if(a.type==RoadPaint)copiedRoad.insert(terrainKey(q+a.p));
 }
 for(auto &a:blockCopy){
  V p=q+a.p;
  if(!layerShown(a.type)){editStatus="SHOW COPIED LAYERS";return;}
  if(p.x<0||p.x>=MX||p.y<0||p.y>=MY||occupiedCells.count(terrainKey(p))||terrainImage.get(terrainKey(p))){
   editStatus="PASTE NEEDS EMPTY SPACE";return;
  }
  if(needsRoad(a.type)&&!copiedRoad.count(terrainKey(p))){editStatus="COPY THE ROAD TOO";return;}
  if((solidPanel(a.type)||a.type==DoorFrame)&&samePlace(me().p,p,27)){editStatus="MOVE PLAYER WITH T FIRST";return;}
  if((buildingTool(a.type)||facilityTool(a.type)||actorTool(a.type)||zoneTool(a.type)||streetTool(a.type)||studioTool(a.type))&&a.type!=Airboat&&
     !land(p)&&!landInk(pastedImage.get(terrainKey(p)))&&!copiedLand.count(terrainKey(p))&&!copiedRoad.count(terrainKey(p))){
   editStatus="PASTE NEEDS LAND";return;
  }
 }
 editCheckpoint();
 terrainImage=move(pastedImage);
 for(auto a:blockCopy){a.p=q+a.p;draft.push_back(a);}
 applyTerrain(draft);selected=-1;editStatus="BLOCK PASTED / U UNDO";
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
 if(!incoming.read(path,false)){editStatus="INVALID MAP FILE";return false;}
 editCheckpoint();draft=move(incoming.objects);terrainImage=move(incoming.image);roadPaths=move(incoming.roads);applyTerrain(draft);
 selected=-1;editAnchorSet=false;editPolygon.clear();editStatus="IMPORTED / U TO UNDO";
 return true;
}
struct MapRider{
 int type;V p;int heading=0;double remaining=0,travel=0,wait=0;
 bool stopped=false,boarding=false;
};
vector<MapRider> riders;
struct StreetVehicle{int type;V p;double angle,speed=0,travel=0;bool cab=false;U color=0xe9864d;int hp=6;bool mine=false,police=false;double idle=0;vector<StoredWeapon> cargo{};bool barricade=false;double lateral=0,shift=0;int gear=0;bool flat=false,associate=false;double recovery=0;int company=-1;bool chopTarget=false;unsigned plate=0,model=0;bool rolling=false;};
vector<StreetVehicle> parking;
int mounted=-1,simulationSpeed=1;
double streetCameraAngle=0,streetCameraTarget=0;
bool streetCameraPending=false,streetCameraRoadAligned=true;
V streetCameraVector(V v)const{
 double c=cos(streetCameraAngle),s=sin(streetCameraAngle);
 return {v.x*c-v.y*s,v.x*s+v.y*c};
}
bool alignStreetCamera(){
 V p=me().p;
 if(!editedRoad(p))return false;
 double heading=mounted>=0?parking[mounted].angle:me().a,axis;
 if(!roadAngleAt(p,heading,axis)){
  double xx=0,yy=0,xy=0;
  for(int y=-4;y<=4;y++)for(int x=-4;x<=4;x++){
   V q=p+V{x*32.,y*32.};
   if(editedRoad(q)){xx+=x*x;yy+=y*y;xy+=x*y;}
  }
  if(xx+yy==0||hypot(xx-yy,2*xy)<(xx+yy)*.08)return false;
  axis=.5*atan2(2*xy,xx-yy);
 }
 streetCameraTarget+=remainder(axis-streetCameraTarget,PI);
 streetCameraPending=false;
 return true;
}
#include "street_interiors.inc"
#include "living_city.inc"
#include "persistence.inc"
#include "civic.inc"
#include "weapon_storage.inc"
#include "medical.inc"
bool walkingPath(int surface){return surface==Sidewalk||surface==Crosswalk;}
void beginRidePreview(){
 riders.clear();parking.clear();trafficVisits.clear();mounted=-1;simulationSpeed=1;streetCameraPending=false;streetCameraRoadAligned=true;
 streetCameraAngle=streetCameraTarget=0;
 if(terrainOnly)prepareInteriors();
 if(terrainOnly)for(auto &a:world.objects)if(actorTool(a.type)&&rideGround(a.p,a.type)){
  if(parkedTool(a.type)){
   StreetVehicle vehicle{a.type==SpriteCar?ParkedCar:a.type,a.p,a.owner*PI/2};
   if(a.type==SpriteCar){
    vehicle.model=cityModelOffset+a.price;
    for(const auto &design:cityVehicleDesigns)if(design.sprite==unsigned(a.price)){
     vehicle.type=design.type;vehicle.color=design.color;break;
    }
   }
   parking.push_back(vehicle);
  }
  else riders.push_back({a.type,a.p,a.owner});
 }
 beginCity();
}
void mountStreetVehicle(){
 auto &p=me();
 if(kitDriving){note("KIT IS DRIVING / SHOOT IF YOU WANT");return;}
 if(mounted>=0){
  auto &v=parking[mounted];
  if((v.type==Helipad||v.type==ParkedHelicopter||v.type==ParkedPlane)&&(!openAt(v.p,32)||serviceSolid(v.p,32))){note("LAND ON CLEAR GROUND FIRST");return;}
  double pace=abs(v.speed);
  if((v.type==Helipad||v.type==ParkedHelicopter||v.type==ParkedPlane)&&pace>12){note("STOP FIRST");return;}
  V left=dir(v.angle).left();
  bool opening=chapter>=Chase&&chapter<=Roadblock;
  int first=opening&&left.y<0?-1:1;
  for(int side:{first,-first})for(int distance:{opening?48:28,28}){
   V exit=p.p+left*(side*distance);
   if(walk(exit)&&!serviceSolid(exit)){
    if(v.color==camaroBlue){hotrodStation=radioStation;hotrodRadioOn=radioOn;writeSettings();}
    p.p=exit;mounted=-1;autopilot=false;
    if(kitWith&&opening){
     V companion=exit-dir(v.angle)*24;
     kitAt=walk(companion)&&!serviceSolid(companion)?companion:exit;
    }else if(kitWith)kitAt=exit;
    // A moving car carries on without its driver.
    v.rolling=pace>12;
    if(!v.rolling)v.speed=v.lateral=0;
    if(pace>90){
     health=max(1.,health-(pace-90)*.12);rayDownUntil=s.time+.8;
     note("BAILED OUT",2);
    }
    return;
   }
  }
  note("EXIT BLOCKED");return;
 }
 double nearest=56;
 for(size_t i=0;i<parking.size();i++){
  double d=(p.p-parking[i].p).len();
  if(d<nearest&&rideGround((p.p+parking[i].p)*.5,parking[i].type)){nearest=d;mounted=int(i);}
 }
 if(mounted<0){if(!takeTrafficCar())note("MOVE CLOSER TO A DOOR OR VEHICLE");return;}
 auto &vehicle=parking[mounted];
 vehicle.rolling=false;
 if(vehicle.color==camaroBlue&&vehicle.mine)radioEntry=2;
 else if(!vehicle.mine)radioEntry=1;
 if(taxiCompany>=0&&!vehicle.mine&&!vehicle.police&&!vehicle.cab&&vehicle.type==ParkedCar){
  vehicle.associate=true;vehicle.company=taxiCompany;vehicle.recovery=worldClock+30;
 }
 p.p=vehicle.p;p.a=vehicle.angle;vehicle.mine=true;streetCameraPending=true;streetCameraRoadAligned=true;
}
void streetDrive(Controls c,double dt){
 if(s.time<arrestedUntil)return;
 auto &v=parking[mounted];
 bool cycle=v.type==ParkedCycle;
 double top=cycle?(c.fast?185.:128.):v.type==ParkedMotor?320.:v.type==SwampBuggy?190.:v.type==Airboat?220.:265.;
 if(v.hp<=0){v.speed=v.lateral=0;return;}
 if(v.type==Helipad||v.type==ParkedHelicopter||v.type==ParkedPlane){flyStreetHelicopter(c,dt);return;}
 if(v.flat){top*=.45;v.angle+=dt*.12*clamp(v.speed/200.,-1.,1.);}
 V q;
 if(cycle||v.type==Airboat){
  v.speed=clamp(v.speed-c.y*dt*(cycle?105.:185.),-top*.35,top);
  if(!c.y||(!cycle&&c.fast))v.speed*=pow(!cycle&&c.fast?.012:.38,dt);
  v.angle+=c.x*dt*(cycle?3.6:2.5)*clamp(v.speed/38.,-1.,1.);
  q=v.p+dir(v.angle)*(v.speed*dt);
 }else q=rollVehicle(v,c,dt,top);
 // The opening chase is penned to the road: the shoulder acts as a wall.
 if((chapter==Chase||chapter==Roadblock)&&editedRoad(v.p)&&!editedRoad(q)){
  V along{q.x,v.p.y},across{v.p.x,q.y};
  if(editedRoad(along))q=along;else if(editedRoad(across))q=across;else{v.speed=v.lateral=0;return;}
  v.speed*=pow(.3,dt);v.lateral=0;
 }
 // Hitting something flat out does real damage.
 bool hard=abs(v.speed)>170;
 if(!rideGround(q,v.type,v.type==ParkedCar?14:8)){v.speed=v.lateral=0;if(hard)damageVehicle(v);return;}
 if(carBlocks(v.p,q,v.angle,&v)){v.speed*=-.25;v.lateral=0;if(hard)damageVehicle(v);return;}
 hitKit(v.p,q,v.angle,v.speed);
 for(auto &person:people)if(person.hp>0&&abs(v.speed)>65&&(person.p-q).len()<24)injurePerson(person);
 double moved=(q-v.p).len();
 if(!cycle&&v.type!=Airboat)churnMud(v,c,dt,moved);
 v.travel+=moved;me().p=v.p=q;me().a=v.angle;
 if(c.drift&&!cycle&&v.type!=ParkedMotor&&v.type!=Airboat&&moved>0&&
    abs(v.speed)>60&&abs(v.lateral)>20)emitDriftSmoke(v);
}
void coastTick(double dt){
 for(auto &v:parking){
  if(!v.rolling)continue;
  v.speed*=pow(.35,dt);v.speed-=clamp(v.speed,-40*dt,40*dt);
  v.lateral*=exp(-6*dt);
  V q=v.p+dir(v.angle)*(v.speed*dt)+dir(v.angle+PI/2)*(v.lateral*dt);
  bool crash=!rideGround(q,v.type,v.type==ParkedCar?14:8)||carBlocks(v.p,q,v.angle,&v);
  if(crash&&abs(v.speed)>170)damageVehicle(v);
  if(crash||abs(v.speed)<8){v.speed=v.lateral=0;v.rolling=false;continue;}
  hitKit(v.p,q,v.angle,v.speed);
  for(auto &person:people)if(person.hp>0&&abs(v.speed)>65&&(person.p-q).len()<24)injurePerson(person);
  v.travel+=(q-v.p).len();v.p=q;
 }
}
void rideTick(double dt){
 for(auto &r:riders){
  bool foot=r.type==Walker||r.type==PatrolFoot;
  bool cycle=r.type==Cyclist||r.type==CycleCop;
  bool car=r.type==TrafficCar||r.type==PatrolCar||r.type==CityBus;
  auto here=streetAt(r.p);
  if(r.remaining<=0){
   if(r.wait>0){r.wait-=dt;continue;}
   if(r.type==CityBus&&here.stop&&!r.boarding){r.wait=2;r.boarding=true;continue;}
   bool onRoad=editedRoad(r.p);
   for(int turn:{0,1,3,2}){
    int h=(r.heading+turn)%4;
    V d=directions[h]*TerrainCell;
    auto next=streetAt(r.p+d);
    if(foot){
     if(walkingPath(here.surface)&&!walkingPath(next.surface))continue;
    }else if(cycle&&here.surface==BikeLane){
     if(next.surface!=BikeLane&&next.surface!=Crosswalk)continue;
    }else{
     if((car||onRoad)&&!editedRoad(r.p+d))continue;
     if(r.type==CityBus&&!next.bus)continue;
     if((turn==1&&here.noRight)||(turn==3&&here.noLeft))continue;
     if((here.heading>=0&&here.heading!=h)||next.heading==(h+2)%4)continue;
    }
    if(!openAt(r.p+d*.5)||!openAt(r.p+d))continue;
    if(!foot&&next.control==TrafficLight&&!greenLight(s.time,h))break;
    if(!foot&&next.control==StopSign&&!r.stopped){r.stopped=true;r.wait=.9;break;}
    if(!foot)trafficVisits[terrainKey(r.p)]++;
    r.heading=h;r.remaining=TerrainCell;r.stopped=r.boarding=false;break;
   }
  }
  double speed=foot?53.:cycle?108.:car?175.:210.;
  if(!foot&&here.limit)speed=min(speed,here.limit*32.);
  double step=min(r.remaining,dt*speed);
  r.p=r.p+directions[r.heading]*step;r.travel+=step;r.remaining-=step;
 }
}
bool saveDraft(bool leave){
 // Keep the previous map before a wipe or canvas-size migration.
 if((world.legacySize||wipeBackup||(wipedList(draft)&&!wipedList(editOriginal)))&&filesystem::exists(world.path)){
  // Take the first free name so no earlier backup is ever replaced.
  error_code ec;string backup=world.path+".bak";
  for(int n=1;filesystem::exists(filesystem::symlink_status(backup,ec));n++)backup=world.path+".bak."+to_string(n);
  filesystem::copy_file(world.path,backup,ec);
  if(ec){editStatus="BACKUP FAILED / NOT SAVED";return false;}
 }
 if(!world.write(draft)){editStatus="WRITE FAILED";return false;}
 wipeBackup=false;world.legacySize=false;world.image=originalImage=terrainImage;
 world.roads=originalRoads=roadPaths;
 world.objects=draft;applyTerrain(draft);editOriginal=draft;history.clear();future.clear();editStatus="SAVED";
 if(leave){beginRidePreview();view=0;camera=focus();note("WORLD SAVED");continueGame();camera=focus();}
 return true;
}
bool setPlayStart(V q){
 if(streetKey(q)<0){editStatus="START OUTSIDE MAP / CLICK LAND OR ROAD";return false;}
 if(any_of(draft.begin(),draft.end(),[&](const Prop &a){return a.type==DoorFrame&&samePlace(a.p,q,3);})){
  editStatus="PLACE START BESIDE THE DOOR";return false;
 }
 if(!walk(q)){editStatus="START BLOCKED / CLICK OPEN LAND OR ROAD";return false;}
 if(afloat()){boat().v=0;trip().boat=-1;}
 playStart=me().p=q;startSet=true;placingStart=false;mounted=-1;me().car=-1;
 editStatus="START PLACED / CLICK PLAYTEST";
 return true;
}
void playDraft(){
 if(terrainOnly&&startSet&&!walk(playStart)){editStatus="START BLOCKED / SET A NEW START";return;}
 if(terrainOnly&&startSet){
  if(afloat()){boat().v=0;trip().boat=-1;}
  me().p=playStart;me().car=-1;
 }
 world.image=terrainImage;
 world.roads=roadPaths;
 world.objects=draft;applyTerrain(draft);beginRidePreview();editPlay=true;view=0;camera=focus();note("BUILDER PLAYTEST   /   F12 TO RETURN",5);
 continueGame();camera=focus();
}
void discardDraft(){
 terrainImage=world.image=originalImage;
 roadPaths=world.roads=originalRoads;
 world.objects=editOriginal;applyTerrain(editOriginal);beginRidePreview();editPlay=false;view=0;camera=focus();note("DRAFT DISCARDED",2);continueGame();camera=focus();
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
 editCheckpoint();draft.insert(draft.end(),added.begin(),added.end());applyTerrain(draft);
 selected=-1;editAnchorSet=false;editPolygon.clear();
 editStatus=blockedGroups.empty()?"CITY ADDED / U UNDO":"CITY ADDED / "+to_string(blockedGroups.size())+" BUILDINGS SKIPPED";
 return true;
}
void eraseStroke(const vector<V> &cells){
 unordered_set<int> targets;
 for(auto q:cells)if(q.x>=0&&q.x<MX&&q.y>=0&&q.y<MY){
  int key=terrainKey(q);
  if(erasedCells.insert(key).second)targets.insert(key);
 }
 if(targets.empty())return;
 // Remove only the last visible placement per cell, even when the brush doubles back.
 vector<size_t> hits;
 for(size_t i=draft.size();i--&&!targets.empty();){
  auto &a=draft[i];
  if(a.type!=WorldWipe&&layerShown(a.type)&&targets.erase(terrainKey(a.p)))hits.push_back(i);
 }
 if(terrainOnly&&layerShown(LandPaint))for(int key:targets)if(terrainImage.get(key)){
  if(!editDragRecorded)editCheckpoint();
  editDragRecorded=true;terrainImage.set(key,NaturalInk);editStatus="ERASED / U UNDO";
 }
 if(hits.empty())return;
 if(!editDragRecorded)editCheckpoint();
 editDragRecorded=true;
 size_t out=hits.back();
 for(size_t i=out;i<draft.size();i++){
  if(!hits.empty()&&hits.back()==i)hits.pop_back();
  else draft[out++]=draft[i];
 }
 draft.resize(out);selected=-1;applyTerrain(draft);editStatus="ERASED / U UNDO";
}
bool terrainPanel()const{return terrainOnly&&catalogue==TerrainTab&&!typing&&filter.empty();}
int groundInk(int key)const{
 int color=terrainImage.get(key);
 if(color)return color;
 return !worldWiped&&naturalLand(cellCenter(key))?LandInk:WaterInk;
}
void startBucket(V p){
 int key=streetKey(p),target=terrainInk(brush);
 if(key<0||!target)return;
 if(!layerShown(brush)){editStatus="LAYER LOCKED";return;}
 int source=groundInk(key);
 if(source==target){editStatus="ALREADY THAT COLOR";return;}
 if(waterInk(target))indexPaint();
 fillJob.image=terrainImage;fillJob.source=source;fillJob.target=target;
 fillJob.seeds.push_back(key);editStatus="FILLING / ESC CANCEL";
}
void commitBucket(){
 editCheckpoint();terrainImage=move(fillJob.image);
 editStatus="FILLED "+to_string(fillJob.count)+" CELLS / U UNDO";
 fillJob={};selected=-1;
}
// Work on a private image in bounded batches. Only adjacent rows, never
// diagonal neighbours, can seed another run across a hand-drawn coastline.
void advanceBucket(){
 auto &job=fillJob;
 int w=terrainWidth();
 int x0=mapArea.x/32,x1=(mapArea.x+mapArea.w)/32,y0=mapArea.y/32,y1=(mapArea.y+mapArea.h)/32;
 auto matches=[&](int k){return job.image.get(k)!=job.target&&groundInk(k)==job.source;};
 int budget=180000;
 while(budget>0&&!job.seeds.empty()){
  int seed=job.seeds.back();job.seeds.pop_back();--budget;
  if(!matches(seed))continue;
  int row=seed/w,begin=row*w+x0,end=row*w+x1,left=seed;
  while(left>begin&&matches(left-1))--left;
  bool above=false,below=false;
  for(int k=left;k<end&&matches(k);k++){
   job.image.set(k,job.target);++job.count;--budget;
   if(k==begin||k==end-1||row==y0||row==y1-1)job.edge=true;
   if(waterInk(job.target)&&paintObstacles.count(k))job.obstacle=true;
   bool up=row>y0&&matches(k-w),down=row<y1-1&&matches(k+w);
   if(up&&!above)job.seeds.push_back(k-w);
   if(down&&!below)job.seeds.push_back(k+w);
   above=up;below=down;
  }
 }
 if(job.seeds.empty()&&!job.edge&&!job.obstacle)commitBucket();
}
V snapRoadPoint(V q,int skipPath=-1,int skipNode=-1){
 double best=min(256.,max(32.,8/editorScale()));
 V result=q;
 for(size_t i=0;i<roadPaths.size();i++)for(size_t n=0;n<roadPaths[i].nodes.size();n++){
  if(int(i)==skipPath&&int(n)==skipNode)continue;
  V p=roadPaths[i].nodes[n];double distance=(p-q).len();
  if(distance<best){best=distance;result=p;}
 }
 return result;
}
void finishRoad(){
 if(roadDraftNodes.size()<2){editStatus="ADD AT LEAST TWO ROAD POINTS";return;}
 editCheckpoint();roadPaths.push_back({roadDraftKind,move(roadDraftNodes)});
 roadDraftNodes.clear();applyTerrain(draft);selected=-1;
 roadSelected=int(roadPaths.size())-1;roadNode=-1;
 editStatus="ROAD BUILT / SELECT TO MOVE POINTS / U UNDO";
}
void bulldozeRoad(V q){
 if(!layerShown(RoadPaint)){editStatus="LAYER LOCKED";return;}
 int road=roadPathAt(q,max(16.,6/editorScale()));
 if(road<0){editStatus="NO ROAD HERE";return;}
 editCheckpoint();roadPaths.erase(roadPaths.begin()+road);
 roadSelected=roadNode=selected=-1;applyTerrain(draft);
 editStatus="ROAD REMOVED / U UNDO";
}
bool beginRoadNode(V q){
 if(!networkTool(brush)||editMode!=EditSelect||!layerShown(RoadPaint))return false;
 double best=min(256.,max(32.,10/editorScale()));
 roadSelected=roadNode=-1;
 for(size_t i=0;i<roadPaths.size();i++)for(size_t n=0;n<roadPaths[i].nodes.size();n++){
  double d=(roadPaths[i].nodes[n]-q).len();
  if(d<best){best=d;roadSelected=int(i);roadNode=int(n);}
 }
 if(roadSelected<0){editStatus="CLICK A ROAD POINT TO EDIT";return false;}
 roadNodeDragging=true;roadNodeRecorded=false;selected=-1;
 editStatus="DRAG POINT / X DELETE ROAD";
 return true;
}
void moveRoadNode(V q){
 if(!roadNodeDragging||roadSelected<0||roadNode<0||streetKey(q)<0)return;
 q=snapRoadPoint(q,roadSelected,roadNode);
 auto &node=roadPaths[roadSelected].nodes[roadNode];
 if(samePlace(q,node,1))return;
 if(!roadNodeRecorded){editCheckpoint();roadNodeRecorded=true;}
 node=q;applyTerrain(draft);editStatus="ROAD POINT MOVED / U UNDO";
}
void chooseTool(int mode){
 if(!roadDraftNodes.empty()&&mode!=EditPaint){editStatus="FINISH OR CANCEL THE ROAD FIRST";return;}
 if(networkTool(brush)&&mode!=EditPaint&&mode!=EditSelect&&mode!=EditErase){editStatus="ROAD TOOL: PAINT, SELECT OR BULLDOZE";return;}
 bendSet=bucket=false;blockCopy.clear();blockInk.clear();
 if(mode!=EditSelect)selected=-1;
 editDragging=false;editMode=mode;editAnchorSet=false;editPolygon.clear();
 editStatus=editModes[mode];
}
void paint(bool erase){
 if(paintPrompt()||importConfirm||cityConfirm||wipeConfirm)return;
 int x=int(mouse.at.x),y=int(mouse.at.y);
 if(x<0||x>=W||y<0||y>=H)return;
 if(vehicleBrowser){
  if(y>=110&&y<398&&x>=168&&x<792){
   int model=vehiclePage*24+((y-110)/72)*6+(x-168)/104+1;
   if(model<=int(citySpriteCount)){
    if(hasSelection()){
     if(!layerShown(draft[selected].type)){editStatus="LAYER LOCKED";return;}
     if(draft[selected].price!=model){editCheckpoint();draft[selected].price=model;}
    }
    vehicleSprite=model;vehicleBrowser=false;editStatus="VEHICLE MODEL "+to_string(model);
   }
  }else if(y>=410&&y<448){
   if(x>=168&&x<350)vehiclePage=max(0,vehiclePage-1);
   else if(x>=610&&x<792)vehiclePage=min((int(citySpriteCount)-1)/24,vehiclePage+1);
   else if(x>=390&&x<570){vehicleBrowser=false;editStatus="VEHICLE BROWSER CLOSED";}
  }
  return;
 }
 if(terrainOnly&&startButton.covers(mouse.at)){
  if(!roadDraftNodes.empty()){editStatus="FINISH OR CANCEL THE ROAD FIRST";return;}
  placingStart=!placingStart;editDragging=false;
  editStatus=placingStart?"CLICK OPEN LAND OR ROAD / ESC CANCEL":"START PLACEMENT CANCELLED";
  return;
 }
 if(placingStart){
  if(editCanvas())setPlayStart(spot());
  else editStatus="CLICK OPEN LAND OR ROAD / ESC CANCEL";
  return;
 }
 if(y<40){
  if(!roadDraftNodes.empty()){editStatus="FINISH OR CANCEL THE ROAD FIRST";return;}
  catalogue=x/tabWidth;filter.clear();typing=false;paletteTop=0;
  auto choices=palette();
  if(!choices.empty())pickBrush(choices.front());
  else chooseTool(EditSelect);
  return;
 }
 if(x<184&&y<458){
  if(y<cardTop){
   if(x<150){typing=false;editKey('/');}
   else{typing=false;filter.clear();paletteTop=0;}
   return;
  }
  if(terrainPanel()&&y>=310){
   if(y<345){chooseTool(EditPaint);brushRadius=0;}
   else if(y<380){chooseTool(EditPaint);bucket=true;editStatus="BUCKET / CLICK INSIDE AN OUTLINE";}
   else if(y<417){forceWipe=true;wipeConfirm=true;}
   else if(worldWiped)editKey('0');
   return;
  }
  if(y>=cardTop+cardCount/2*cardHeight){scrollPalette(x<92?-cardCount/2:cardCount/2);return;}
  int tall=terrainPanel()?groundHeight:cardHeight;
  auto choices=palette();int idx=(terrainPanel()?0:paletteTop)+2*((y-cardTop)/tall)+x/cardWidth;
  if(idx<int(choices.size())){
   int type=choices[idx];
   if(x%cardWidth>=69&&(y-cardTop)%tall<(terrainPanel()?15:20)){
    favorites[type]=!favorites[type];scrollPalette(0);
    editStatus=favorites[type]?"ADDED TO FAVORITES":"REMOVED FROM FAVORITES";
   }else{
    bool keepBucket=bucket&&terrainInk(type);
    pickBrush(type);bucket=keepBucket;
   }
  }
  return;
 }
 if(typing){typing=editDragging=false;return;}
 if(y>=510){editKey(studioKeys[x/actionWidth]);return;}
 if(mouse.at.x>=744){
  if(mouse.at.y>=toolTop&&mouse.at.y<toolTop+toolHeight*EditModes){
   chooseTool(int(mouse.at.y-toolTop)/toolHeight);return;
  }
  if(mouse.at.y>=305&&mouse.at.y<385){editLayer=int(mouse.at.y-305)/20;editVisible^=1u<<editLayer;return;}
  if(y>=391&&y<457){
   if(networkTool(brush)&&editMode==EditPaint&&y>=421&&y<451){
    if(x<852)finishRoad();
    else{roadDraftNodes.clear();editStatus="ROAD CANCELLED";}
    return;
   }
   auto a=activeProp();
   if(studioTool(a.type)){
    if(y>=402&&y<421&&x>=870&&x<950)editKey('o');
    else if(y>=426&&y<452&&x>=753&&x<951)setFinish(1+(x-753)/22);
   }else if(a.type==SpriteCar&&y>=402&&y<421&&x>=753&&x<868){
    if(hasSelection()&&!layerShown(a.type)){editStatus="LAYER LOCKED";return;}
    vehiclePage=(a.price-1)/24;vehicleBrowser=true;editDragging=false;
   }
   else if(a.type==SpriteCar&&y>=402&&y<421&&x>=870&&x<950)editKey('o');
   else if(a.type==SpriteCar&&y>=421&&y<451&&x>=753&&x<950)editKey(x<852?editAdjustDown:editAdjustUp);
   else if(y>=421&&y<451&&x>=753&&x<950){
    if(directionalTool(a.type))editKey('o');
    else if(a.type==SpeedLimit||floorCountTool(a.type)||radiusTool(a.type)||a.type==FuelPoint)editKey(x<852?editAdjustDown:editAdjustUp);
   }
  }
  return;
 }
 if(!editCanvas())return;
 V q=spot();
 if(terrainOnly&&streetKey(q)<0){editStatus="OUTSIDE MAP / ZOOM IN OR PAN TO THE OCEAN";return;}
 if(bucket){startBucket(q);return;}
 if(networkTool(brush)&&editMode==EditPaint){
  if(!layerShown(RoadPaint)){editStatus="LAYER LOCKED";return;}
  q=snapRoadPoint(q);
  if(!roadDraftNodes.empty()&&samePlace(roadDraftNodes.back(),q,1)){editStatus="CHOOSE A DIFFERENT POINT";return;}
  if(roadDraftNodes.empty())roadDraftKind=brush-RoadDirt;
  roadDraftNodes.push_back(q);selected=-1;
  editStatus="DRAG AND RELEASE TO BUILD / ESC CANCEL";
  return;
 }
 if(networkTool(brush)&&editMode==EditSelect){beginRoadNode(q);return;}
 if(editMode==EditErase){
  if(networkTool(brush))bulldozeRoad(q);else eraseStroke(brushCells(q));
  return;
 }
 if(erase){editCells(brushCells(q),true);return;}
 if(editMode==EditSelect){selected=propAt(q);editStatus=selected>=0?"SELECTED":"EMPTY CELL";return;}
 if(editMode==EditBlock){blockClick(q);return;}
 if(editMode==EditPolygon){
  if(editPolygon.size()>=64){editStatus="POLYGON POINT LIMIT";return;}
  editPolygon.push_back(q);editStatus="ADD POINTS / ENTER FILLS";return;
 }
 if(editMode==EditLine||editMode==EditBox||editMode==EditCurve||editMode==EditRing){
  if(!editAnchorSet){editAnchor=q;editAnchorSet=true;editStatus=editMode==EditCurve?"CHOOSE BEND":editMode==EditRing?"CHOOSE RADIUS":"CHOOSE END";return;}
  if(editMode==EditCurve&&!bendSet){bend=q;bendSet=true;editStatus="CHOOSE END";return;}
  if(markingTool(brush)&&editMode==EditLine){
   V d=q-editAnchor;operatorId=abs(d.x)>=abs(d.y)?0:1;
  }
  editCells(shapeCells(q));editAnchorSet=bendSet=false;return;
 }
 editCells(brushCells(q));
}
void toggleWipe(){
 editCheckpoint();
 if(wipedList(draft)&&!forceWipe){
  for(size_t i=draft.size();i--;)if(draft[i].type==WorldWipe)draft.erase(draft.begin()+i);
  editStatus="ORIGINAL MAP RESTORED / U UNDO";
 }else{draft={{WorldWipe,{}}};terrainImage={};roadPaths.clear();wipeBackup=true;editStatus="WIPED / U UNDO / S SAVES";}
 forceWipe=false;bucket=false;blockCopy.clear();blockInk.clear();editMode=EditPaint;
 if(terrainOnly){catalogue=TerrainTab;paletteTop=0;brush=LandPaint;brushRadius=0;editVisible|=1;editLayer=0;}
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
 if(phoneOpen)return;
 if(terrainOnly){
  if(mounted>=0&&(streetCameraPending||streetCameraRoadAligned)&&
     parking[mounted].type!=Helipad&&parking[mounted].type!=ParkedHelicopter&&parking[mounted].type!=ParkedPlane)
   alignStreetCamera();
  streetCameraAngle+=remainder(streetCameraTarget-streetCameraAngle,2*PI)*min(1.,dt*6);
 }
 ttl-=dt;
 for(int n=0;n<simulationSpeed;n++){s.time+=dt;rideTick(dt);cityTick(dt);coastTick(dt);}
 if(terrainOnly&&simulationSpeed)checkIncomingCall();
 auto &p=me();
 if(s.time<arrestedUntil||(terrainOnly&&s.time<rayDownUntil)){
  camera=camera+(p.p-camera)*min(1.,dt*6);return;
 }
 if(file().yielded){
  if(c.x||c.y||c.fast){file().yielded=false;pinned=0;note("RESISTING ARREST");}
  else return;
 }
 V beforeMove=p.p;
 if(mounted>=0)driveTick(c,dt);
 else if(afloat())sail(c,dt);else if(p.car>=0)drive(p,c,dt);else stride(c,dt);
 if(mounted<0&&serviceSolid(p.p))p.p=beforeMove;
 V z=me().p;z.x=clamp(z.x,250.,MX-250.);z.y=clamp(z.y,180.,MY-180.);
 camera=camera+(z-camera)*min(1.,dt*6);
}
// Keys that cannot reach a built-in service, character or landmark.
void blankKey(int key){
 syncWorld();
 if(s.time<arrestedUntil||(terrainOnly&&s.time<rayDownUntil))return;
 if(terrainOnly&&routeMapKey(key))return;
 if(terrainOnly&&view==6){if(key==27)clickWheel(false);return;}
 if(terrainOnly&&view==7){storageKey(key);return;}
 if(terrainOnly&&key==9&&!view){
  if(mounted>=0)cycleVehicleWeapon();else holdWheel(true);
  return;
 }
 if(terrainOnly&&phoneOpen&&!view){
  if(key==1073741893)startEdit();
  else if(key==27||key=='e'){phoneOpen=false;ttl=0;}
  else if(key>='1'&&key<='3')phoneCall(key);
  return;
 }
 if(terrainOnly&&view==1){menuKey(key);return;}
 if(terrainOnly&&view==16){marketKey(key);return;}
 if(key==27){view=view?0:1;menuPage=menuRow=0;confirmNew=false;return;}
 if(terrainOnly){
  if(key==1073741893)startEdit();
  if(!view&&key=='f'&&!enterPrologueHome()&&!surrenderStreet()&&!pickWeapon()&&(mounted>=0||!useDoor()))mountStreetVehicle();
  if(!view&&key=='t')raceAction();
  if(!view&&key=='b')nextMudEvent();
  if(!view&&key=='p')callExchange();
  if(!view&&key=='e'&&!friendInteract()&&!exchangeInteract()&&!propertyInteract()&&!taxiDepotInteract()&&!safeHouse()&&!claimTowed()&&!storageInteract()&&!hireWorker())streetInteract();
  if(!view&&key=='k')propertyLocker();
  if(!view&&key=='j')dropWeapon();
  if(!view&&(key==','||key=='.'))cycle(key==','?-1:1);
  if(!view&&key=='q')attack();
  if(!view&&key=='o')changeClothes();
  if(key=='m'&&(view==0||view==3))openRouteMap();
  if(!view&&key=='x'&&autopilot){autopilot=false;note("AUTOPILOT OFF");}
  if(!view&&key=='g')throwGrenade(mouseWorld());
  if(!view&&key=='h')toggleLights();
  if(!view&&key=='y')toggleJob();
  if(!view&&(key=='['||key==']')){
   streetCameraTarget+=key==']'?PI/2:-PI/2;streetCameraPending=false;streetCameraRoadAligned=false;
   note("CAMERA ROTATED / C ALIGNS TO ROAD");
  }
  if(!view&&key=='c'){
   streetCameraPending=false;streetCameraRoadAligned=true;
   note(alignStreetCamera()?"CAMERA ALIGNED TO ROAD":"MOVE ONTO A ROAD TO ALIGN");
  }
  if(!view&&key==' ')simulationSpeed=simulationSpeed?0:1;
  if(!view&&key>='1'&&key<='3')simulationSpeed=1<<(key-'1');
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
 if(vehicleBrowser){
  if(key==27){vehicleBrowser=false;editStatus="VEHICLE BROWSER CLOSED";}
  else if(key==1073741904)vehiclePage=max(0,vehiclePage-1);
  else if(key==1073741903)vehiclePage=min((int(citySpriteCount)-1)/24,vehiclePage+1);
  return;
 }
 if(fillJob.target){
  if(key=='n'||key==27){fillJob={};editStatus="FILL CANCELLED";}
  else if(key=='y'&&fillJob.seeds.empty())commitBucket();
  return;
 }
 if(cityConfirm){
  if(key=='y'){cityConfirm=false;generateCity(cityAnchor,cityPreset);}
  else if(key=='n'||key==27){cityConfirm=false;editStatus="CITY CANCELLED";}
  return;
 }
 if(wipeConfirm){
  if(key=='y'){wipeConfirm=false;toggleWipe();}
  else if(key=='n'||key==27){wipeConfirm=forceWipe=false;editStatus="CANCELLED / MAP UNCHANGED";}
  return;
 }
 if(importConfirm){
  if(key=='y'){importConfirm=false;importDraft(editorExport());}
  else if(key=='n'||key==27){importConfirm=false;editStatus="IMPORT CANCELLED";}
  return;
 }
 bool zoomOut=key==','||(terrainOnly&&(key=='-'||key==1073741910));
 bool zoomIn=key=='.'||(terrainOnly&&(key=='+'||key=='='||key==1073741911));
 if(!typing&&(zoomOut||zoomIn)){
  editZoom=clamp(editZoom+(zoomOut?1:-1),0,maxZoom());
  editStatus=placingStart?"CLICK OPEN LAND OR ROAD / ESC CANCEL":"ZOOM 1/"+to_string(1<<editZoom);
  return;
 }
 if(placingStart){
  if(key==27){placingStart=false;editStatus="START PLACEMENT CANCELLED";}
  else editStatus="CLICK OPEN LAND OR ROAD / ESC CANCEL";
  return;
 }
 if(!pendingWater.empty()){
  if(key=='y'){
   auto cells=move(pendingWater);pendingWater.clear();
   editStatus="NO CHANGE";editCells(move(cells),pendingErase,true,pendingContinuesStroke);
  }else if(key=='n'||key==27){pendingWater.clear();editStatus="EDIT CANCELLED";}
  else return;
  editDragRecorded=false;
  return;
 }
 if(typing){
  if(key==27||key==13){
   typing=false;if(key==27)filter.clear();
   else{auto results=palette();if(!results.empty())pickBrush(results.front());else editStatus="NO MATCH";}
   return;
  }
  if(key==8&&!filter.empty())filter.pop_back();
  if(filter.size()<12&&(key==' '||(key>='a'&&key<='z')))filter+=char(toupper(key));
  paletteTop=0;
  return;
 }
 if(!roadDraftNodes.empty()){
  if(key==13){finishRoad();return;}
  if(key==27){roadDraftNodes.clear();editStatus="ROAD CANCELLED";return;}
  if(key=='u'){roadDraftNodes.pop_back();editStatus="LAST ROAD POINT REMOVED";return;}
  if(key=='s'||key=='v'||key=='e'||key=='b'||key=='g'||key=='0'||key=='r'||key==1073741893){
   editStatus="FINISH OR CANCEL THE ROAD FIRST";return;
  }
 }
 if(networkTool(brush)&&editMode==EditSelect&&roadSelected>=0&&key=='x'){
  if(!layerShown(RoadPaint)){editStatus="LAYER LOCKED";return;}
  editCheckpoint();roadPaths.erase(roadPaths.begin()+roadSelected);roadSelected=roadNode=-1;
  applyTerrain(draft);editStatus="ROAD DELETED / U UNDO";return;
 }
 if(key=='/'){filter.clear();paletteTop=0;typing=true;selected=-1;chooseTool(EditPaint);return;}
 if(key==9){cityView=(cityView+1)%CityViews;return;}
 if(key=='y'&&editMode!=EditBlock){developZones();return;}
 if(key==27&&(editAnchorSet||!blockCopy.empty()||!blockInk.empty()||!editPolygon.empty())){chooseTool(editMode);editStatus="SELECTION CANCELLED";return;}
 if(editMode==EditBlock&&(!blockCopy.empty()||!blockInk.empty())&&(key=='y'||key=='i')){
  auto transform=[&](V p){return key=='y'?p.left():V{-p.x,p.y};};
  for(auto &run:blockInk){run.start=transform(run.start);run.step=transform(run.step);}
  for(auto &a:blockCopy){
   a.p=transform(a.p);
   if(key=='i'&&(a.type==NoLeft||a.type==NoRight))a.type=a.type==NoLeft?NoRight:NoLeft;
   if(streetTool(a.type)||actorTool(a.type)||studioTool(a.type))a.owner=key=='y'?(a.owner+1)%4:(6-a.owner)%4;
  }
  return;
 }
 if(key=='z'){cityPreset=(cityPreset+1)%int(size(cityPresets));editStatus=string("CITY PRESET: ")+cityPresets[cityPreset].name;return;}
 if(key=='q'){
  if(!editCanvas()){editStatus="POINT INSIDE MAP FIRST";return;}
  cityAnchor=spot();cityConfirm=true;editStatus=string("ADD ")+cityPresets[cityPreset].name+" HERE? Y/N";return;
 }
 if(key=='['||key==']'){
  if(key==']'){
   auto next=upper_bound(begin(brushRadii),end(brushRadii),brushRadius);
   if(next!=end(brushRadii))brushRadius=*next;
  }else{
   auto previous=lower_bound(begin(brushRadii),end(brushRadii),brushRadius);
   if(previous!=begin(brushRadii))brushRadius=*--previous;
  }
  editStatus="BRUSH "+to_string(brushRadius*2+1)+" CELLS";return;
 }
 if(terrainOnly&&key=='m'){overview();return;}
 if(key=='g'){
  switchCountyBase(countyBase==CountyBase::Reference?CountyBase::Classic:CountyBase::Reference);
  return;
 }
 if(key=='k'){
  camera=terrainOnly&&countyBase==CountyBase::Reference&&!imageMap.pixels.empty()
   ?imageMapOrigin()+V{480*imageScale,710*imageScale}:terrainOnly?terrainWorld(parrotCoveCenter):parrotCoveCenter;
  editZoom=terrainOnly?6:3;outlineGuide=true;editStatus="ISLAND OUTLINE GUIDE";return;
 }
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
 if(key=='j'){paletteTop=paletteTop?0:lastPaletteRow(int(palette().size()));return;}
 if(key>='1'&&key<'1'+EditModes){chooseTool(key-'1');return;}
 if(key==13&&editMode==EditPolygon&&!editPolygon.empty()){
  auto cells=polygonCells();if(!cells.empty()){editCells(move(cells));editPolygon.clear();}return;
 }
 bool adjustDown=key==editAdjustDown||(!terrainOnly&&key=='-');
 bool adjustUp=key==editAdjustUp||(!terrainOnly&&key=='=');
 if(hasSelection()&&!layerShown(draft[selected].type)&&(key=='o'||adjustDown||adjustUp||key=='x'||key=='d'||(key>=1073741903&&key<=1073741906))){
  editStatus="LAYER LOCKED";return;
 }
 if((key=='o'||adjustDown||adjustUp)&&studioTool(activeProp().type)){
  auto a=activeProp();
  if(key!='o')setFinish(clamp(a.price+(adjustUp?1:-1),1,9));
  else{
   brushFacing=(a.owner+1)%4;
   if(hasSelection()){editCheckpoint();draft[selected].owner=brushFacing;editStatus="UNSAVED";}
  }
  return;
 }
 if(key=='o'){
  if(selected>=0&&selected<int(draft.size())){editCheckpoint();draft[selected].owner=(draft[selected].owner+1)%4;operatorId=draft[selected].owner;applyTerrain(draft);editStatus="UNSAVED";}
  else operatorId=(operatorId+1)%4;
 }
 if(adjustDown||adjustUp){
  int delta=adjustDown?-1:1;
  if(activeProp().type==SpriteCar){
   int value=clamp(activeProp().price+delta,1,int(citySpriteCount));
   if(hasSelection()&&draft[selected].price!=value){editCheckpoint();draft[selected].price=value;editStatus="UNSAVED";}
   vehicleSprite=value;return;
  }
  if(selected>=0&&selected<int(draft.size())){editCheckpoint();draft[selected].price=clamp(draft[selected].price+delta,1,9);price=draft[selected].price;applyTerrain(draft);editStatus="UNSAVED";}
  else price=clamp(price+delta,1,9);
 }
 if(key=='p'){
  int i=propAt(spot());if(i>=0){
   auto a=draft[i];pickBrush(a.type);
   if(studioTool(a.type)){brushFacing=a.owner;finish=a.price;}else{operatorId=a.owner;if(a.type==SpriteCar)vehicleSprite=a.price;else price=a.price;}
   filter.clear();catalogue=brushCategory(brush);paletteTop=0;editStatus="SAMPLED";return;
  }
  int keyAtPointer=streetKey(spot());
  int color=terrainOnly&&keyAtPointer>=0?groundInk(keyAtPointer):NaturalInk;
  if(color&&layerShown(LandPaint)){catalogue=TerrainTab;paletteTop=0;pickBrush(inkBrushes[color]);editStatus="SAMPLED";return;}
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
 if(hasSelection()&&draft[selected].type>=SofaSeat&&
    (key=='d'||(key>=1073741903&&key<=1073741906))){
  Prop item=draft[selected];
  V q=key=='d'?spot():item.p+V{double((key==1073741903)-(key==1073741904))*32,double((key==1073741905)-(key==1073741906))*32};
  if(key=='d'&&samePlace(q,item.p,2))q.x+=32;
  if(key=='d'&&!editCanvas()){editStatus="POINT INSIDE MAP FIRST";return;}
  if(!openAt(q)){editStatus="NEED CLEAR LAND";return;}
  for(auto &other:draft)if(placementSlot(other.type)==placementSlot(item.type)&&samePlace(q,other.p,3)){
   editStatus="CELL OCCUPIED";return;
  }
  editCheckpoint();item.p=q;
  if(key=='d'){selected=int(draft.size());draft.push_back(item);}else draft[selected]=item;
  applyTerrain(draft);editStatus="UNSAVED";return;
 }
 if(selected>=0&&selected<int(draft.size())&&(terrainProp(draft[selected].type)||draft[selected].type==RoadPaint||draft[selected].type==ClearNature||draft[selected].type==TownBuilding||draft[selected].type>=Sidewalk)&&
    (key=='d'||key==1073741904||key==1073741903||key==1073741906||key==1073741905)){
  editStatus="PAINT OR ERASE MAP CELLS";return;
 }
 if(key=='d'&&selected>=0&&selected<int(draft.size())){
  Prop copy=draft[selected];V q=spot();if(samePlace(copy.p,q,2))q.x+=32;
  if(q.x>=0&&q.x<MX&&q.y>=0&&q.y<MY){editCheckpoint();copy.p=q;draft.push_back(copy);applyTerrain(draft);selected=int(draft.size())-1;editStatus="DUPLICATED";}return;
 }
 if(selected>=0&&selected<int(draft.size())&&(key==1073741904||key==1073741903||key==1073741906||key==1073741905)){
  V delta{double((key==1073741903)-(key==1073741904))*32,double((key==1073741905)-(key==1073741906))*32};
  V q=draft[selected].p+delta;if(q.x>=0&&q.x<MX&&q.y>=0&&q.y<MY){editCheckpoint();draft[selected].p=q;applyTerrain(draft);editStatus="UNSAVED";}return;
 }
 if(key=='u'||key=='r'){
  auto &from=key=='u'?history:future;auto &to=key=='u'?future:history;
  if(!from.empty()){
   to.push_back({move(draft),move(terrainImage),move(roadPaths),wipeBackup});
   wipeBackup=from.back().backup;
   draft=move(from.back().objects);terrainImage=move(from.back().image);roadPaths=move(from.back().roads);from.pop_back();
   applyTerrain(draft);selected=roadSelected=roadNode=-1;roadNodeDragging=false;editAnchorSet=false;editStatus="UNSAVED";
  }
 }
 if(key=='g')invincible=!invincible;
 if(key=='i')masterKeys=!masterKeys;
 if(key=='t'){
  if(terrainOnly){
   if(!editCanvas()){editStatus="POINT TO THE MAP AND PRESS T";return;}
   setPlayStart(spot());return;
  }
  if(worldWiped&&!terrainOnly&&!held)enterBlank();
  V q=spot();
  bool doorway=any_of(draft.begin(),draft.end(),[&](const Prop &a){return a.type==DoorFrame&&samePlace(a.p,q,3);});
  if(doorway){editStatus="PLACE BESIDE THE DOOR";return;}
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
