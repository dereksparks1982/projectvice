#pragma once
#include <queue>
constexpr int CivilBike=4,PoliceBike=5,Marlin=6,Dozer=7,Excavator=8,ClassicCamaro=9;
constexpr U marlinBlue=0x2487ed;
bool bike(int kind){return kind==CivilBike||kind==PoliceBike;}
bool machine(int kind){return kind==Dozer||kind==Excavator;}
constexpr uint64_t bit(int i){return uint64_t(1)<<i;}
constexpr uint64_t allArms=(bit(Arms)-1);
constexpr int responseTime[]={0,35,75,150,270,480,780};
struct KitBag {
 uint64_t owned=bit(Fists)|bit(Baton)|bit(Pistol),carried=owned;
 int bank=0,loss=0,exposure=0,coat=0;
 double adrenaline=100;
 bool diamonds=false;
};
struct Call {
 int witness=-1,stars=0;
 V scene,phone;
 double dial=0,limit=0;
};
struct Dossier {
 int stars=0,contact=-1;
 V last;
 double grace=0,delay=0,unseen=0,cuffs=0,busted=0,blocking=0,angry=0;
 bool visible=false,met=false,talked=false,yielded=false;
 Call pending;
};
// Paired patrol endpoints. City, county, port and island shifts are physical
// vehicles even before a report. A unit can answer only one case at a time.
struct Beat {int west,east,y;bool motor;};
constexpr Beat beats[]={
 {320,2240,960,false},{320,2240,320,true},{320,2240,2240,false},
 {320,2240,4160,false},{3520,4800,4160,true},
 {6080,8000,960,false},{6720,10560,2880,true},{6080,9920,4160,false},
 {12480,13760,1600,false},{12480,13760,4160,true},{6720,8000,6720,false},
 {960,2240,9920,true},{4800,9280,9920,false},{6080,8640,10560,false}
};
constexpr int units=size(beats);
struct Officer {
 V car,feet,next,sweep;
 double angle=0,gun=0,absent=0,route=0,nextSweep=0;
 int who=-1,hp=100,east=1,trait=0;
 bool walking=false,returning=false;
 V pos() const {return walking?feet:car;}
};
constexpr int maxTrees=512;
struct County {
 double picked[maxTrees]{},restock=0,medication=0;
 bool shut=false;
 Dossier file[2];
 Officer unit[units];
 KitBag kit[2];
 bool arcade=false;
};
const char* traits[]={"EASYGOING","BY THE BOOK","ON THE TAKE","HOTHEAD","VETERAN","ROOKIE"};
const char* coats[]={"LINEN JACKET","DENIM","PALM SHIRT","BLACK LEATHER"};
constexpr U cloth[]={0xfdf6da,0x4299bf,0xec745f,0x3e3f56};
constexpr V precinct{1270,2793};
V payphone(V corner){return corner+V{106,92};}

// A small static navigation grid. Vehicles follow the roads. Officers are
// free to leave them on foot. Never compute a path to an unseen hero.
struct Streets {
 static constexpr int stride=64,nx=sourceWidth/stride,ny=sourceHeight/stride,N=nx*ny;
 array<unsigned char,N> pass{};
 static V point(int i){return {double(i%nx*stride+32),double(i/nx*stride+32)};}
 Streets(){
  for(int i=0;i<N;i++){
   V p=point(i);if(!openAt(p,16))continue;
   if(editedRoad(p)){pass[i]=2;continue;}
   if(builderWorld()){pass[i]=1;continue;}
   if(p.y>=11500){pass[i]=terrain(p).street?2:1;continue;}
   pass[i]=mainlandStreet(p,64)?2:1;
  }
 }
 int closeNode(V p,int mode)const{
  double best=1e12;int result=-1;
  int x=int(p.x/stride),y=int(p.y/stride);
  for(int j=max(0,y-6);j<=min(ny-1,y+6);j++)for(int k=max(0,x-6);k<=min(nx-1,x+6);k++){
   int n=j*nx+k;
   if(pass[n]<mode)continue;
   V d=point(n)-p;double dist=d.dot(d);
   if(dist<best){best=dist;result=n;}
  }
  return result;
 }
 V waypoint(V from,V to,bool foot)const{
  int mode=foot?1:2,a=closeNode(from,mode),b=closeNode(to,mode);
  if(a<0||b<0)return from;
  if(a==b)return foot?to:point(a);
  // Replan only on reaching a waypoint or when the target moves.
  vector<int> via(N,-1),work{a};via[a]=a;
  for(size_t j=0;j<work.size()&&via[b]<0;j++){
   int n=work[j];
   for(int i:{n-1,n+1,n-nx,n+nx}){
    if(i<0||i>=N||abs(i%nx-n%nx)>1||pass[i]<mode||via[i]>=0)continue;
    via[i]=n;work.push_back(i);
   }
  }
  if(via[b]<0)return from;
  while(via[b]!=a)b=via[b];
  return point(b);
 }
};
const Streets& grid(){
 static Streets streets;
 static unsigned revision=terrainRevision;
 if(revision!=terrainRevision){streets=Streets{};revision=terrainRevision;}
 return streets;
}
