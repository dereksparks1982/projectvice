#pragma once
struct Model {const char* name;int price,top,shape;};
constexpr Model rangeBook[]={
 {"MARLIN V8",650,293,0},{"PALM SEDAN",185,255,1},{"ESTATE SIX",205,240,2},
 {"DUSTER PICKUP",225,222,3},{"ORCHID LX",860,280,4},{"MARLIN GT",910,330,0},
 {"VISTA VAN",290,209,5},{"CAY COMPACT",135,232,6},{"PELICAN CABRIO",1250,327,7},
 {"BARRACUDA SPECIAL",1950,355,0},{"REEF 125",110,244,8},{"BAY CHOPPER",295,298,9},
 {"STATE 900",420,322,10},{"RIPTIDE 750",510,341,11},{"SCRAMBLER",170,273,12},
 {"SEABIRD WAGON",390,266,2},{"MANATEE 4X4",615,242,3},{"PALM TAXI",215,233,1},
 {"DUCHESS ROYALE",1660,307,4},{"CALYPSO",970,312,7},{"MANTA COUPE",1270,337,0},
 {"CRAB POT VAN",250,208,5},{"SAND FLEA",150,249,6},{"BAHIA DELUXE",740,279,4},
 {"TERRAPIN DOZER",1800,82,13},{"GATOR EXCAVATOR",2100,68,14}
};
struct Rubber {double psi=32,loss=0;};
struct Title {unsigned serial=0;double travel=0;int model=0;Rubber tyre[4];double wantedUntil=0;};
struct Driver {
 int known=-1,callerCar=-1,sales=0,garage=0;
 double stall=0,route=0;V detour;
 int bays[8]{};int opinion=0;bool contact[2]{}; // opinion is retained for existing save compatibility
};
struct MotorPool {unsigned seq=30000;Title title[fleet];Driver driver[2];int inviting=-1;bool accepted=false;double nextInvite=50,expires=0,watch=0;V meet;};
constexpr V homes[]={{1300,1515},{6590,1045}};
constexpr V lot{1470,1048},yard{5905,870};
constexpr V pads[]={{828,1053},{6380,873},{12800,4247},{5760,10008},{12480,16460},{4800,15110},{9860,27000},{1520,29200}};
enum Tool {Grass,Sand,Asphalt,Paving,Palm,Bush,Flower,Crate,Bench,Lamp,Dealer,Chop,Helipad,FuelPoint,Clinic,LandPaint,WaterPaint,Pine,Rock,RoadPaint,ClearNature,TownBuilding,Cyclist,CycleCop,MotorRider,MotorCop,
 Sidewalk,Crosswalk,BikeLane,Parking,OneWay,SpeedLimit,TrafficLight,StopSign,
 Residential,Commercial,Industrial,FarmZone,MixedUse,ParkZone,
 PowerPlant,WaterTower,FireStation,PoliceStation,Hospital,
 Walker,PatrolFoot,TrafficCar,PatrolCar,ParkedCar,ParkedMotor,ParkedCycle,
 NoLeft,NoRight,BusRoute,BusStop,CityBus,
 SewerWorks,WasteDepot,PowerLine,WaterPipe,SewerPipe,
 PlankFloor,TileFloor,CarpetFloor,WallPanel,WindowPanel,DoorFrame,FencePanel,GateFrame,
 SofaSeat,Armchair,DiningTable,DiningChair,SingleBed,WritingDesk,Bookshelf,KitchenSink,Fridge,StoveTop,ToiletSeat,Bathtub,
 Mailbox,TrashCan,Dumpster,Hydrant,PhoneBooth,NewsBox,BikeRack,Bollard,Planter,StreetSign,NeonSign,BeachShade,DirtPaint,RockPaint,SwampPaint,
 RoadDirt,RoadTwo,RoadFour,RoadSix,MarkYellow,MarkWhite,MarkClear,DeepPaint,ShallowPaint,BogPaint,MudPaint,MarshPaint,ForestPaint,ConcretePaint,
 FishHouse,BaitShop,BoatWorks,GeneralStore,Diner,Motel,WarehouseLot,Bank,SafeHouse,SwampBuggy,Airboat,GunStore,Gunsmith,ParkedPickup,ParkedVan,
 SpriteCar,ParkedHelicopter,ParkedPlane,RunwayMarking,ToolsCount};
