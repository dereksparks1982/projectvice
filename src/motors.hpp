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
enum Tool {Grass,Sand,Asphalt,Paving,Palm,Bush,Flower,Crate,Bench,Lamp,Dealer,Chop,Helipad,FuelPoint,Clinic,LandPaint,WaterPaint,Pine,Rock,RoadPaint,ClearNature,TownBuilding,ToolsCount};
constexpr const char* brushes[]={"GRASS","SAND","TARMAC","PAVING","PALM","BUSH","FLOWERS","CRATE","BENCH","LAMP","CAR LOT","CHOP SHOP","HELIPAD","FUEL PUMP","FIRST AID","LAND","WATER","PINE","ROCK","ROAD","CLEAR TREES","BUILDING"};
enum EditMode {EditPaint,EditSelect,EditLine,EditBox,EditPolygon,EditModes};
constexpr const char* editModes[]={"PAINT","SELECT","LINE","BOX","POLYGON"};
constexpr const char* editLayers[]={"GROUND","NATURE","PROPS","SERVICES"};
struct Prop {int type;V p;int owner=0,price=5;};
// Reserved map record outside Tool, so new tools can be appended freely.
constexpr int WorldWipe=1000;
bool wipedList(const vector<Prop> &list){
 for(auto &a:list)if(a.type==WorldWipe)return true;
 return false;
}
bool terrainProp(int type){return type==LandPaint||type==WaterPaint;}
void applyTerrain(const vector<Prop> &list){
 terrainEdits.clear();roadEdits.clear();clearedNature.clear();buildingEdits.clear();
 for(auto &a:list)if(terrainProp(a.type))terrainEdits[terrainKey(a.p)]=a.type==LandPaint;
 else if(a.type==RoadPaint)roadEdits.insert(terrainKey(a.p));
 else if(a.type==ClearNature)clearedNature.insert(terrainKey(a.p));
 else if(a.type==TownBuilding)buildingEdits.insert(terrainKey(a.p));
 worldWiped=wipedList(list);
 ++terrainRevision;
}
constexpr const char* operators[]={"COUNTY","GULF STAR","PELICAN","SUN COAST"};
struct Canvas {
 vector<Prop> objects;
 string path;
 bool read(string file){
  path=file;ifstream in(file);
  if(!in)return !std::filesystem::exists(file);
  string signature;int count;
  if(!(in>>signature>>count)||(signature!="PEN1"&&signature!="PEN2"&&signature!="PEN3"&&signature!="PEN4"&&signature!="PEN5"&&signature!="PEN6")||count<0||count>20000)return false;
  vector<Prop> list(count);
  for(auto &a:list)if(!(in>>a.type>>a.p.x>>a.p.y)||a.type<0||(a.type>=ToolsCount&&!(a.type==WorldWipe&&signature=="PEN6"))||
   !(a.p.x>=0&&a.p.x<MX&&a.p.y>=0&&a.p.y<MY)||(signature!="PEN1"&&(!(in>>a.owner>>a.price)||a.owner<0||a.owner>3||a.price<1||a.price>9))||
   ((signature=="PEN1"||signature=="PEN2")&&a.type>=LandPaint)||
   ((signature=="PEN1"||signature=="PEN2"||signature=="PEN3")&&a.type>=RoadPaint)||
   (signature!="PEN5"&&signature!="PEN6"&&a.type>=ClearNature)||
   (signature!="PEN6"&&a.type>=TownBuilding)||
   (a.type==TownBuilding&&(fmod(a.p.x,32.)!=16||fmod(a.p.y,32.)!=16)))return false;
  if(in>>signature)return false;
  objects.swap(list);applyTerrain(objects);return true;
 }
 bool write(const vector<Prop> &list,const string &destination="")const{
  string target=destination.empty()?path:destination;
  if(target.empty())return false;
  error_code ec;filesystem::create_directories(filesystem::path(target).parent_path(),ec);
  if(ec)return false;
  ofstream out(target+".tmp");out<<"PEN6 "<<list.size()<<'\n';
  for(auto &a:list)out<<a.type<<' '<<a.p.x<<' '<<a.p.y<<' '<<a.owner<<' '<<a.price<<'\n';
  out.close();if(!out)return false;
  filesystem::rename(target+".tmp",target,ec);return !ec;
 }
 bool write()const{return write(objects);}
} world;
struct Flight {int kind=0;double speed=0,angle=0;V origin;};
struct Stop {V p;const char* name;int seconds,pay;};
constexpr Stop routines[2][5]={
 {{{1470,1048},"SELLING CARS",12,25},{{1280,872},"BOWLING AT LAST FRAME",38,0},
  {{1180,1042},"AT BAIT AND ICE",25,0},{{1470,1048},"CHECKING THE LOT",22,20},{{1060,1048},"MEETING AN ESCORT",48,0}},
 {{{6240,1044},"CHECKING FREIGHT",16,22},{{5905,870},"AT THE TOW YARD",34,18},
  {{6400,872},"AT PARADISE INN",39,0},{{6380,1044},"WORKING THE MARINA",24,26},{{6110,1045},"AT THE STRIP CLUB",45,0}}
};
