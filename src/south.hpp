#pragma once
// The southern district uses an 8-unit terrain mask. A road above open
// water is a bridge, so a skiff and a driver can use the same crossing.
constexpr int shoreY=11456,cell=8,sw=MX/cell,sh=(MY-shoreY)/cell;
enum Ground:unsigned char{Sea,Wetland,Coastal,Key,Reed};
struct Tile {unsigned char soil=Sea,street=0;};
vector<Tile> south;
struct Link {V a,b;};
vector<Link> highway;
constexpr Rect keyWest{1500,29800,4700,2500};
constexpr V keyWestCenter{3520,31040};
// Stylised west-to-east island outline, not a surveyed geographic boundary.
constexpr V keyWestOutline[]={{1680,30480},{2050,30000},{2700,29880},{3330,30040},
 {3780,29880},{4220,29960},{4650,30180},{5440,30200},{5990,30620},{6130,31180},
 {5710,31600},{4930,31740},{4390,32120},{3740,32200},{3190,31980},{2670,31880},
 {2210,31600},{1940,31180}};
bool inKeyWest(V p){
 bool inside=false;
 for(unsigned i=0,j=size(keyWestOutline)-1;i<size(keyWestOutline);j=i++){
  V a=keyWestOutline[i],z=keyWestOutline[j];
  if((a.y>p.y)!=(z.y>p.y)&&p.x<(z.x-a.x)*(p.y-a.y)/(z.y-a.y)+a.x)inside=!inside;
 }
 return inside;
}
constexpr V mile[]={{8640,11170},{8640,13500},{11800,13500},{12480,14500},
 {12480,17700},{13000,19200},{14100,20700},{14200,22600},{13100,24400},
 {11600,25800},{9770,27050},{8260,27600},{6620,28140},{4730,28600},
 {3110,29100},{1520,29200},{3520,31040}};
