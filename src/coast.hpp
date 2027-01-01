#pragma once
// One grid drives both the street art and the route planner. A causeway
// overlaps land at either end so that wheels can cross a shoreline seam.
struct Zone {Rect r; string name; U turf,roof;};
vector<Zone> zones;
vector<Rect> spans;
vector<array<int,4>> cuts;
constexpr Rect penCity{7280,320,4800,4800};
constexpr Rect ruralTown{2520,4700,3240,3240};
enum StreetKind{Boulevard,Local,Farm};
struct Street{
 int x,y,end;bool vertical;StreetKind kind;
 int radius()const{return kind==Boulevard?84:kind==Local?62:54;}
 Rect strip(int r)const{
  return vertical?Rect{x-r,y-r,2*r,end-y+2*r}:Rect{x-r,y-r,end-x+2*r,2*r};
 }
};
constexpr Street interstateStreets[]={
 {1600,4160,12480,false,Boulevard},
 {11200,1600,16000,true,Boulevard}
};
// The freight road continues to the airfield. Local streets stop at the
// warehouse yards and the park rather than cutting through every block.
constexpr Street cityStreets[]={
 {7360,320,4800,true,Local},{8000,320,3520,true,Local},
 {8640,320,11200,true,Boulevard},{9280,960,2880,true,Local},
 {9920,320,4800,true,Boulevard},{10560,960,3520,true,Local},
 {11200,320,960,true,Local},{11200,2240,4800,true,Local},{11840,2240,4160,true,Local},
 {7360,320,11200,false,Local},{7360,960,11200,false,Boulevard},
 {7360,1600,10800,false,Local},{7360,2240,11840,false,Local},
 {8000,2880,11840,false,Boulevard},{7360,3520,11200,false,Local},
 {7360,4160,12480,false,Boulevard},{7360,4800,11200,false,Local}
};
constexpr Street countryStreets[]={
 {1600,5440,6720,false,Boulevard},{2880,6080,4800,false,Local},
 {2880,6720,4800,false,Farm},{2240,7360,4800,false,Farm},
 {2240,5440,7360,true,Farm},{2880,5440,7360,true,Farm},{3520,4160,7360,true,Local},
 {4160,5440,6720,true,Local},{4800,4160,7360,true,Farm},
 {6720,4800,5440,true,Boulevard},{6720,4800,7360,false,Boulevard}
};
bool plannedArea(V p){
 return penCity.covers(p,1)||ruralTown.covers(p,1)||Rect{5760,5100,1400,700}.covers(p)||
  Rect{8310,5100,660,3880}.covers(p)||Rect{1500,4076,11000,168}.covers(p)||
  Rect{11116,1600,168,14400}.covers(p);
}
template<size_t N> const Street* streetAt(const Street (&streets)[N],V p,int radius){
 const Street *found=nullptr;
 for(auto &s:streets)if(s.strip(min(radius,s.radius())).covers(p)){
  if(!found||s.radius()>found->radius())found=&s;
 }
 return found;
}
const Street* plannedStreet(V p,int radius=100){
 if(auto s=streetAt(interstateStreets,p,radius))return s;
 if(p.x>=7200&&p.y<=11284)if(auto s=streetAt(cityStreets,p,radius))return s;
 if(p.x<7500&&p.y>=4000&&p.y<7500)return streetAt(countryStreets,p,radius);
 return nullptr;
}
bool channelWater(V p);
bool mainlandStreet(V p,int radius){
 if(channelWater(p))return false;
 if(plannedStreet(p,radius))return true;
 for(auto r:spans)if(r.covers(p))return true;
 if(plannedArea(p))return false;
 return abs(fmod(p.x,640)-320)<radius||abs(fmod(p.y,640)-320)<radius;
}
enum MainlandBiome{PineFlatwoods,BlackwaterMarsh,MangroveCoast,KeysScrub,CoastalBeach};
unsigned terrainNoise(int x,int y){
 unsigned n=unsigned(x)*0x9e3779b9u+unsigned(y)*0x85ebca6bu;
 n^=n>>16;n*=0x7feb352du;n^=n>>15;n*=0x846ca68bu;return n^(n>>16);
}
Rect channelAround(Rect r){
 return r.w>=r.h?Rect{r.x,r.y-80,r.w,r.h+160}:
  Rect{r.x-80,r.y,r.w+160,r.h};
}
bool channelWater(V p){
 if(!terrainOnly)for(auto r:spans)if(r.covers(p))return false;
 for(auto r:spans)if(channelAround(r).covers(p))return true;
 for(auto [cx,cy,rx,ry]:array<array<int,4>,2>{{
      {{6200,2150,420,250}},{{4520,2650,230,165}}}}){
  double dx=(p.x-cx)/rx,dy=(p.y-cy)/ry;
  if(dx*dx+dy*dy<1)return true;
 }
 return false;
}
int trimEdge(int id,int row,bool east);
bool mainIslandLand(V p){
 if(zones.empty()||zones.back().name!="PENINSULA ISLAND"||channelWater(p))return false;
 auto r=zones.back().r;if(!r.covers(p))return false;
 int row=clamp(int(p.y)-r.y,0,r.h),id=int(zones.size())-1;
 return p.x>r.x+trimEdge(id,row,false)&&p.x<r.x+r.w-trimEdge(id,row,true);
}
MainlandBiome mainlandBiome(V p){
 if(penCity.covers(p))return PineFlatwoods;
 if(ruralTown.covers(p))return PineFlatwoods;
 unsigned n=terrainNoise(int(p.x)/1050,int(p.y)/1050);
 if(p.y>8200&&p.x<12600)return BlackwaterMarsh;
 if(p.x<2100&&p.y>4700)return MangroveCoast;
 if(p.x>13800)return CoastalBeach;
 if(p.x>10500&&p.y>7000)return KeysScrub;
 if(p.x>8600&&p.y<8500)return PineFlatwoods;
 if((n&7)==0)return BlackwaterMarsh;
 if((n&15)==1)return MangroveCoast;
 return PineFlatwoods;
}
U mainlandGround(V p){
 auto biome=mainlandBiome(p);
 unsigned n=terrainNoise(int(p.x)/160,int(p.y)/160);
 switch(biome){
  case BlackwaterMarsh:{const U c[]={0x607f4d,0x6c8950,0x718750,0x52734c,0x82905b};return c[n%5];}
  case MangroveCoast:{const U c[]={0x547d59,0x5b855b,0x6c8e5d,0x52765a,0x7a9564};return c[n%5];}
  case KeysScrub:{const U c[]={0x8f9b69,0x9ca275,0x7f9062,0xaaa77a,0x849267};return c[n%5];}
  case CoastalBeach:{const U c[]={0xd2bf8e,0xcbb987,0xd9c99a,0xc5b583,0xe0cea0};return c[n%5];}
  default:{const U c[]={0x66845a,0x708b5e,0x58794f,0x799263,0x638153};return c[n%5];}
 }
}
bool readCounty(istream &input){
 string tag;int nz,ns;
 if(!(input>>tag>>nz>>ns)||tag!="COUNTY1"||nz<11||nz>128||ns<10||ns>256)return false;
 vector<Zone> landmass(nz);vector<Rect> bridges(ns);vector<array<int,4>> corners(nz);
 auto rect=[&](Rect &r){
  return (input>>r.x>>r.y>>r.w>>r.h)&&r.x>=0&&r.y>=0&&r.x<MX&&r.y<MY&&
    r.w>0&&r.h>0&&r.w<=MX-r.x&&r.h<=MY-r.y;
 };
 for(int i=0;i<nz;i++){
  auto &z=landmass[i];
  if(!(input>>z.name)||z.name.size()>26||!rect(z.r)||!(input>>z.turf>>z.roof))return false;
  replace(z.name.begin(),z.name.end(),'_',' ');
  for(int &v:corners[i])if(!(input>>v)||v<0||v>min(z.r.w,z.r.h))return false;
 }
 for(auto &r:bridges)if(!rect(r)||(r.w!=132&&r.h!=132))return false;
 if(input>>tag)return false;
 zones.swap(landmass);spans.swap(bridges);cuts.swap(corners);return true;
}
const char* countyBaseName(CountyBase base){
 return base==CountyBase::Reference?"REFERENCE MAP":"CLASSIC COUNTY";
}
filesystem::path countyFile(CountyBase base){
 return filesystem::read_symlink("/proc/self/exe").parent_path()/
  (base==CountyBase::Reference?"county.map":"county-classic.map");
}
bool loadCounty(CountyBase base){
 ifstream in(countyFile(base));
 return readCounty(in);
}
bool loadCounty(){return loadCounty(countyBase);}
constexpr int cols[]={320,960,1600,2240,2880,3520,4160,4800,5440,6080,6720,7360,8000,8640,9280,9920,10560,11200,11840,12480,13120,13760,14400,15040,15680,16320};
constexpr int rows[]={320,960,1600,2240,2880,3520,4160,4800,5440,6080,6720,7360,8000,8640,9280,9920,10560,11200};
// Sloped headlands are cut from the same ground mask used by the map,
// foot collision, roads and boat navigation. Keep old save positions valid.

