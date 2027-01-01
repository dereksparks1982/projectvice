#pragma once
struct Route {
 V node,from,control,control2,to;
 double length=0,t=0,wait=0;
 int turn=0;
};
struct Threat {int target=-1,gun=0,cash=0;};
struct Boat {V p;double a=0,v=0;int owner=-1;};
struct Trip {
 int boat=-1,rob=-1;
 double hold=0;
 V pin{};
 int race=0,raceType=0,delivered=0;
 double deadline=0;
};
struct StreetStory {
 int car=-1,phase=0,cargo=0,amount=0;
 int driverHp=60,passengerHp=60,passenger=46;
 double nextAt=0,deadline=0,shotAt=0,drift=0;
 unsigned random=1976;
 bool passengerOut=false,taken=false;
};
struct RegionState {
 Route route[fleet];
 double fuel[fleet]{};
 Threat local[crowd];
 int wallet[32]{};
 double opens[pumps]{};
 Trip trip[2];
 Boat boats[docks];
 StreetStory street;
 int streetHeld[2]{};
 int streetHeldKind[2]{};
 unsigned finds=0;
 int stage=0,ending=0;
 double bulletin=0;
 int news=0;
 double squall=155;
 unsigned random=731;
};
constexpr V racePath[]={{640,2245},{1600,4160},{1600,8000},{1600,9920},{4800,9920},{7040,9920}};
constexpr V ruralRacePath[]={{3520,4800},{4800,5440},{4800,7360},{2240,7360},{2240,5440},{3520,4800}};
constexpr V cargo[]={{3840,4074},{7040,6809},signalBox,{8960,10146},{5760,10148},parrotCoveCenter};
const char* storyName[]={"PORT OFFICE","NETTLE PIER","RADIO CAY","CASA LUNA","GAZETTE","PARROT COVE UNION"};
constexpr V directions[]={{1,0},{0,1},{-1,0},{0,-1}};
struct Crossing {
 V p;
 int mask;
};
const vector<Crossing>& crossings(){
 static const auto plan=[](){
  vector<Crossing> nodes;
  for(int y:rows)for(int x:cols)if(junction(x,y)){
   V p{x*1.,y*1.};int mask=0;
   for(int k=0;k<4;k++){
    V d=directions[k];
    for(int j=1;j<=4;j++){
     V q=p+d*(j*640);
     bool connected=true;
     for(int t=0;t<=640;t+=40)if(!land(q-d*t,25)||!mainlandStreet(q-d*t,48)){connected=false;break;}
     if(!connected)break;
     if(junction(int(q.x),int(q.y))){mask|=1<<k;break;}
    }
   }
   nodes.push_back({p,mask});
  }
  return nodes;
 }();
 return plan;
}
int heading(double a){return (int(lround(a*2/PI))%4+4)%4;}
bool navigable(V q){
 return q.x>45&&q.x<MX-45&&q.y>45&&q.y<MY-45&&(worldWiped?!land(q):!inland(q,-32));
}
bool samePlace(V a,V b,double r){V d=a-b;return abs(d.x)<=r&&abs(d.y)<=r&&d.dot(d)<r*r;}