constexpr V trail[]={{11520,15500},{8550,15500},{6880,14600},{4710,15200},{2640,15140},{2030,16800}};
constexpr V creek[]={{200,16900},{2260,16900},{3680,16240},{5200,15400},{5870,13720},{7740,13200}};
constexpr V fuelStops[]={{12395,14200},{4820,15163},{14170,21550},{9770,27142},{1600,29290},{3520,31180}};
constexpr const char* keyNames[]={"GATEWAY","SAWGRASS","TARPON","MARATHON","KEY WEST"};
Tile terrain(V p){
 if(p.y<shoreY||p.x<0||p.x>=MX||p.y>=MY)return {};
 Tile t=south[(int(p.y)-shoreY)/cell*sw+int(p.x)/cell];
 int edited=terrainOverride(p);
 if(edited>=0){t.soil=edited?Key:Sea;if(!edited)t.street=0;}
 if(editedRoad(p))t.street=100;
 return t;
}
bool southern(V p,int inset,bool includeRoad){
 auto solid=[&](V a){auto t=terrain(a);return t.soil||(includeRoad&&t.street);};
 if(!inset)return solid(p);
 int n=abs(inset);bool inside=inset>0;
 if(solid(p)!=inside)return !inside;
 for(int d:{-1,1})if(solid(p+V{double(d*n),0})!=inside||solid(p+V{0,double(d*n)})!=inside)return !inside;
 return inside;
}
void stretch(V a,V b,double ra,double rb,int type){
 V d=b-a;double m=max(1.,d.dot(d)),r=max(ra,rb)+32;
 for(int y=max(shoreY,int((min(a.y,b.y)-r)/cell)*cell);y<min(double(MY),max(a.y,b.y)+r);y+=cell)
 for(int x=max(0,int((min(a.x,b.x)-r)/cell)*cell);x<min(double(MX),max(a.x,b.x)+r);x+=cell){
  V v{x+4.-a.x,y+4.-a.y};double f=clamp(v.dot(d)/m,0.,1.);
  double dist=(v-d*f).len(),width=ra+f*(rb-ra);
  auto &t=south[(y-shoreY)/cell*sw+x/cell];
  if(type<0){if(dist<width)t.street=max<int>(t.street,1+int(width-dist));}
  else if(dist<width+min(44.,width*.09)*(sin(x*.013+y*.019)+sin(y*.008-x*.011)*.63))t.soil=type;
 }
}
void southernCounty(){
 south.assign(sw*sh,{});highway.clear();
 stretch({3450,14300},{11400,14300},2740,2770,Wetland);
 stretch({6900,14700},{8930,17100},2550,1790,Wetland);
 stretch({11900,13600},{11800,18300},2110,1130,Coastal);
 stretch({14810,12400},{14210,16780},323,242,Key);
 stretch({11200,12410},{11200,17200},880,1040,Coastal);
 for(int y=29800;y<32300;y+=cell)for(int x=1600;x<6200;x+=cell)
  if(inKeyWest({x+4.,y+4.}))south[(y-shoreY)/cell*sw+x/cell].soil=Key;
 // Sawgrass ponds and hardwood hammocks.
 for(int i=0;i<92;i++){
  V p{double(1270+i*853%8830),double(12250+i*367%5060)};
  if(terrain(p).soil==Wetland)stretch(p,p+V{-95,214},50+i%120,42,i%3?Reed:Sea);
 }
 for(unsigned i=1;i<size(creek);i++)stretch(creek[i-1],creek[i],155,155,Sea);
 stretch({5750,14100},{8250,17200},114,153,Sea);
 stretch({8100,17000},{7840,20100},189,209,Sea);
 // Long narrow keys taper away from the highway. Vary reef size and leave water gaps.
 for(unsigned i=6;i+1<size(mile);i++){
  V p=mile[i],back=(mile[i-1]-p).unit(),ahead=i+1<size(mile)?(mile[i+1]-p).unit():back*(-1);
  double radius=i==10?620:i==15?695:i==6?443:295;
  stretch(p+back*415,p,156,radius,Key);
  stretch(p,p+ahead*(i==10?720:573),radius,169,Key);
  for(int j=0;j<5;j++){
   V a=p+ahead*(j*251-430)+ahead.left()*(840+153*(j%3)+i%3*208);
   stretch(a,a+ahead*(90+21*j),45+(j*41+i*67)%119,68,Reed);
  }
 }
 auto roadLink=[](V a,V b){stretch(a,b,94,94,-1);highway.push_back({a,b});};
 for(unsigned i=1;i<size(mile);i++)roadLink(mile[i-1],mile[i]);
 for(unsigned i=1;i<size(trail);i++)roadLink(trail[i-1],trail[i]);
 for(int x:{10560,11520,12480,13440})roadLink({double(x),12220},{double(x),16640});
 for(int y:{12540,13500,14500,15500,16460})roadLink({10560.,double(y)},{y==14500?14520.:13440.,double(y)});
 roadLink({14520,14500},{14520,15900});
 for(int i:{10,15}){
  V p=mile[i];roadLink(p-V{440,0},p+V{440,0});roadLink(p-V{0,450},p+V{0,450});
  roadLink(p+V{-375,320},p+V{375,320});
  roadLink(p+V{-375,-320},p+V{375,-320});
 }
 auto cityRoad=[&](V a,V b){
  V d=b-a;double length=d.len();V start{};bool active=false;
  for(double t=0;t<=length;t+=32){
   V p=a+d*(t/max(1.,length));bool onLand=southern(p,110,false);
   if(onLand&&!active){start=p;active=true;}
   if(active&&(!onLand||t+32>length)){
    V end=onLand?p:p-d.unit()*32;
    if((end-start).len()>64)roadLink(start,end);
    active=false;
   }
  }
 };
 for(int x:{2240,2880,3520,4160,4800})cityRoad({double(x),29440},{double(x),32640});
 for(int y:{29440,30080,30720,31360,32000,32640})cityRoad({1920.,double(y)},{5120.,double(y)});
}
string southernName(V p){
 if(keyWest.covers(p))return "KEY WEST";
 if(p.y<19750)return p.x<10100?"EVERGLADES":p.x>13700?"ATLANTIC BEACH":"SOUTH BAY";
 if(p.y<25200)return "UPPER KEYS";
 if(p.x>7670)return "MARATHON SOUND";
 return p.x>2950?"LOWER KEYS":"LANDS END";
}
void southSites(){
 const char* towers[]={"ORCHID","BANK","MARITIME","BISCAYNE","LINCOLN","SURF FM","CRYSTAL","EL MAR"};
 for(int i=0;i<3;i++)for(int j=0;j<4;j++)for(int a:{0,1})for(int b:{0,1}){
  int x=10710+960*i+354*a,y=12695+990*j+337*b;
  if(x+305>=11700&&x<12480&&y<14500)continue;
  sites.push_back({{x,y,305,252},U(a==b?0xde9c72:0x7896be),towers[(i*3+j+a+2*b)%8],bool(b)});
 }
 for(int i:{10,15})for(int dx:{-350,142})for(int dy:{-239,128}){
  V p=mile[i]+V{double(dx),double(dy)};
  bool off=true;
  for(int x=0;x<=210;x+=15)for(int y=0;y<=104;y+=13)if(terrain(p+V{double(x),double(y)}).street)off=false;
  if(off)sites.push_back({{int(p.x),int(p.y),210,104},0xd18f76,dx>0?"BAIT":"MOTEL",true});
 }
 const char* names[]={"DUVAL STREET","SOUTHERNMOST POINT","CONCH HOUSE","KEY WEST UNION",
  "MALLORY PIER","OLD CUSTOMS","CIGAR FACTORY","BIGHT MARINA","THE DAILY GULL","SUNSET BAR",
  "FERRY TERMINAL","SEAFOOD MARKET"};
 int n=0;
 for(int y=29760;y<=32320;y+=640)for(int x=2560;x<=5120;x+=640){
  V p{x*1.,y*1.};if(!southern(p,160,false)||(p-keyWestCenter).len()<1)continue;
  int w=190+(n%3)*25,h=116+(n%4)*17;
  sites.push_back({{x-w/2,y-h/2, w,h},U(n%2?0x9f7457:0x826d5a),n%3==0?names[n%size(names)]:"",n%2==0});
  n++;
 }
 sites.push_back({{3700,30780,236,146},0x92795e,"KEY WEST UNION HALL",true});
}
