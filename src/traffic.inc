// An incoming lane ends 102 units before the crossing. Reserve the
// crossing for the turn, following a cubic arc to the outgoing lane.
unsigned roll(unsigned limit){
 auto &n=s.coast.random;n=n*1664525u+1013904223u;return (n>>8)%limit;
}
void planNext(int i){
 auto &a=s.cars[i];auto &r=s.coast.route[i];
 int h=heading(a.a);
 V u=directions[h],l=u.left();r={};
 double best=1e6;int mask=0;
 for(auto &node:crossings()){
  V d=node.p-a.p;
  if(abs(d.dot(l)+34)>2||d.dot(u)<-2||d.dot(u)>=best)continue;
  if(!(node.mask&(1<<((h+2)%4))))continue;
  best=d.dot(u);r.node=node.p;mask=node.mask;
 }
 if(!mask||best>2600){r.node=a.p-l*34;r.turn=2;return;}
 for(double j=0;j<best;j+=80)if(!land(a.p+u*j,16)){r.node=a.p-l*34;r.turn=2;return;}
 bool left=mask&(1<<((h+3)%4)),right=mask&(1<<((h+1)%4));
 if((mask&(1<<h))&&(!(left||right)||roll(100)<65))r.turn=0;
 else if(left||right)r.turn=right&&(!left||roll(2))?1:3;
 else r.turn=2;
}
void startArc(int i,bool reverse){
 auto &a=s.cars[i];auto &r=s.coast.route[i];V u=directions[heading(a.a)];
 if(reverse){r.turn=2;r.node=a.p-u.left()*34;}
 V v=directions[(heading(a.a)+r.turn)%4];
 r.from=a.p;
 if(r.turn==2){
  r.to=a.p-u.left()*68;
  r.control=r.from+u*45;r.control2=r.to+u*45;r.length=108;
 }else{
  r.to=r.node+v*102+v.left()*34;
  double bend=r.turn==1?38:r.turn==3?75:68;
  r.control=r.from+u*bend;r.control2=r.to-v*bend;
  r.length=(r.turn==1?107:r.turn==3?214:204);
 }
 r.t=0;r.wait=0;
}
void trafficTick(int i,double dt){
 if(abs(s.cars[i].traffic)==2){coastTraffic(i,dt);return;}
 V oldPos=s.cars[i].p;
 auto &a=s.cars[i];auto &r=s.coast.route[i];
 if(!r.node.x)planNext(i);
 if(!r.length&&(r.node-a.p).dot(dir(a.a))<=102){
  for(int j=0;j<s.count;j++)if(i!=j&&s.cars[j].traffic){
   auto &turn=s.coast.route[j];
   if(turn.length&&samePlace(turn.node,r.node,5)&&turn.wait<1.2&&
      (turn.turn||r.turn||abs(sin(a.a-s.cars[j].a))>.1))return;
  }
  startArc(i,false);
 }
 double speed=a.v*grip(i);
 double ang=a.a,t=r.t;
 V q;
 if(r.length){
  t=min(1.,r.t+dt*min(speed,r.turn?93.:210.)/r.length);
  double w=1-t;
  q=r.from*(w*w*w)+r.control*(3*t*w*w)+r.control2*(3*t*t*w)+r.to*(t*t*t);
  V tangent=(r.control-r.from)*(w*w)+(r.control2-r.control)*(2*t*w)+(r.to-r.control2)*(t*t);
  ang=atan2(tangent.y,tangent.x);
 }else q=a.p+dir(a.a)*(speed*dt);
 bool free=space(q,i,ang,true);
 for(auto &h:s.h)if(h.car<0&&samePlace(q,h.p,42))free=false;
 if(!free){
  r.wait+=dt;
  if(!r.length&&r.wait>2.4&&openAt(a.p+dir(a.a)*62,15))startArc(i,true);
  return;
 }
 s.motors.title[i].travel+=(q-oldPos).len();a.p=q;a.a=ang;r.wait=0;
 if(r.length){
  r.t=t;
  if(t>=1){a.a=heading(ang)*PI/2;a.traffic=(heading(ang)<2?1:-1);r={};}
 }
}
void populate(){
 auto &c=s.coast;
 c.random=s.seed^0xd0176u;
 for(int i=0;i<docks;i++)c.boats[i]={ports[i].berth(),PI/2,0,-1};
 for(int i=0;i<crowd;i++){
  if(i>=50)s.fight.people[i].p=pedestrianPos(i,s.time);
  newLocal(i);
 }
 // Additional wheels on both southern approaches, the port and the air base.
 for(int y:rows)for(int x:cols){
  if(!junction(x,y)||!junction(x+640,y)||!mainlandStreet({x+320.,double(y)},48)||(y<=1600&&x<8000))continue;
  if((x/640+y/640)%3==0&&s.count<160){
   add({{x+172.,y-87.},PI,0,U(roll(2)?0x67bac7:0xe5754d),int(roll(2))});
  }
  if((x/640+y/640)%2==0&&s.count<160){
   int sign=roll(2)?1:-1;
   add({{x+337.,y+sign*34.},sign>0?0.:PI,119.+roll(66),U(roll(2)?ice:gold),int(roll(3)==0),sign});
  }
 }
 for(V p:{V{11900,15598},V{12000,15403},V{12581,17600},V{13982,21600},V{9520,26962},V{1710,29300},V{4630,15120}}){
  if(s.count>=fleet||!space(p,-1,0))continue;
  add({p,0,0,U(roll(2)?0xe1805d:0x528ecc)});
 }
 // Working pickups, wagons and a feed-store van keep the rural town's
 // traffic distinct from Pen City and the Keys.
 for(auto p:ruralCars){
  if(s.count>=fleet||!space(p,-1,0))continue;
  add({p,0,0,0x8c7555});
 }
 for(int kind:{Dozer,Excavator}){
  V p{};
  for(int y=12160;y<18800&&!p.x;y+=96)for(int x=960;x<9600;x+=96){
   V q{double(x),double(y)};
   if(baseSurface(q)==SurfaceHard||!space(q,-1,0))continue;
   p=q;break;
  }
  if(p.x&&s.count<fleet)add({p,0,0,kind==Dozer?gold:0xd68a43,kind});
 }
 for(int j=1;j<int(size(mile));j++)for(int sign:{-1,1}){
  V u=(mile[j]-mile[j-1]).unit()*sign;
  V p=(mile[j]+mile[j-1])*.5+u.left()*33;
  if(s.count>=fleet||!space(p,-1,atan2(u.y,u.x)))continue;
  c.route[s.count].t=sign==1?j:j-1;
  add({p,atan2(u.y,u.x),0,sign==1?cream:blue,0,2*sign});
  s.cars[s.count-1].v=100+(j*17+sign*7)%45;
 }
 for(int i=0;i<s.count;i++)c.fuel[i]=i<2?87:i>=164?65:32+roll(66);
}
