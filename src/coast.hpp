#pragma once
// One grid drives both the street art and the route planner. A causeway
// overlaps land at either end so that wheels can cross a shoreline seam.
struct Zone {Rect r; string name; U turf,roof;};
vector<Zone> zones;
vector<Rect> spans;
vector<array<int,4>> cuts;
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
bool loadCounty(){
 ifstream in(filesystem::read_symlink("/proc/self/exe").parent_path()/"county.map");
 return readCounty(in);
}
constexpr int cols[]={320,960,1600,2240,2880,3520,4160,4800,5440,6080,6720,7360,8000,8640,9280,9920,10560,11200,11840,12480,13120,13760,14400,15040,15680,16320};
constexpr int rows[]={320,960,1600,2240,2880,3520,4160,4800,5440,6080,6720,7360,8000,8640,9280,9920,10560,11200};
// Sloped headlands are cut from the same ground mask used by the map,
// foot collision, roads and boat navigation. Keep old save positions valid.

int trimEdge(int id,int row,bool east){
 int limit=zones[id].r.h;
 int n=max(cuts[id][east]-row,cuts[id][east+2]-(limit-row));
 return n<=0?0:n+((row/16+id*7)%5)*3;
}
bool inland(V p,int k=0){
 if(p.y>=11500)return southern(p,k,false);
 for(int i=0;i<int(size(zones));i++){
  auto r=zones[i].r;if(!r.covers(p,-k))continue;
  int row=clamp(int(p.y)-r.y,0,r.h);
  if(p.x>r.x+k+trimEdge(i,row,false)&&p.x<r.x+r.w-k-trimEdge(i,row,true))return true;
 }
 return false;
}
bool junction(int x,int y){
 if(!inland({double(x),double(y)}))return false;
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
 V quay()const{return side==2?V{double(x),y-48.}:V{x-side*42.,double(y)};}
 V berth()const{return side==2?V{double(x),y+76.}:V{x+side*53.,double(y)};}
};
Harbour ports[]={
 {2540,1688,1},{5780,1688,-1},{2540,4888,1},{5100,3608,1},
 {10860,4248,1},{12180,2328,-1},{12180,4888,-1},{8300,6808,1},
 {2540,8088,1},{9580,10008,1},{11540,7448,-1},{14100,9920,-1},{14240,15900,-1},{2000,16900,1},{10370,27050,1},{830,29200,-1}
};
constexpr int docks=size(ports);
constexpr V wrecks[]={{3690,6380},{11100,5930},{13720,9150},{10240,10810},{5240,8050}};
constexpr V signalBox{12160,7640},fort{14400,9890};
void expandCoast(){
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
   if(!r.covers({x*1.,y*1.},-195)||(y<1920&&(x<2540||(x>5780&&x<8320))))continue;
   if(z==5&&x>=14000)continue;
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
