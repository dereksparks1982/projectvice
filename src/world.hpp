#pragma once
#include "reference.hpp"
constexpr int sourceWidth=16640,sourceHeight=36864;
constexpr double terrainScale=7.125;
constexpr int originalTerrainWidth=int(sourceWidth*terrainScale)/32;
constexpr int originalTerrainHeight=int(sourceHeight*terrainScale)/32;
constexpr V terrainOffset{double((originalTerrainWidth/2)*32),double((originalTerrainHeight/2)*32)};
V terrainSource(V p){return (p-terrainOffset)*(1./terrainScale);}
V terrainWorld(V p){return p*terrainScale+terrainOffset;}
int MX=sourceWidth,MY=sourceHeight;
struct Rect {
 int x,y,w,h;
 bool covers(V p,int k=0)const{return p.x>x-k&&p.x<x+w+k&&p.y>y-k&&p.y<y+h+k;}
};
enum Architecture{Shop,Tower,Cottage,Barn,Warehouse};
struct Building{Rect r;U roof;string name;bool top;Architecture style=Shop;};
vector<Building> sites;
#include <unordered_map>
#include <unordered_set>
constexpr int TerrainCell=32;
// Saved maps store these numbers, so only append.
enum TerrainInk:unsigned char {NaturalInk,WaterInk,LandInk,GrassInk,SandInk,DirtInk,RockInk,SwampInk,
 DeepInk,ShallowInk,BogInk,MudInk,MarshInk,ForestInk,ConcreteInk,InkCount};
constexpr U inkColors[]={0,0x158aa6,0xc0b47c,0x619e6b,0xffdf97,0x985635,0x858592,0x717a32,
 0x0a4a6e,0x45c1b0,0x3d5a50,0x66452f,0x4f8a62,0x2c6136,0xb9b7b0};
