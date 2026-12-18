#pragma once
// One grid drives both the street art and the route planner. A causeway
// overlaps land at either end so that wheels can cross a shoreline seam.
struct Zone {Rect r; const char* name; U turf,roof;};
constexpr Zone zones[]={
 {{20,20,2520,5720},"CYPRESS COUNTY",0x79af78,0xb2755e},
 {{3830,570,660,780},"PEARL KEY",0x85b479,0xda815e},
 {{5780,20,5080,5080},"GRAND PALM",0x80ba77,0xe58b79},
 {{3220,3220,1880,1880},"TANK FARM",0x9d9e80,0x8496a5},
 {{12180,660,1880,1880},"CORAL KEY",0xd7bd83,0xf38593},
 {{12180,3860,4440,1240},"KESTREL NAS",0x86976f,0x707f85},
 {{6420,6420,1880,1240},"NETTLE KEY",0x82af87,0x4f9da6},
 {{660,7700,1880,3160},"SPOONBILL KEY",0x639774,0x9e715f},
 {{4500,8980,5080,2520},"PORT LUCERO",0x97bb77,0xcd6d63},
 {{11540,7060,1240,1240},"RADIO CAY",0x92b573,0x8f8278},
 {{14100,9620,600,600},"SHELL BANK",0xe4cc96,0xc99565}
};
constexpr Rect spans[]={
 {2480,894,1420,132},{4420,894,1420,132},
 {2480,4094,800,132},{5040,4094,800,132},
 {10800,1534,1440,132},{13054,2480,132,1440},
 {7294,5040,132,1440},{7294,7600,132,1440},
 {1534,5680,132,2080},{2480,9854,2080,132}
};
constexpr int cols[]={320,960,1600,2240,2880,3520,4160,4800,5440,6080,6720,7360,8000,8640,9280,9920,10560,11200,11840,12480,13120,13760,14400,15040,15680,16320};
constexpr int rows[]={320,960,1600,2240,2880,3520,4160,4800,5440,6080,6720,7360,8000,8640,9280,9920,10560,11200};
// Sloped headlands are cut from the same ground mask used by the map,
// foot collision, roads and boat navigation. Keep old save positions valid.
constexpr int cuts[][4]={
 {0,0,208,400},{0,0,0,0},{0,370,380,455},{280,144,390,170},
 {340,268,137,410},{245,180,162,390},{383,233,190,361},{448,185,289,411},
 {228,382,408,287},{304,432,234,388},{220,260,200,255}
};
int trimEdge(int id,int row,bool east){
 int limit=zones[id].r.h;
 int n=max(cuts[id][east]-row,cuts[id][east+2]-(limit-row));
 return n<=0?0:n+((row/16+id*7)%5)*3;
}
bool inland(V p,int k=0){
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
 V quay()const{return {x-side*42.,double(y)};}
 V berth()const{return {x+side*53.,double(y)};}
};
constexpr Harbour ports[]={
 {2540,1688,1},{5780,1688,-1},{2540,4888,1},{5100,3608,1},
 {10860,4248,1},{12180,2328,-1},{12180,4888,-1},{8300,6808,1},
 {2540,8088,1},{9580,10008,1},{11540,7448,-1},{14100,9920,-1}
};
constexpr int docks=size(ports);
constexpr V wrecks[]={{3690,6380},{11100,5930},{13720,9150},{10240,10810},{5240,8050}};
constexpr V signalBox{12160,7640},fort{14400,9890};
void expandCoast(){
 // Keep all the original shop fronts and kerbs intact.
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