constexpr const char* brushes[]={"GRASS","SAND","TARMAC","PAVING","PALM","BUSH","FLOWERS","CRATE","BENCH","LAMP","CAR LOT","CHOP SHOP","HELIPAD","FUEL PUMP","FIRST AID","LAND","WATER","PINE","ROCK","ROAD","CLEAR TREES","BUILDING","CYCLIST","BICYCLE COP","MOTORCYCLIST","MOTOR COP",
 "SIDEWALK","CROSSWALK","BIKE LANE","PARKING","ONE WAY","SPEED LIMIT","SIGNAL","STOP SIGN",
 "RESIDENTIAL","COMMERCIAL","INDUSTRIAL","FARM","MIXED USE","PARK",
 "POWER PLANT","WATER TOWER","FIRE STATION","POLICE HQ","HOSPITAL",
 "PEDESTRIAN","FOOT COP","TRAFFIC CAR","PATROL CAR","PARKED CAR","PARKED MOTO","PARKED BIKE",
 "NO LEFT","NO RIGHT","BUS ROUTE","BUS STOP","CITY BUS",
 "SEWER WORKS","WASTE DEPOT","POWER LINE","WATER PIPE","SEWER PIPE",
 "WOOD FLOOR","TILE FLOOR","CARPET","WALL","WINDOW","DOORWAY","FENCE","GATE",
 "SOFA","ARMCHAIR","TABLE","CHAIR","BED","DESK","BOOKSHELF","SINK","FRIDGE","STOVE","TOILET","BATHTUB",
 "MAILBOX","TRASH CAN","DUMPSTER","HYDRANT","PHONE BOOTH","NEWS BOX","BIKE RACK","BOLLARD","PLANTER","STREET SIGN","NEON SIGN","PARASOL","DIRT","ROCK","SWAMP",
 "DIRT ROAD","2 LANE","4 LANE","6 LANE","YELLOW LINE","WHITE LINE","ERASE LINES","DEEP SEA","SHALLOWS","BOG WATER","MUD","MARSH","FOREST","CONCRETE",
 "FISH HOUSE","BAIT & TACKLE","BOAT REPAIR","GENERAL STORE","DINER","MOTEL","WAREHOUSE","BANK","SAFE HOUSE","SWAMP BUGGY","AIRBOAT","GUN STORE","GUNSMITH","PARKED PICKUP","PARKED VAN",
 "CITY VEHICLE","HELICOPTER","SMALL PLANE","RUNWAY MARK"};