int trimEdge(int id,int row,bool east){
 int limit=zones[id].r.h;
 int n=max(cuts[id][east]-row,cuts[id][east+2]-(limit-row));
 if(zones[id].name=="PENINSULA ISLAND"){
  double t=clamp(row/double(limit),0.,1.);
  double coast=east?660+920*sin(t*2*PI+1.15)+380*sin(t*5*PI):
   520+780*sin(t*2*PI-.25)+320*sin(t*5*PI+1.4);
  if(countyBase==CountyBase::Reference)
   coast+=east?2600*pow(t,1.65):1050*pow(t,1.55);
  n=max(n,max(150,int(coast)));
 }
 return n<=0?0:n+((row/16+id*7)%5)*3;
}
bool inland(V p,int k=0){
 if(p.x<0||p.y<0||p.x>=MX||p.y>=MY)return false;
 if(k>0)for(V d:{V{double(k),0},V{-double(k),0},V{0,double(k)},V{0,-double(k)}})
  if(terrainOverride(p+d)==0)return false;
 int edited=terrainOverride(p);
 if(edited>=0){
  if(!edited){
   if(k<0)for(V d:{V{double(-k),0},V{double(k),0},V{0,double(-k)},V{0,double(k)}})
    if(inland(p+d))return true;
   return false;
  }
  if(k>0)for(V d:{V{double(k),0},V{-double(k),0},V{0,double(k)},V{0,-double(k)}})
   if(!inland(p+d))return false;
  return true;
 }
 if(channelWater(p))return false;
 for(int i=0;i<int(size(zones));i++){
  auto r=zones[i].r;if(!r.covers(p,-k))continue;
  int row=clamp(int(p.y)-r.y,0,r.h);
  if(p.x>r.x+k+trimEdge(i,row,false)&&p.x<r.x+r.w-k-trimEdge(i,row,true))return true;
 }
 if(p.y>=shoreY)return southern(p,k,false);
 return false;
}
bool districtRoad(V p){
 int count=zones.size()&&zones.back().name=="PENINSULA ISLAND"?int(zones.size())-1:int(zones.size());
 for(int i=0;i<count;i++){
  auto r=zones[i].r;if(!r.covers(p))continue;
  int row=clamp(int(p.y)-r.y,0,r.h);
  if(p.x>r.x+trimEdge(i,row,false)&&p.x<r.x+r.w-trimEdge(i,row,true))return true;
 }
 return false;
}
bool junction(int x,int y){
 V p{double(x),double(y)};
 if(plannedArea(p)&&!plannedStreet(p))return false;
 if(!inland(p)||(!districtRoad(p)&&!mainIslandLand(p)))return false;
 if(y>7000&&x>11000)return false;
 if(y>=3860&&x>=14400)return false;
 return true;
}
struct Station{
 int x,y;const char* name;
 V pump()const{return {x*1.,y+75.};}
 V till()const{return {x*1.,y+111.};}
};
constexpr Station stations[]={
 {1920,960,"GULF STAR"},{4320,960,"PEARL GAS"},{7680,960,"BLUE FIN"},
 {640,2880,"COUNTY OIL"},{1920,4800,"CYPRESS GAS"},{3840,4160,"REFINERY"},
 {6400,2880,"MARLIN"},{9600,1600,"PALM OIL"},{8960,4160,"SUN COAST"},
 {12800,1600,"CORAL GAS"},{13440,4160,"JET STOP"},{7040,6720,"MINNOW"},
 {1920,9920,"SPOONBILL"},{5120,9920,"LUCERO GAS"},{8320,10560,"LAST CHANCE"}
};
constexpr int pumps=size(stations);
struct Harbour{
 int x,y,side;
 V quay()const{return side==2?V{double(x),y-48.}:side==-2?V{double(x),y+48.}:V{x-side*42.,double(y)};}
 V berth()const{return side==2?V{double(x),y+76.}:side==-2?V{double(x),y-76.}:V{x+side*53.,double(y)};}
};
Harbour ports[]={
 {2540,1688,1},{5780,1688,-1},{2540,4888,1},{5100,3608,1},
 {10860,4248,1},{12180,2328,-1},{12180,4888,-1},{8300,6808,1},
 {2540,8088,1},{9580,10008,1},{11540,7448,-1},{14100,9920,-1},{14240,15900,-1},{2000,16900,1},{10370,27050,1},{5300,31040,1}
};
constexpr int docks=size(ports);
constexpr V wrecks[]={{3690,6380},{11100,5930},{13720,9150},{10240,10810},{5240,8050}};
constexpr V signalBox{12160,7640},fort{14400,9890};
void expandCoast(){
 constexpr int shoreSide[]={1,-1,2,-2};
 vector<Harbour> placed;
 for(int i=0;i<12;i++){
  Harbour best=ports[i];int bestDistance=numeric_limits<int>::max();
  for(int side:shoreSide)for(int d=0;d<=18000;d+=16){
   Harbour p=ports[i];p.side=side;
   if(abs(side)==1)p.x+=side*d;
   else p.y+=(side==2?d:-d);
   V b=p.berth();
   bool separated=true;
   for(auto q:placed)if((p.quay()-q.quay()).len()<360){separated=false;break;}
   if(separated&&b.x>45&&b.x<MX-45&&b.y>45&&b.y<MY-45&&!channelWater(b)&&inland(p.quay(),12)&&!inland(b,-32)){
    if(d<bestDistance){best=p;bestDistance=d;}
    break;
   }
  }
  if(bestDistance<numeric_limits<int>::max())ports[i]=best;
  placed.push_back(ports[i]);
 }
 for(int i=12;i<docks;i++){
  auto &p=ports[i];
  if(i==13){p={0,0,1};continue;}
  for(int j=0;j<1800;j++){
   if(inland(p.quay(),12)&&!inland(p.berth(),-32))break;
   p.x+=inland(p.quay(),12)?p.side:-p.side;
  }
 }
 // The Everglades boat ramp is on the north bank of the main cut.
 ports[13]={2260,16748,2};
 const char* signs[][6]={
  {"TRAILERS","DINER","MOTOR COURT","BAIL","PAWN","SCRAP"},
  {"","","","","",""},
  {"CABANA","BUNGALOWS","DANCE HALL","REEF","PELICAN","FILM"},
  {"FREIGHT","CUSTOMS","DIESEL","LOADING","CRANE","PACKING"},
  {"LIDO","PARASOL","PEARL INN","CASINO","SPA","TENNIS"},
  {"GUARD","MESS","BARRACKS","HANGAR","FLIGHT","NAVY"},
  {"CRAB POTS","ICE","BAIT","TACKLE","LOBSTER","PIER"},
  {"CABINS","MUDDY'S","PINES","BEER","GATORS","CAMP"},
  {"CINEMA","CIGARS","RUM BAR","POST","HOTEL","RECORDS"}
 };
 for(int z=0;z<9;z++){
  auto [r,name,turf,roof]=zones[z];
  for(int x=640;x<MX;x+=640)for(int y=640;y<MY;y+=640){
   if(plannedArea({double(x),double(y)}))continue;
   if(!r.covers({x*1.,y*1.},-195)||(y<1920&&(x<2540||(x>5780&&x<8320))))continue;
   if(z==5)continue;
   int n=(x/640*23+y/640*17+z*3)%37;
   if((z==7||(y>=3840&&z==2)||(z==0&&y>=3800))&&n%3)continue;
   if(z==3&&n%2)continue;
   string tag=signs[z][n%6];
   if(x==1280&&y==2560)tag="COUNTY JAIL";
   if(x==7040&&y==9600)tag="CUSTOMS";
   if(x==5760&&y==10240)tag="GAZETTE";
   if(x==8960&&y==10240)tag="CASA LUNA";
   if(x==3840&&y==3840)tag="PORT OFFICE";
   int w=235+n%5*24;
   sites.push_back({{x-w/2,y-181,w,128},mix(roof,cream,n*2),tag,true});
   if(z==8||z==2||z==0){
    if(n%3==0)sites.push_back({{x-160,y+42,320,136},mix(roof,blue,85),signs[z][(n+2)%6],false});
    else for(int k:{-1,1})sites.push_back({{x+k*99-74,y+57,148,113},mix(roof,ice,90+k*50),"",false});
   }
  }
 }
 sites.push_back({{11830,7810,278,121},0x907571,"WPLM RADIO",true});
 sites.push_back({{14240,9980,310,142},0xba9e74,"OLD FORT",true});
}