bool waterInk(int c){return c==WaterInk||(c>=DeepInk&&c<=BogInk);}
bool landInk(int c){return c&&!waterInk(c);}
int terrainWidth(){return MX/TerrainCell;}
int terrainHeight(){return MY/TerrainCell;}
// One byte per painted pixel. Undo shares untouched rows with the current image.
struct TerrainImage {
 using Row=vector<unsigned char>;
 vector<shared_ptr<Row>> rows;
 vector<shared_ptr<Row>> overviewRows;
 int overviewStep=0;
 int painted=0;
 int get(int key)const{
  if(key<0||rows.empty())return NaturalInk;
  int y=key/terrainWidth();
  return y<int(rows.size())&&rows[y]?int((*rows[y])[key%terrainWidth()]):int(NaturalInk);
 }
 void set(int key,int color){
  if(get(key)==color)return;
  if(rows.empty())rows.resize(terrainHeight());
  auto &row=rows[key/terrainWidth()];
  if(!row)row=make_shared<Row>(terrainWidth());
  else if(!row.unique())row=make_shared<Row>(*row);
  auto &pixel=(*row)[key%terrainWidth()];
  painted+=(color!=NaturalInk)-(pixel!=NaturalInk);pixel=color;
  if(overviewStep)overviewRows[key/terrainWidth()/overviewStep].reset();
 }
 // When a pixel spans several cells, keep thin island outlines visible over water.
 const Row& overviewRow(int y,int step){
  if(step!=overviewStep){
   overviewStep=step;overviewRows.assign((terrainHeight()+step-1)/step,nullptr);
  }
  auto &cached=overviewRows[y];
  if(!cached){
   cached=make_shared<Row>((terrainWidth()+step-1)/step);
   for(int j=y*step;j<min((y+1)*step,terrainHeight());j++)if(rows[j]){
    const auto &row=*rows[j];
    for(int x=0;x<terrainWidth();x+=step){
     auto &pixel=(*cached)[x/step];
     if(landInk(pixel))continue;
     for(int i=x;i<min(x+step,terrainWidth());i++)if(row[i]){
      pixel=row[i];if(landInk(pixel))break;
     }
    }
   }
  }
  return *cached;
 }
} terrainImage;
unordered_map<int,bool> terrainEdits;
unordered_set<int> roadEdits;
unordered_set<int> paintedRoadEdits;
unordered_set<int> clearedNature;
unordered_set<int> buildingEdits;
bool drawingPlacedNature=false;
unsigned terrainRevision=0;
// The terrain workspace has no campaign. WorldWipe additionally removes land.
bool terrainOnly=false;
bool worldWiped=false;
bool builderWorld(){return terrainOnly||worldWiped;}
enum class CountyBase{Reference,Classic};
CountyBase countyBase=CountyBase::Reference;
ReferenceImage imageMap;
ReferenceImage imageGround;
vector<unsigned char> referenceWater;
// World units covered by one pixel of the reference layout.
constexpr double imageScale=192;
constexpr double phoneSpacing=3000;
V imageMapOrigin(){
 return {MX*.5-imageMap.width*imageScale*.5,MY*.5-imageMap.height*imageScale*.5};
}
bool imageMapPixel(V p,U &color){
 V q=(p-imageMapOrigin())*(1./imageScale);
 if(q.x<0||q.y<0||q.x>=imageMap.width||q.y>=imageMap.height)return false;
 color=imageMap.pixels[size_t(int(q.y))*imageMap.width+int(q.x)];
 return true;
}
bool imageGroundPixel(V p,U &color){
 V q=(p-imageMapOrigin())*(1./imageScale);
 if(q.x<0||q.y<0||q.x>=imageMap.width||q.y>=imageMap.height)return false;
 const auto &pixels=imageGround.pixels.empty()?imageMap.pixels:imageGround.pixels;
 color=pixels[size_t(int(q.y))*imageMap.width+int(q.x)];
 return true;
}
// The usable part of the canvas. Saved coordinates stay put; the empty ocean
// beyond the drawn map is simply not part of it.
Rect mapArea{0,0,sourceWidth,sourceHeight};
bool referenceCanvas(){return terrainOnly&&countyBase==CountyBase::Reference&&!imageMap.pixels.empty();}
bool inMap(V p){return p.x>=mapArea.x&&p.y>=mapArea.y&&p.x<mapArea.x+mapArea.w&&p.y<mapArea.y+mapArea.h;}
V clampToMap(V p){
 return {clamp(p.x,double(mapArea.x),double(mapArea.x+mapArea.w)),clamp(p.y,double(mapArea.y),double(mapArea.y+mapArea.h))};
}
U oceanColor(){
 const auto &pixels=imageGround.pixels.empty()?imageMap.pixels:imageGround.pixels;
 return referenceCanvas()&&!worldWiped&&!pixels.empty()?pixels[0]:0x158aa6;
}
U referenceRoofColor(int value){
 constexpr U colors[]={0x696b65,0x787970,0x86867a,0x949488,0xa2a194,
                       0xb0afa1,0xbfbeb0,0xcdcdbf,0xdfdfd2};
 return colors[clamp(value,1,9)-1];
}
bool referenceLand(V p){
 V q=(p-imageMapOrigin())*(1./imageScale);
 if(q.x<0||q.y<0||q.x>=imageMap.width||q.y>=imageMap.height)return false;
 return !referenceWater[size_t(int(q.y))*imageMap.width+int(q.x)];
}
bool storySwamp(V p){
 if(!referenceCanvas()||worldWiped)return false;
 V q=(p-imageMapOrigin())*(1./imageScale);
 return hypot(q.x-470.,(q.y-214.)*1.4)<15;
}
int terrainKey(V p){return int(p.y)/TerrainCell*(MX/TerrainCell)+int(p.x)/TerrainCell;}
int terrainOverride(V p){
 if(p.x<0||p.y<0||p.x>=MX||p.y>=MY)return -1;
 if(terrainOnly){
  int color=terrainImage.get(terrainKey(p));
  if(color)return !waterInk(color);
 }
 auto i=terrainEdits.find(terrainKey(p));
 return i==terrainEdits.end()?-1:int(i->second);
}
bool editedRoad(V p){
 return p.x>=0&&p.y>=0&&p.x<MX&&p.y<MY&&roadEdits.count(terrainKey(p));
}
bool natureCleared(V p){
 return !drawingPlacedNature&&p.x>=0&&p.y>=0&&p.x<MX&&p.y<MY&&
  (clearedNature.count(terrainKey(p))||terrainOverride(p)==0);
}
bool editedBuilding(V p,int margin=0){
 int x0=max(0,int(floor((p.x-margin)/TerrainCell))),x1=min(MX/TerrainCell-1,int(floor((p.x+margin)/TerrainCell)));
 int y0=max(0,int(floor((p.y-margin)/TerrainCell))),y1=min(MY/TerrainCell-1,int(floor((p.y+margin)/TerrainCell)));
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++)
  if(buildingEdits.count(y*(MX/TerrainCell)+x)&&p.x>x*TerrainCell-margin&&p.x<(x+1)*TerrainCell+margin&&
     p.y>y*TerrainCell-margin&&p.y<(y+1)*TerrainCell+margin)return true;
 return false;
}
#include "south.hpp"
#include "coast.hpp"
#include "gold.hpp"
V lanes{1280,872}, dock{6400,1045};
bool ruralTownAt(V p){return ruralTown.covers(p);}
bool penCityAt(V p){return penCity.covers(p);}
constexpr V ruralCars[]={{2760,5410},{4820,6050},{3210,6690},{4520,7330}};
void setup(){
 MX=terrainOnly?int(sourceWidth*terrainScale)*2:sourceWidth;
 MY=terrainOnly?int(sourceHeight*terrainScale)*2:sourceHeight;
 mapArea={0,0,MX,MY};
 sites.clear();southernCounty();
 if(terrainOnly)return;
 southSites();
 const U roofs[]={0xe08273,0x74aead,0xbf7183,0xcb985b,0xe8b878,0x7894aa};
 string signs[]={"VISTA","PALMS","SURF","POLAR","TIKI","DISCO","RADIO","BANK","AUTO","CAPRI","HOTEL","VINYL","SUNSET","BAIT","POOL","TACOS"};
 for(int i:{0,1,2,3,9,10,11,12})for(int j=0;j<4;j++){
  int x=i*640,y=j*640;
  int a=x+(i==0||i==9?60:-180), e=x+(i==3||i==12?-28:180);
  int c=y+(j==0?52:-184), d=y+(j==3?-44:184);
  if(i==1&&j==1)continue;
  if(i==2&&j==1){sites.push_back({{1106,493,330,143},0x74adac,"GULF FM",true});
    sites.push_back({{1116,672,328,158},0xd8716c,"LAST FRAME",false});continue;}
  if(i==10&&j==2){sites.push_back({{6210,1090,294,138},0x5aa5ac,"MARINA",true});continue;}
  if(i==1&&j==2){sites.push_back({{478,1088,258,140},0xdaa763,"PAYDAY",true});continue;}
  if(i==2&&j==2){sites.push_back({{1100,1090,200,150},0x66b5b4,"BAIT & ICE",true});continue;}
  if(i==9&&j==1){sites.push_back({{5824,672,148,148},0xb6866d,"TOW",false});continue;}
  if(i==10&&j==1){sites.push_back({{6220,630,308,193},0xab7891,"PARADISE INN",false});continue;}
  if(i==11&&j==0){sites.push_back({{6860,48,384,136},0x739e91,"PORT AUTHORITY",false});continue;}
  int n=i*13+j*5;
  int w=e-a>300?260:e-a,h=d-c>300?142:d-c;
  sites.push_back({{a,c,w,h},roofs[n%6],signs[n%16],true});
  if(d-c>300)sites.push_back({{e-w,d-h,w,h},roofs[(n+3)%6],signs[(n+9)%16],false});
 }
 sites.push_back({{3890,681,150,142},0xd9837d,"PEARL",false});
 sites.push_back({{5590,9640,340,130},0xd8cbb0,"MASON'S",false});
 sites.push_back({{4270,1090,158,160},0xc1986d,"ICE",true});
 // Cypress Creek grew around the county road, feed store and boat ramp.
 sites.push_back({{3000,5140,270,155},0xa95646,"CYPRESS FEED",false,Barn});
 sites.push_back({{3640,5190,200,130},0xb96c49,"TIN ROOF DINER",false});
 sites.push_back({{3850,5200,155,120},0x8f7658,"POST",false});
 sites.push_back({{4330,5050,168,208},0xe2d4b5,"CHAPEL",false,Barn});
 sites.push_back({{3190,5570,196,128},0x7f8066,"SHERIFF",true});
 sites.push_back({{3640,5570,192,138},0xb98a56,"CO-OP",true});
 sites.push_back({{3840,5570,190,116},0x8b6848,"MUDDY'S BAR",true});
 sites.push_back({{4370,5660,210,122},0x9b745d,"TIRE & TOW",true,Warehouse});
 sites.push_back({{3010,6890,225,144},0x967957,"STOCK YARD",false,Barn});
 sites.push_back({{4370,6900,280,170},0xa95849,"WRECKERS",true,Warehouse});
 for(int x:{3010,3250,3670,3890})sites.push_back({{x,6220+x%67,136,94},roofs[x%6],"",true,Cottage});
 for(int y:{5640,5790,5940})sites.push_back({{4940,y,195,74},0xb4a389,"",true,Cottage});
 expandCoast();
 // Old quay, hotel row and the financial core flank the north boulevard.
 const char* hotels[]={"SEA GLASS","GRAND HOTEL","PELICAN CLUB","SURF INN","BLUE PALMS"};
 for(int i=0;i<5;i++)sites.push_back({{8140+640*i,460,310,220},roofs[i],hotels[i],false});
 const char* offices[]={"CITY HALL","PEN DAILY","ROYAL BANK","CENTRAL POLICE",
  "EXCHANGE","SUN TOWER","COUNTY COURT","CROWN LIFE","LYRIC"};
 for(int j=0;j<3;j++)for(int i=0;i<3;i++){
  int x=8960+i*640,y=1280+j*640;
  sites.push_back({{x-175,y-162,254+i*24,290},U(0x7098a8+j*0x080608),offices[j*3+i],false,Tower});
 }
 for(int x:{7680,8320}){
  for(int k:{-1,1})sites.push_back({{x+k*98-85,1970,170,148},roofs[(x/640+k)%6],k<0?"VINYL":"BILLIARDS",false});
  sites.push_back({{x-190,2380,380,154},0xba7956,x==7680?"PUBLIC MARKET":"PALM CASINO",true});
 }
 sites.push_back({{8130,1100,334,235},0x907592,"ORPHEUM",true});
 sites.push_back({{8150,1740,275,150},0xbe6169,"STARLIGHT",true});
 // Detached houses, apartment courts and larger freight lots.
 for(int x:{10880,11520})for(int y:{1920,2560,3200})for(int k:{-1,1}){
  int n=x/640+y/640+k;
  sites.push_back({{x+k*102-73,y-100+n%4*30,146,108},roofs[n%6],"",true,Cottage});
 }
 for(int x:{8320,8960,9600}){
  sites.push_back({{x-182,3020,164,342},0xaca084,"",true});
  sites.push_back({{x+64,3030,124,335},0xb77b61,"",false});
 }
 const char* freight[]={"COLD STORAGE","FREIGHT","PORT EXCHANGE","MACHINE WORKS","AIR CARGO","DEPOT"};
 for(int i=0;i<6;i++){
  int x=8320+640*i;
  sites.push_back({{x-185,3660,370,215},0x78888c,freight[i],true,Warehouse});
  if(i<5)sites.push_back({{x-180,4320,360,228},0x937966,"",true,Warehouse});
 }
 sites.push_back({{12600,4350,395,224},0x74909d,"PEN AIR TERMINAL",true});
 // The petrol sign replaces the old advertising on the shop behind it.
 for(auto &s:sites)for(auto a:stations){
  auto [x,y,w,h]=s.r;
  if(abs(x+w/2-a.x)<220&&abs(y+(s.top?16:h-16)-a.y-153)<48)s.name.clear();
 }
}
bool bridge(double x){return (x>=2540&&x<=3830)||(x>=4490&&x<=5780);}
// Sample the original coast without scaling the player, brush or custom edits.
bool naturalLand(V p){
 if(terrainOnly&&countyBase==CountyBase::Reference&&!referenceWater.empty())return referenceLand(p);
 V q=terrainSource(p);
 if(q.x<0||q.y<0||q.x>=sourceWidth||q.y>=sourceHeight)return false;
 if(channelWater(q))return false;
 for(int i=0;i<int(zones.size());i++){
  auto r=zones[i].r;if(!r.covers(q))continue;
  int row=int(q.y)-r.y;
  if(q.x>r.x+trimEdge(i,row,false)&&q.x<r.x+r.w-trimEdge(i,row,true))return true;
 }
 return sourceTile(q).soil!=Sea;
}
bool land(V p,int k=0){
 if(p.x<0||p.y<0||p.x>=MX||p.y>=MY)return false;
 if(k>0)for(V d:{V{double(k),0},V{-double(k),0},V{0,double(k)},V{0,-double(k)}})
  if(terrainOverride(p+d)==0&&!editedRoad(p+d))return false;
 if(editedRoad(p)){
  if(k>0)for(V d:{V{double(k),0},V{-double(k),0},V{0,double(k)},V{0,-double(k)}})
   if(!land(p+d))return false;
  return true;
 }
 int edited=terrainOverride(p);
 if(edited>=0){
  if(!edited)return false;
  if(k>0)for(V d:{V{double(k),0},V{-double(k),0},V{0,double(k)},V{0,-double(k)}})
   if(!land(p+d))return false;
  return true;
 }
 if(worldWiped)return false;
 if(terrainOnly){
  if(!naturalLand(p))return false;
  if(k>0)for(V d:{V{double(k),0},V{-double(k),0},V{0,double(k)},V{0,-double(k)}})
   if(!land(p+d))return false;
  return true;
 }
 if(p.y>=shoreY&&southern(p,k,true))return true;
 if(inland(p,k))return true;
 for(auto r:spans)if(r.covers(p,-k))return true;
 return false;
}
bool openAt(V p,int k=8){
 if(!land(p,k))return false;
 if(editedBuilding(p,k))return false;
 if(builderWorld())return true;
 if(goldsmith.covers(p,k+1))for(auto wall:shopWalls)if(wall.covers(p,k))return false;
 for(auto &s:sites)if(s.r.covers(p,k))return false;
 return true;
}
string region(V p){
 if(p.y>=11500)return southernName(p);
 if(penCityAt(p))return "PEN CITY";
 if(ruralTownAt(p))return countyBase==CountyBase::Reference?"MANGROVE COVE":"CYPRESS CROSSING";
 for(auto &zone:zones)if(zone.r.covers(p)){
  if(zone.r.x==20&&p.y<1920)return p.y<540?"PALM HEIGHTS":p.y>1430?"SOUTH BEACH":"BAYFRONT";
  if(zone.r.x==5780&&p.y<1920&&p.x<8320)return p.y<560?"OLD PORT":p.y>1400?"SALT FLATS":"EAST QUAY";
  if(zone.r.x==5780&&p.y>3780)return "MANGROVE BIGHT";
  return zone.name;
 }
 if(land(p))return "OLD CAUSEWAY";
 return "PEARL STRAIT";
}
void palm(int x,int y,int r){
 if(natureCleared({double(x),double(y)}))return;
 if(!visible({double(x),double(y)},70))return;
 disk(x+6,y+7,r*2/3,0x456e53);
 for(int i=0;i<8;i++){V u=dir(i*PI/4+.18),p{double(x),double(y)};
  line(p,p+u*r,7,0x144653);line(p,p+u*(r-4),9,i%2?0x158361:0x257258);
  line(p+u*6,p+u*(r-5),4,i%2?0x86c865:0x4abb78);}
 disk(x,y,5,0x176252);b(x-3,y-3,4,4,gold);
}
void pineCanopy(int x,int y,int r){
 if(natureCleared({double(x),double(y)}))return;
 disk(x+4,y+5,r+3,0x40573e);
 for(int i=0;i<3;i++){
  int w=r-i*5;
  line({double(x),double(y+w)},{double(x-w),double(y-w/2)},3,i==1?0x52784d:0x345d43);
  line({double(x-w),double(y-w/2)},{double(x+w),double(y-w/2)},3,i==1?0x6a8950:0x3d6945);
  line({double(x+w),double(y-w/2)},{double(x),double(y+w)},3,i==1?0x52784d:0x345d43);
 }
 disk(x,y,3,0x8a9b62);
}
void cypressCanopy(int x,int y,int r){
 if(natureCleared({double(x),double(y)}))return;
 disk(x+5,y+7,r+4,0x3c5640);
 for(auto [dx,dy,scale]:{tuple<int,int,int>{-7,0,8},{5,-7,9},{8,6,7},{-3,8,7}})disk(x+dx,y+dy,r-scale,0x456943);
 disk(x-3,y-4,r/3,0x708957);disk(x+5,y+5,r/4,0x557846);
}
void mangroveCanopy(int x,int y,int r){
 if(natureCleared({double(x),double(y)}))return;
 for(int i=0;i<8;i++){V u=dir(i*PI/4+.18);line({double(x),double(y)},{x+u.x*(r+10),y+u.y*(r+10)},2,0x695c3e);}
 disk(x+3,y+5,r+3,0x354b3d);disk(x-3,y-3,r,0x4b704b);disk(x+5,y-2,r-5,0x638452);
}
void palmettoClump(int x,int y,int r){
 if(natureCleared({double(x),double(y)}))return;
 disk(x+4,y+5,r+3,0x536344);
 for(int i=0;i<5;i++){
  V u=dir(i*2*PI/5+.15);
  line({double(x),double(y)},{x+u.x*r,y+u.y*r},4,i%2?0x698653:0x84975a);
 }
 disk(x,y,4,0x746b42);
}
void sawgrassTuft(int x,int y,unsigned n){
 if(natureCleared({double(x),double(y)}))return;
 for(int i=0;i<7;i++){
  double a=(n%360)*PI/180.+i*PI/3.5;int len=12+(n>>(i%16))%12;
  line({double(x),double(y)},{x+cos(a)*len,y-sin(a)*len},2,i%3?0x8f9c58:0xb2a866);
 }
}
bool builtDistrictAt(V p){
 for(int i=0;i+1<int(zones.size());i++)
  if(zones[i].name!="CYPRESS CROSSING"&&zones[i].name!="MANGROVE COVE"&&zones[i].r.covers(p))return true;
 for(auto &s:sites)if(s.r.covers(p,48))return true;
 return false;
}
void mainlandFlora(V cam){
 constexpr int spacing=240;
 for(int gy=max(0,int(cam.y-470)/spacing);gy<=int(cam.y+420)/spacing;gy++)
 for(int gx=max(0,int(cam.x-600)/spacing);gx<=int(cam.x+600)/spacing;gx++){
  unsigned n=terrainNoise(gx,gy);
  V p{double(gx*spacing+40+int(n%161)),double(gy*spacing+34+int((n>>8)%171))};
  if(!mainIslandLand(p)||builtDistrictAt(p)||natureCleared(p))continue;
  int mx=int(p.x)%640,my=int(p.y)%640;
  if(abs(mx-320)<135||abs(my-320)<135)continue;
  switch(mainlandBiome(p)){
   case BlackwaterMarsh:
    if(n%100<54)sawgrassTuft(p.x,p.y,n);
    if(n%100>=62&&n%100<87)cypressCanopy(p.x,p.y,18+n%11);
    break;
   case MangroveCoast:
    if(n%100<49)mangroveCanopy(p.x,p.y,17+n%12);
    else if(n%100<69)sawgrassTuft(p.x,p.y,n);
    break;
   case KeysScrub:
    if(n%100<38)palmettoClump(p.x,p.y,16+n%10);
    else if(n%100<54)disk(p.x,p.y,8+n%8,0x63764d);
    break;
   case CoastalBeach:
    if(n%100<9)palm(p.x,p.y,17+n%11);
    else if(n%100<15)disk(p.x,p.y,5+n%5,0x89915e);
    break;
   default:
    if(n%100<37)pineCanopy(p.x,p.y,18+n%12);
    else if(n%100<54)palmettoClump(p.x,p.y,15+n%10);
    break;
  }
 }
}
void lamp(int x,int y,double night){
 box(x-5,y-5,10,10,cream);if(night>.01)glow({double(x),double(y)},62,0xffb95c,int(70*night));
}
void building(const Building&s,double night){
 auto [x,y,w,h]=s.r;int cx=x+w/2;
 if(!visible(V{cx*1.,y+h*.5},max(250,w/2)))return;
 if(s.style==Tower){
  int height=84+int(terrainNoise(x,y)%7)*12;
  b(x+16,y+18,w,h,0x494757);
  box(x,y,w,h,0x26384d,ink,5);
  for(int j=0;j<height;j+=12){
   b(x+5,y+h-height+j,w-10,3,0x687586);
   for(int i=10;i<w-14;i+=17)
    b(x+i,y+h-height+j+4,12,6,night>.2&&terrainNoise(i+x,j+y)%3?0xfcd986:0x53849b);
  }
  h-=height;
 }else if(s.style==Cottage||s.style==Barn){
  b(x+7,y+8,w,h,0x695947);
  box(x,y,w,h,s.roof,ink,3);
  b(x+3,y+h/2,w-6,h/2-3,dim(s.roof,170));
  for(int i=10;i<w-6;i+=14)b(x+i,y+4,2,h-8,dim(s.roof,198));
  b(x+2,y+h/2-2,w-4,4,cream);
  int porch=s.top?y:y+h-16;
  box(x+14,porch,w-28,16,0xcda576,cream,2);
  for(int i=17;i<w-14;i+=26)b(x+i,porch,4,16,cream);
  if(!s.name.empty())banner(s.name,cx,y+h/2,mint,2);
  return;
 }else if(s.style==Warehouse){
  box(x,y,w,h,s.roof,ink,4);
  for(int i=12;i<w-8;i+=16)b(x+i,y+4,4,h-8,dim(s.roof,190));
  for(int i=24;i<w-46;i+=70)box(x+i,y+h-26,44,26,0x414653,cream,3);
  if(!s.name.empty())banner(s.name,cx,y+24,gold,2);
  return;
 }
 b(x+9,y+11,w,h,0x635c66);box(x,y,w,h,s.roof,ink,4);b(x+4,y+5,w-8,5,cream);
 for(int t=20;t<h-6;t+=14)b(x+5,y+t,w-10,3,dim(s.roof,209));
 b(x+4,y+h-9,w-8,6,dim(s.roof,177));
 for(int a:{x+27,x+w-27}){
 int l=y+(s.top?h-32:32);box(a-16,l-16,34,34,0x96889c);disk(a,l,11,deep);
 for(int j=-1;j<=1;j+=2){b(a-2,l+j*5-3,4,7,0xb5acb1);b(a+j*5-3,l-2,7,4,0xb5acb1);}
 }
 int cy=s.top?y+16:y+h-16;
 U neon=s.roof&1?mint:pink;
 if(s.name=="LAST FRAME"){
  banner(s.name,cx,cy-13,pink,4);
  for(int i:{cx-137,cx+137}){box(i-15,cy-34,30,42,ink);disk(i,cy-8,7,cream);b(i-3,cy-26,6,16,cream);b(i-4,cy-21,8,4,red);}
  b(cx-89,cy+13,178,26,ink);txt("B O W L I N G",cx,cy+25,2,mint);
 }else if(!s.name.empty())banner(s.name,cx,cy,neon,width(s.name,3)<w-30?3:2);
 if(night>.1)glow({double(cx),double(cy)},100,neon,int(night*50));
}
void street(int x,int y,int w,bool island){
 b(x,y-111,w,222,0xbd9996);b(x,y-107,w,214,paper);
 for(int j=x+16;j<x+w;j+=34)b(j,y-107,2,214,0xc9a598);
 b(x,y-76,w,152,ink);b(x,y-72,w,144,road);
 for(int k:{-64,62})b(x,y+k,w,2,0xa6a7b5);
 for(int k:{-5,2})b(x,y+k,w,3,gold);
 for(int a:cols)if(a>x&&a<x+w&&junction(a,y)){
 b(a-75,y-116,150,232,road);
 for(int j:{-1,1})for(int i=-61;i<=62;i+=12){
  b(a+(j<0?-113:88),y+i,24,7,cream);b(a+i,y+(j<0?-113:88),7,24,cream);
 }
 for(int k:{-1,1}){box(a+k*86-7,y-k*85-12,14,26,ink);b(a+k*86-3,y-k*85-8,6,6,red);b(a+k*86-3,y-k*85+2,6,6,mint);}
 }
 (void)island;
}
#include "coast_art.hpp"
#include "glades.hpp"
void paintedTerrain(){
 if(terrainEdits.empty()&&roadEdits.empty()&&!terrainImage.painted)return;
 for(int y=max(0,-oy/TerrainCell)*TerrainCell;y<min(MY,H-oy);y+=TerrainCell)
  for(int x=max(0,-ox/TerrainCell)*TerrainCell;x<min(MX,W-ox);x+=TerrainCell){
   int key=terrainKey({double(x),double(y)});
   if(paintedRoadEdits.count(key))b(x,y,TerrainCell,TerrainCell,road);
   else if(terrainOnly&&terrainImage.get(key))b(x,y,TerrainCell,TerrainCell,inkColors[terrainImage.get(key)]);
   else if(auto it=terrainEdits.find(key);it!=terrainEdits.end())
    b(x,y,TerrainCell,TerrainCell,it->second?0xc0b47c:0x158aa6);
  }
}
void scenery(V cam,double t,double night){
 origin({W*.5-cam.x,H*.5-cam.y});
 fill(buf.begin(),buf.end(),0x158aa6);
 for(int j=int(cam.y/18)-17;j<=int(cam.y/18)+16;j++)for(int i=int(cam.x/60)-10;i<int(cam.x/60)+10;i++){
 unsigned n=unsigned(i)*43123u+unsigned(j)*32989u;n^=n>>5;
 b(i*60+int(n%35)+int(6*sin(t+j)),j*18+int(n%11),10+n%26,2+n%2,n%4==0?0x65d2c9:0x249fb0);}
 coastArt(cam,t,night);
 if(cam.y>11170)glades(cam,t);
 for(int x:{2540,4490}){
 b(x-20,901,1330,147,0x116283);b(x-14,879,1318,162,ink);b(x-11,883,1312,154,0xb5b3a9);
 b(x-11,893,1312,134,road);
 b(x-11,900,1312,2,cream);b(x-11,1018,1312,2,cream);
 for(int j:{-4,2})b(x-11,960+j,1312,3,gold);
 for(int i=0;i<1290;i+=20)for(int y:{883,1027})b(x+i,y,5,10,ink);
 for(int i=0;i<1290;i+=120)for(int y:{885,1035}){box(x+i-6,y-7,16,14,0x90919b);b(x+i-2,y-4,8,4,cream);}
 for(int m=0;m<5;m++)for(int y:{882,1038}){
 int a=x+450+m*80;
 line({double(a),double(y)},{double(a+40),double(y+(y<960?20:-20))},6,deep);
 line({double(a+40),double(y+(y<960?20:-20))},{double(a+80),double(y)},6,deep);}
 }
 paintedTerrain();
 for(auto &s:sites)building(s,night);
 shoreline(cam);
 for(auto x : {1362,6528}){
  b(x-22,1092,154,169,0xebcd9e);
  for(int j=x-15;j<x+130;j+=23)b(j,1094,2,164,0xd4ad86);
 }
 for(int x:{1099,1468,6210,6555})palm(x,777,25);
 for(int x:{1138,1312,6324,6470})palm(x,1330,31);
 for(int x : {1144,1250,1356,6254,6370,6486}){
  box(x,575,26,26,0x5d8094);b(x+3,578,20,5,ice);
 }
 for(int x:{1382,1458,6556,6626})for(int y:{1134,1210}){
 b(x-29,y-8,58,16,0x86455a);disk(x,y,21,ink);disk(x,y,18,cream);
 for(int i=-17;i<=17;i++)for(int j=-17;j<=17;j++)if(i*i+j*j<320&&(int(atan2(i,j)*4/PI+8)%2))b(x+i,y+j,1,1,x%5?red:blue);}

 for(int x:{2540,4490,5780})for(int y:{640,1175}){
 int a=x==5780?x-165:x-8;
 box(a,y,166,32,0x97553d);
 for(int j=4;j<162;j+=12)b(a+j,y+3,9,26,0xe1ab73);
 for(int j=2;j<160;j+=42)for(int dy:{-4,24})box(a+j,y+dy,10,12,cream);
 }
 for(auto a:{V{2980,0},V{3550,0},V{5050,0},V{5460,0}}){
 int y=1900-int(fmod(t*72+a.x*1.9,2310.));if(y>790&&y<1120)continue;
 int x=a.x;for(int i=-16;i<=16;i++){int d=i*i/9;b(x+i,y+d,1,86-d,ink);if(abs(i)<14)b(x+i,y+d+4,1,78-d,white);}
 box(x-10,y+30,20,28,ice);b(x-10,y+63,20,11,red);b(x-3,y+10,6,16,red);
 for(int k:{-1,1})line({x+k*10.,y+86.},{x+k*19.,y+120.},3,0x95ecda);}
}