static_assert(size(brushes)==ToolsCount);
bool businessTool(int t){return (t>=FishHouse&&t<=SafeHouse)||t==GunStore||t==Gunsmith;}
bool buildingTool(int t){return t==TownBuilding||businessTool(t);}
unordered_map<int,int> buildingTypes;
struct BuildingArt{int x,y,w,h,sprite;};
unordered_map<int,BuildingArt> buildingArt;
ReferenceImage buildingAtlas;
struct StoredWeapon{int weapon,rounds=0,reserve=0,finish=0,part=0;};
string gunName(int weapon,int finish=0,int part=0){
 static constexpr const char *finishes[]={"","BLUED ","NICKEL ","PARKERIZED "};
 return string(finishes[finish])+(part==1?"MATCH ":part==2?"TUNED ":"")+gear[weapon].name;
}
bool studioTool(int t){return t>=PlankFloor&&t<=BeachShade;}
bool floorTool(int t){return t>=PlankFloor&&t<=CarpetFloor;}
bool networkTool(int t){return t>=RoadDirt&&t<=RoadSix;}
bool markingTool(int t){return t>=MarkYellow&&t<=MarkClear;}
bool solidPanel(int t){return t==WallPanel||t==WindowPanel||t==FencePanel;}
constexpr U finishes[]={0xd81e3c,0xffd23f,0x2fbf71,0x19c3c8,0xb8bcc8,0x6a3fa0,0xff4fa3,0xf2efe6,0x1c1c24};
bool zoneTool(int t){return t>=Residential&&t<=ParkZone;}
bool facilityTool(int t){return (t>=PowerPlant&&t<=Hospital)||t==SewerWorks||t==WasteDepot;}
bool utilityTool(int t){return t>=PowerLine&&t<=SewerPipe;}
constexpr int sources[]={PowerPlant,WaterTower,SewerWorks};
constexpr U utilityColors[]={gold,ice,0xc89866};
constexpr int coverageSites[]={FireStation,PoliceStation,Hospital,WasteDepot};
enum CityView {NormalView,ZoneView,PowerView,WaterView,SewerView,FireView,PoliceView,HospitalView,WasteView,FlowView,CityViews};
bool streetTool(int t){return (t>=Sidewalk&&t<=StopSign)||(t>=NoLeft&&t<=BusStop);}
bool roadControl(int t){return (t>=OneWay&&t<=StopSign)||(t>=NoLeft&&t<=BusStop);}
bool needsRoad(int t){return markingTool(t)||roadControl(t)||t==Crosswalk||t==TrafficCar||t==PatrolCar||t==CityBus||t==RunwayMarking;}
bool openTopped(int type){return type==SwampBuggy||type==Airboat;}
bool parkedTool(int t){return (t>=ParkedCar&&t<=ParkedCycle)||t==SwampBuggy||t==Airboat||t==ParkedPickup||t==ParkedVan||t==SpriteCar||t==ParkedHelicopter||t==ParkedPlane;}
bool actorTool(int t){return (t>=Cyclist&&t<=MotorCop)||(t>=Walker&&t<=ParkedCycle)||t==CityBus||parkedTool(t);}
bool directionalTool(int t){return markingTool(t)||t==OneWay||t==Parking||t==Crosswalk||t==BikeLane||actorTool(t)||t==RunwayMarking;}
bool floorCountTool(int t){return buildingTool(t)||(zoneTool(t)&&t!=FarmZone&&t!=ParkZone);}
bool radiusTool(int t){return (t>=FireStation&&t<=Hospital)||t==WasteDepot;}
bool pathTool(int t){return t==RoadPaint||t==Sidewalk||t==BikeLane||t==Crosswalk||t==BusRoute||utilityTool(t);}
constexpr U zoneColors[]={0x66bc79,0x609cdd,0xe7ad55,0xbdca68,0xba82cf,0x278862};
enum Department {TerrainTab,RoadsTab,ZoningTab,ServicesTab,PeopleTab,NatureTab,VehiclesTab,UtilitiesTab,BuildingsTab,InteriorsTab,TransitTab};
constexpr const char* categories[]={"TERRAIN","ROADS","ZONING","SERVICES","PEOPLE","NATURE","VEHICLES","UTILITIES","BUILDINGS","INTERIORS","TRANSPORT","FAVORITES"};
constexpr int tabWidth=W/size(categories),favoriteTab=size(categories)-1;
constexpr int cardTop=74,cardHeight=58,cardWidth=92,cardCount=12,groundHeight=33;
constexpr const char* studioActions[]={"UNDO","REDO","BRUSH -","BRUSH +","ZOOM IN","ZOOM OUT","MAP","VIEWS","SAVE","PLAYTEST"};
constexpr int studioKeys[]={'u','r','[',']',',','.','m',9,'s','v'};
constexpr int actionWidth=W/size(studioActions);
static_assert(size(studioActions)==size(studioKeys));
int brushCategory(int t){
 if(t==LandPaint||t==WaterPaint||t==Grass||t==Sand||(t>=DirtPaint&&t<=SwampPaint)||(t>=DeepPaint&&t<=ConcretePaint))return TerrainTab;
 if(networkTool(t)||markingTool(t)||t==RunwayMarking)return RoadsTab;
 if(t==BusRoute||t==BusStop||t==CityBus||t==Helipad)return TransitTab;
 if(streetTool(t)||t==RoadPaint||t==Asphalt||t==Paving||t==Bollard||t==StreetSign||t==BikeRack)return RoadsTab;
 if(zoneTool(t))return ZoningTab;
 if(utilityTool(t)||t==PowerPlant||t==WaterTower||t==SewerWorks||t==WasteDepot)return UtilitiesTab;
 if(facilityTool(t)||(t>=Dealer&&t<=Clinic)||t==Hydrant||t==PhoneBooth||t==NewsBox)return ServicesTab;
 if(actorTool(t))return parkedTool(t)||t==TrafficCar||t==PatrolCar?VehiclesTab:PeopleTab;
 if(t==Palm||t==Pine||t==Bush||t==Flower||t==Rock||t==ClearNature||t==Planter)return NatureTab;
 if(t>=SofaSeat&&t<=Bathtub)return InteriorsTab;
 return BuildingsTab;
}
bool riderTool(int type){return type>=Cyclist&&type<=MotorCop;}
bool policeRider(int type){return type==CycleCop||type==MotorCop;}
enum EditMode {EditPaint,EditSelect,EditLine,EditBox,EditPolygon,EditErase,EditCurve,EditRing,EditBlock,EditModes};
constexpr const char* editModes[]={"PAINT","SELECT","LINE","BOX","POLYGON","BULLDOZE","CURVE","RING","BLOCK COPY"};
constexpr int toolTop=69,toolHeight=24;
constexpr int editAdjustDown=-1,editAdjustUp=-2;
constexpr const char* editLayers[]={"GROUND","NATURE","PROPS","SERVICES"};
struct Prop {int type;V p;int owner=0,price=5;};
struct StreetCell {
 int surface=-1,heading=-1,limit=0,control=-1;
 bool noLeft=false,noRight=false,bus=false,stop=false;
};
unordered_map<int,StreetCell> streetCells;
StreetCell streetAt(V p){
 if(p.x<0||p.y<0||p.x>=MX||p.y>=MY)return {};
 auto i=streetCells.find(terrainKey(p));return i==streetCells.end()?StreetCell{}:i->second;
}
bool greenLight(double time,int heading){return (int(time/4)&1)==(heading&1);}
constexpr int inkBrushes[]={-1,WaterPaint,LandPaint,Grass,Sand,DirtPaint,RockPaint,SwampPaint,
 DeepPaint,ShallowPaint,BogPaint,MudPaint,MarshPaint,ForestPaint,ConcretePaint};
