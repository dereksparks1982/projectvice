#pragma once
constexpr int MX=8320, MY=1920;
struct Rect {
 int x,y,w,h;
 bool covers(V p,int k=0)const{return p.x>x-k&&p.x<x+w+k&&p.y>y-k&&p.y<y+h+k;}
};
struct Building{Rect r;U roof;string name;bool top;};
vector<Building> sites;
const int cols[]={320,960,1600,2240,4160,6080,6720,7360,8000};
const int rows[]={320,960,1600};
const array<Rect,3> regions={Rect{20,20,2520,1880},Rect{3830,570,660,780},Rect{5780,20,2520,1880}};
V lanes{1280,872}, dock{6400,1045};
void setup(){
 const U roofs[]={0xe08273,0x74aead,0xbf7183,0xcb985b,0xe8b878,0x7894aa};
 string signs[]={"VISTA","PALMS","GAS","POLAR","TIKI","DISCO","RADIO","BANK","AUTO","CAPRI","HOTEL","VINYL","SUNSET","BAIT","POOL","TACOS"};
 for(int i:{0,1,2,3,9,10,11,12})for(int j=0;j<4;j++){
  int x=i*640,y=j*640;
  int a=x+(i==0||i==9?60:-180), e=x+(i==3||i==12?-28:180);
  int c=y+(j==0?52:-184), d=y+(j==3?-44:184);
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
 sites.push_back({{4270,1090,158,160},0xc1986d,"FUEL",true});
}
bool bridge(double x){return (x>=2540&&x<=3830)||(x>=4490&&x<=5780);}
bool land(V p,int k=0){
 for(auto r:regions)if(r.covers(p,-k))return true;
 return abs(p.y-960)<66-k&&p.x>2300&&p.x<6000;
}
bool openAt(V p,int k=8){if(!land(p,k))return false;
 for(auto &s:sites)if(s.r.covers(p,k))return false;
 return true;}
string region(V p){if(p.x<2540)return p.y<540?"PALM HEIGHTS":p.y>1430?"SOUTH BEACH":"BAYFRONT";
 if(p.x<3830)return "NORTH SPAN";
 if(p.x<4490)return "PEARL KEY";
 if(p.x<5780)return "SOUTH SPAN";
 return p.y<560?"OLD PORT":p.y>1400?"SALT FLATS":"EAST QUAY";}
void palm(int x,int y,int r){
 if(!visible({double(x),double(y)},70))return;
 disk(x+6,y+7,r*2/3,0x456e53);
 for(int i=0;i<8;i++){V u=dir(i*PI/4+.18),p{double(x),double(y)};
  line(p,p+u*r,7,0x144653);line(p,p+u*(r-4),9,i%2?0x158361:0x257258);
  line(p+u*6,p+u*(r-5),4,i%2?0x86c865:0x4abb78);}
 disk(x,y,5,0x176252);b(x-3,y-3,4,4,gold);
}
void lamp(int x,int y,double night){
 box(x-5,y-5,10,10,cream);if(night>.01)glow({double(x),double(y)},62,0xffb95c,int(70*night));
}
void building(const Building&s,double night){
 auto [x,y,w,h]=s.r;int cx=x+w/2;
 if(!visible(V{cx*1.,y+h*.5},250))return;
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
 }else banner(s.name,cx,cy,neon,width(s.name,3)<w-30?3:2);
 if(night>.1)glow({double(cx),double(cy)},100,neon,int(night*50));
}
void street(int x,int y,int w,bool island){
 b(x,y-111,w,222,0xbd9996);b(x,y-107,w,214,paper);
 for(int j=x+16;j<x+w;j+=34)b(j,y-107,2,214,0xc9a598);
 b(x,y-76,w,152,ink);b(x,y-72,w,144,road);
 for(int k:{-64,62})b(x,y+k,w,2,0xa6a7b5);
 for(int k:{-5,2})b(x,y+k,w,3,gold);
 for(int a:cols)if(a>x&&a<x+w){
 b(a-75,y-116,150,232,road);
 for(int j:{-1,1})for(int i=-61;i<=62;i+=12){
  b(a+(j<0?-113:88),y+i,24,7,cream);b(a+i,y+(j<0?-113:88),7,24,cream);
 }
 for(int k:{-1,1}){box(a+k*86-7,y-k*85-12,14,26,ink);b(a+k*86-3,y-k*85-8,6,6,red);b(a+k*86-3,y-k*85+2,6,6,mint);}
 }
 (void)island;
}
void scenery(V cam,double t,double night){
 origin({W*.5-cam.x,H*.5-cam.y});
 fill(buf.begin(),buf.end(),0x158aa6);
 for(int j=int(cam.y/18)-17;j<=int(cam.y/18)+16;j++)for(int i=int(cam.x/60)-10;i<int(cam.x/60)+10;i++){
 unsigned n=unsigned(i)*43123u+unsigned(j)*32989u;n^=n>>5;
 b(i*60+int(n%35)+int(6*sin(t+j)),j*18+int(n%11),10+n%26,2+n%2,n%4==0?0x65d2c9:0x249fb0);}
 for(auto [x,y,w,h]:regions){
 b(x-20,y-20,w+40,h+40,0x4fd4c0);b(x-9,y-9,w+18,h+18,cream);
 b(x,y,w,h,0x77b079);
 for(int i=x+12;i<x+w;i+=46)for(int j=y+9;j<y+h;j+=38)if(visible({double(i),double(j)},40))
 b(i+(j%19),j+(i%13),9,4,0x88bd7d);
 for(int a:cols)if(a>x&&a<x+w){
 b(a-108,y+4,216,h-8,paper);b(a-76,y+6,152,h-12,ink);b(a-72,y+8,144,h-16,road);
 for(int k=-1;k<=1;k+=2)b(a+k*63,y+19,2,h-38,0xa6a7b5);
 for(int j=y+30;j<y+h-30;j+=44)b(a-2,j,4,23,gold);
 }
 for(int a:rows)if(a>y&&a<y+h)street(x+5,a,w-10,h<1400);
 for(int a:cols)if(a>x&&a<x+w)for(int j:rows)if(j>y&&j<y+h){
 for(int k:{-1,1})for(int l:{-1,1})palm(a+k*132,j+l*135,26+(a%7));
 }
 for(int a:{x+20,x+w-20})for(int j=y+38;j<y+h;j+=77)if(abs(j-960)>112)palm(a,j,22);
 }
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
 for(auto &s:sites)building(s,night);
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