static_assert(size(inkBrushes)==size(inkColors));
int terrainInk(int brush){
 if(!terrainOnly)return NaturalInk;
 for(int i=1;i<int(size(inkBrushes));i++)if(inkBrushes[i]==brush)return i;
 return NaturalInk;
}
#include "road_network.hpp"
// Reserved map record outside Tool, so new tools can be appended freely.
constexpr int WorldWipe=1000;
bool wipedList(const vector<Prop> &list){
 for(auto &a:list)if(a.type==WorldWipe)return true;
 return false;
}
bool terrainProp(int type){return type==LandPaint||type==WaterPaint;}
void applyStreet(const Prop &a){
  auto &cell=streetCells[terrainKey(a.p)];
  if(a.type==OneWay)cell.heading=a.owner;
  else if(a.type==SpeedLimit)cell.limit=a.price;
  else if(a.type==NoLeft)cell.noLeft=true;
  else if(a.type==NoRight)cell.noRight=true;
  else if(a.type==BusRoute)cell.bus=true;
  else if(a.type==BusStop)cell.stop=cell.bus=true;
  else if(roadControl(a.type))cell.control=a.type;
  else cell.surface=a.type;
}
void fitMapArea(const vector<Prop> &list){
 mapArea={0,0,MX,MY};
 if(!referenceCanvas())return;
 constexpr double rim=1024;
 V low=imageMapOrigin(),high=low+V{imageMap.width*imageScale,imageMap.height*imageScale};
 auto include=[&](V p){
  low={min(low.x,p.x),min(low.y,p.y)};high={max(high.x,p.x),max(high.y,p.y)};
 };
 for(auto &a:list)if(a.type!=WorldWipe)include(a.p);
 for(auto &road:roadPaths)for(V p:road.nodes)include(p);
 for(int y=0;y<int(terrainImage.rows.size());y++)if(auto &row=terrainImage.rows[y])
  for(int x=0;x<int(row->size());x++)if(landInk((*row)[x]))include({x*32.+16,y*32.+16});
 low={max(0.,floor((low.x-rim)/32)*32),max(0.,floor((low.y-rim)/32)*32)};
 high={min(double(MX),ceil((high.x+rim)/32)*32),min(double(MY),ceil((high.y+rim)/32)*32)};
 mapArea={int(low.x),int(low.y),int(high.x-low.x),int(high.y-low.y)};
}
void applyTerrain(const vector<Prop> &list){
 fitMapArea(list);
 terrainEdits.clear();roadEdits.clear();paintedRoadEdits.clear();roadMarks.clear();clearedNature.clear();buildingEdits.clear();buildingTypes.clear();buildingArt.clear();streetCells.clear();
 unordered_map<int,int> buildingPrices;
 for(auto &a:list)if(terrainProp(a.type))terrainEdits[terrainKey(a.p)]=a.type==LandPaint;
 else if(a.type==RoadPaint){int key=terrainKey(a.p);roadEdits.insert(key);paintedRoadEdits.insert(key);}
 else if(markingTool(a.type))roadMarks[terrainKey(a.p)]=(a.owner<<2)|(a.type==MarkYellow?1:a.type==MarkWhite?2:0);
 else if(a.type==ClearNature)clearedNature.insert(terrainKey(a.p));
 else if(buildingTool(a.type)||facilityTool(a.type)||solidPanel(a.type)){
  buildingEdits.insert(terrainKey(a.p));if(buildingTool(a.type)){
   buildingTypes[terrainKey(a.p)]=a.type;buildingPrices[terrainKey(a.p)]=a.price;
  }
 }
 else if(streetTool(a.type))applyStreet(a);
 unordered_set<int> seen;
 int columns=terrainWidth(),rows=terrainHeight();
 for(auto &[key,type]:buildingTypes){
  if(!seen.insert(key).second)continue;
  vector<int> group{key};
  int minX=key%columns,maxX=minX,minY=key/columns,maxY=minY;
  for(size_t i=0;i<group.size();i++){
   int x=group[i]%columns,y=group[i]/columns;
   minX=min(minX,x);maxX=max(maxX,x);minY=min(minY,y);maxY=max(maxY,y);
   for(auto [dx,dy]:array<pair<int,int>,4>{{{-1,0},{1,0},{0,-1},{0,1}}}){
    int nx=x+dx,ny=y+dy;if(nx<0||nx>=columns||ny<0||ny>=rows)continue;
    int next=ny*columns+nx;auto found=buildingTypes.find(next);
    if(found!=buildingTypes.end()&&found->second==type&&buildingPrices.at(next)==buildingPrices.at(key)&&seen.insert(next).second)group.push_back(next);
   }
  }
  unsigned variety=terrainNoise(minX,minY);
  V center{(minX+maxX+1)*16.,(minY+maxY+1)*16.};
  V map=(center-imageMapOrigin())*(1./imageScale);
  bool city=referenceCanvas()&&map.x>=605&&map.x<788&&map.y<560;
  int sprite=type==TownBuilding?((city&&variety%4!=0)?26+variety%9:variety%26):
   type==Bank||type==WarehouseLot?26+variety%9:
   type==Motel?38+variety%3:
   type==SafeHouse||type==FishHouse?variety%26:35+variety%3;
  BuildingArt art{minX,minY,maxX-minX+1,maxY-minY+1,sprite};
  for(int cell:group)buildingArt[cell]=art;
 }
 rebuildNetworkRoads();
 worldWiped=wipedList(list);
 ++terrainRevision;
}
constexpr const char* operators[]={"COUNTY","GULF STAR","PELICAN","SUN COAST"};
struct Canvas {
 vector<Prop> objects;
 TerrainImage image;
 vector<RoadPath> roads;
 string path;
 bool legacySize=false;
 bool read(string file,bool activate=true){
  path=file;ifstream in(file);
  if(!in)return !std::filesystem::exists(file);
  string signature;int count;
  if(!(in>>signature>>count)||count<0)return false;
  TerrainImage pixels;vector<RoadPath> parsedRoads;
  bool roadFormat=signature=="PEN8";
  bool oldSize=terrainOnly;
  int roadCount=0;
  if(signature=="PEN7"||roadFormat){
   int width,height;
   if(!terrainOnly||!(in>>width>>height)||
      !((width==terrainWidth()&&height==terrainHeight())||
        (width==originalTerrainWidth&&height==originalTerrainHeight)))return false;
   oldSize=width==originalTerrainWidth&&height==originalTerrainHeight;
   if(roadFormat&&(!(in>>roadCount)||roadCount<0))return false;
   int last=0;
   for(;;){
    int key,length,color;
    if(!(in>>key))return false;
    if(key==-1)break;
    if(!(in>>length>>color)||key<last||key>=width*height||length<1||length>width-key%width||color<1||color>=InkCount)return false;
    last=key+length;
    int start=(key/width+(oldSize?int(terrainOffset.y)/TerrainCell:0))*terrainWidth()+
     key%width+(oldSize?int(terrainOffset.x)/TerrainCell:0);
    for(int i=0;i<length;i++)pixels.set(start+i,color);
   }
   for(int i=0;i<roadCount;i++){
    RoadPath path;int count;
    if(!(in>>path.kind>>count)||path.kind<0||path.kind>3||count<2||count>100000)return false;
    for(int n=0;n<count;n++){
     V p;
     if(!(in>>p.x>>p.y)||!isfinite(p.x)||!isfinite(p.y)||p.x<0||p.y<0||p.x>=MX||p.y>=MY)return false;
     if(oldSize){
      if(p.x>=originalTerrainWidth*TerrainCell||p.y>=originalTerrainHeight*TerrainCell)return false;
      p=p+terrainOffset;
     }
     path.nodes.push_back(p);
    }
    parsedRoads.push_back(move(path));
   }
   signature="PEN6";
  }
  if(signature!="PEN1"&&signature!="PEN2"&&signature!="PEN3"&&signature!="PEN4"&&signature!="PEN5"&&signature!="PEN6")return false;
  vector<Prop> list;
  for(int i=0;i<count;i++){
   Prop a{};
   if(!(in>>a.type>>a.p.x>>a.p.y)||a.type<0||(a.type>BeachShade&&!(roadFormat&&(markingTool(a.type)||businessTool(a.type)||parkedTool(a.type)||a.type==RunwayMarking))&&!(a.type==WorldWipe&&signature=="PEN6"))||
   !(a.p.x>=0&&a.p.x<MX&&a.p.y>=0&&a.p.y<MY)||(signature!="PEN1"&&(!(in>>a.owner>>a.price)||a.owner<0||a.owner>3||a.price<1||a.price>(a.type==SpriteCar?118:9)))||
   ((signature=="PEN1"||signature=="PEN2")&&a.type>=LandPaint)||
   ((signature=="PEN1"||signature=="PEN2"||signature=="PEN3")&&a.type>=RoadPaint)||
   (signature!="PEN5"&&signature!="PEN6"&&a.type>=ClearNature)||
   (signature!="PEN6"&&a.type>=TownBuilding)||
   ((a.type==TownBuilding||(a.type>=Sidewalk&&a.type<ToolsCount))&&(fmod(a.p.x,32.)!=16||fmod(a.p.y,32.)!=16)))return false;
   if(oldSize&&a.type!=WorldWipe){
    if(a.p.x>=originalTerrainWidth*TerrainCell||a.p.y>=originalTerrainHeight*TerrainCell)return false;
    a.p=a.p+terrainOffset;
   }
   // Old grass and sand were independent surface objects, even over water.
   if(terrainOnly&&terrainProp(a.type))pixels.set(terrainKey(a.p),terrainInk(a.type));
   else list.push_back(a);
  }
  if(in>>signature||in.bad())return false;
  objects.swap(list);image=move(pixels);roads=move(parsedRoads);legacySize=oldSize;
  if(activate){terrainImage=image;roadPaths=roads;applyTerrain(objects);}
  return true;
 }
 bool write(const vector<Prop> &list,const string &destination="")const{
  string target=destination.empty()?path:destination;
  if(target.empty())return false;
  error_code ec;filesystem::create_directories(filesystem::path(target).parent_path(),ec);
  if(ec)return false;
  ofstream out(target+".tmp");
  bool roadFormat=!roadPaths.empty()||any_of(list.begin(),list.end(),[](const Prop &a){return markingTool(a.type);});
  if(terrainOnly){
   out<<(roadFormat?"PEN8 ":"PEN7 ")<<list.size()<<' '<<terrainWidth()<<' '<<terrainHeight();
   if(roadFormat)out<<' '<<roadPaths.size();
   out<<'\n';
   for(int y=0;y<terrainHeight();y++)if(!terrainImage.rows.empty()&&terrainImage.rows[y]){
    auto &row=*terrainImage.rows[y];
    for(int x=0;x<terrainWidth();){
     int start=x,color=row[x++];
     while(x<terrainWidth()&&row[x]==color)x++;
     if(color)out<<y*terrainWidth()+start<<' '<<x-start<<' '<<color<<'\n';
    }
   }
   out<<"-1\n";
   if(roadFormat)for(auto &path:roadPaths){
    out<<path.kind<<' '<<path.nodes.size();
    for(V p:path.nodes)out<<' '<<p.x<<' '<<p.y;
    out<<'\n';
   }
  }else out<<"PEN6 "<<list.size()<<'\n';
  for(auto &a:list)out<<a.type<<' '<<a.p.x<<' '<<a.p.y<<' '<<a.owner<<' '<<a.price<<'\n';
  out.close();if(!out)return false;
  filesystem::rename(target+".tmp",target,ec);return !ec;
 }
 bool write()const{return write(objects);}
} world;
#include "reference_template.hpp"
struct Flight {int kind=0;double speed=0,angle=0;V origin;};
struct Stop {V p;const char* name;int seconds,pay;};
constexpr Stop routines[2][5]={
 {{{1470,1048},"SELLING CARS",12,25},{{1280,872},"BOWLING AT LAST FRAME",38,0},
  {{1180,1042},"AT BAIT AND ICE",25,0},{{1470,1048},"CHECKING THE LOT",22,20},{{1060,1048},"MEETING AN ESCORT",48,0}},
 {{{6240,1044},"CHECKING FREIGHT",16,22},{{5905,870},"AT THE TOW YARD",34,18},
  {{6400,872},"AT PARADISE INN",39,0},{{6380,1044},"WORKING THE MARINA",24,26},{{6110,1045},"AT THE STRIP CLUB",45,0}}
};
