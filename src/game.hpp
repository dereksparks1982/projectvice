#pragma once
#include "arsenal.hpp"
#include "region.hpp"
#include "dispatch.hpp"
#include "dialogue.hpp"
#include "motors.hpp"
#include "earth.hpp"
#include "driving.hpp"
#include "reference.hpp"
#include "city_presets.hpp"
#include "tale.hpp"
struct Car {
 V p;
 double a=0,v=0;
 U color=mint;
 int type=0,traffic=0,owner=-1;
 bool stolen=false;
};
struct Hero {
 V p;
 double a=0;
 int money=0,car=-1,job=-1;
 double heat=0,steps=0;
 V patrol;
 int outings=0;
 double idle=0;
 int wage=0;
 int errand=0;
 double breakTime=0;
};
template<int vehicles,int citizens,int slots=Arms> struct PlayData {
 Hero h[2];
 int active=0;
 double time=0;
 Car cars[vehicles];
 int count=0;
 int tow=0,rider=-1;
 double start=0;
 int fare=-1,guest=-1,rides=0;
 double next=20;
 unsigned seed=0;
 double bell=0,towAccel=-1;
 int mystery=0,caller=-1;
 double ringAt=6;
 int rumor=0;
 CombatData<vehicles,citizens,slots> fight;
 RegionState coast;
 County county;
 MotorPool motors;
 EarthState earth;
 MachineUse machine[fleet];
 Tale tale;
};
using State=PlayData<fleet,crowd>;
string names[]={"RAY","KIT"};
U colors[]={mint,pink};
V targets[]={{6400,1044},{1280,876},{3970,875},{640,1045},{7060,1515},
 {1280,2790},{3840,4072},{8960,2152},{13440,873},{12800,4247},{7680,6632},{1280,10008},{5760,10008},{8960,10008}};
string places[]={"EAST QUAY MARINA","LAST FRAME LANES","PEARL KEY CAFE","PAYDAY LOANS","SALT FLATS",
 "COUNTY JAIL","TANK FARM","GRAND PALM","CORAL KEY","KESTREL NAS","NETTLE PIER","SPOONBILL","GAZETTE","CASA LUNA"};
constexpr int stops=size(targets);
static_assert(size(places)==stops);
struct Controls{int x=0,y=0;bool fast=false;};
struct Game {
 State s{};
 array<TireMotion,fleet> tires{};
 string info;
 double ttl=0;
 int view=0,mapScale=0;
 bool muted=false;
 double aim=0;
 int pins=-1;
 int tone=0;
 V camera{};
 V mapPan{},dragFrom{};
 bool mapDrag=false,mapDragged=false;
 Hero& me(){return s.h[s.active];}
 Hero& other(){return s.h[1-s.active];}
 Car& car(){return s.cars[me().car];}
 double elapsed(){return s.time-s.start;}
 V towPos(){
  double x=1370+max(0.,elapsed()-4)*61;
  if(s.towAccel>=0)x+=max(0.,s.time-s.towAccel)*64;
  return {min(5900.,x),991-min(130.,max(0.,x-5710.)*.7)};
 }
 V runner(){return {1314+clamp(elapsed(),0.,4.)*16,881};}
 int destination(){return s.rider==s.active&&s.tow==2?2:s.guest==s.active?(s.fare<5?(s.fare+2)%5:(s.fare+3)%stops):me().job;}
 string money(int n){return "$"+to_string(n);}
 void note(string a,double n=3){info=a;ttl=n;tone=1;}
 void add(Car c){s.cars[s.count++]=c;}
 V focus(){
  auto p=me().p;double f=clamp((p.y-960.)/85.,-1.,1.)*clamp((255.-abs(p.y-960))/150.,0.,1.);
  return p-V{0,78*f};
 }
 V booth(){return {3964,1042};}
 #include "home.inc"
 #include "builder.inc"
 #include "machinery.inc"
 #include "market.inc"
 #include "garage.inc"
 #include "combat.inc"
 #include "street.inc"
 #include "traffic.inc"
 #include "journey.inc"
 #include "undercover.inc"
 #include "jeweller.inc"
 #include "police.inc"
 #include "search.inc"
 #include "tale.inc"
 #include "gps.inc"
 void init(unsigned seed=79){
  *this=Game{};s.seed=seed;
  // The campaign is always laid out on the built-in map.
  bool wiped=worldWiped;worldWiped=false;
  s.h[0].p={1242,1056};s.h[1].p={6380,1046};s.h[0].money=240;s.h[1].money=465;
  add({{1296,1044},0,0,mint,0,0,0});add({{6442,1047},0,0,pink,0,0,1});
  for(int a:{320,960,1600,2240,4160,6080,6720,7360,8000}){
   for(int y:{320,960,1600})if(a!=4160||y==960){
    if(a==960&&y==960)continue;
    add({{double(a+(a==8000||a==2240?-192:181)),y-85.},PI,0,U((a+y)%3==0?white:(a+y)%3==1?gold:red),y==320?1:0});
   }
  }
  for(int i=0;i<12;i++){
   int sign=i%2?1:-1;
   add({{double(128+i*681),960.+sign*34},sign==1?0.:PI,178.+(i%4)*8,U(i%3==0?gold:(i%3==1?0xb586ce:white)),i%3==0?1:0,sign});
  }
  for(int i:{0,1})for(int y:{320,1600})for(int n=0;n<4;n++){
   int sign=n%2?1:-1;
   add({{double(i*5760+340+n*580),y+sign*34.},sign==1?0.:PI,72.+n*5,U(n%2?0xff8457:ice),0,sign});
  }
  camera=focus();s.tow=1;for(int i=0;i<50;i++)s.fight.people[i].p=pedestrianPos(i,0);
  populate();
  openCounty();seedCars();streetInit();
  worldWiped=wiped;
 }
 bool occupied(int id){return s.h[0].car==id||s.h[1].car==id;}
 double carSeparation(V p,double a,const Car &o){
  V u=dir(a)*17,v=dir(o.a)*17;
  auto b2=[](V q){return b2Vec2{float(q.x),float(q.y)};};
  auto result=b2ComputeSegmentDistance(b2(p-u),b2(p+u),b2(o.p-v),b2(o.p+v));
  return sqrt(result.distanceSquared);
 }
 bool space(V q,int id,double ang,bool escaping=false){
  auto u=dir(ang);
  if((!worldWiped&&goldsmith.covers(q,26))||!openAt(q,15)||!openAt(q+u*21,14)||!openAt(q-u*21,14))return false;
  if(!earthPassable(s.earth,q,id>=0&&id<s.count&&machine(s.cars[id].type)))return false;
  for(int j=0;j<s.count;j++)if(j!=id){
   auto &o=s.cars[j];V d=q-o.p;
   if(abs(d.x)>80||abs(d.y)>80)continue;
   if(carSeparation(q,ang,o)>=31)continue;
   if(escaping&&id>=0&&id<s.count){
    auto &current=s.cars[id];double before=carSeparation(current.p,current.a,o),after=carSeparation(q,ang,o);
    if(before<31&&after+1e-7>=before&&
       (after>before+1e-7||(q-o.p).len()>(current.p-o.p).len()+1e-7))continue;
   }
   return false;
  }
  return true;
 }
 bool walk(V q,int ignore=-1){
  if(!openAt(q)||!earthFootPassable(s.earth,q)||(s.county.shut&&wcDoor.covers(q,8)))return false;
  for(int j=0;j<s.count;j++)if(j!=ignore){
   auto &o=s.cars[j];V d=q-o.p;if(abs(d.x)>50||abs(d.y)>50)continue;
   V u=dir(o.a);
   if(abs(d.dot(u))<39&&abs(d.dot(u.left()))<22)return false;
  }
  return true;
 }
 int nearest(){
  double best=1e6;int id=-1;
  for(int j=0;j<s.count;j++)if(!occupied(j)&&s.fight.body[j].hp>0){
   double d=(me().p-s.cars[j].p).len();
   if(d>=79||!clear(me().p,s.cars[j].p))continue;
   // Prefer the parked car at the curb over traffic passing beside it.
   double score=d+(s.cars[j].traffic?44:0)-(s.cars[j].owner==s.active?22:0);
   if(score<best){id=j;best=score;}
  }
  return id;
 }
 void enter(){
  if(board()||commandeer())return;
  auto &p=me();
  if(p.car>=0){
   auto &a=car();if(abs(a.v)>42){note("BRAKE FIRST   /   SPACE");return;}
   for(int j:{1,-1,2,0})for(int t:{34,48,64}){
    V q=a.p+dir(a.a+j*PI/2)*t;
    if(walk(q)&&clear(a.p,q)){tires[p.car]={};p.p=q;p.car=-1;a.v=0;tone=2;observeSwap(s.active);return;}
   }
   note("DOOR BLOCKED");return;
  }
  int id=nearest();if(id<0){note("NO CAR IN REACH",1);return;}
  Car &a=s.cars[id];
  if(streetGuard(id))return;
  if(a.owner<0&&!a.stolen&&lockedCar(id)){note("NEED KEY PRESS   /   K VEHICLE DESK");return;}
  p.car=id;tires[id]={};
  if(a.owner<0&&!a.stolen){
   a.stolen=true;
   note("STOLEN RIDE",2);crime(s.active,1,240);
  }else tone=2;
  a.traffic=0;a.v=0;p.p=a.p;p.a=a.a;observeSwap(s.active);
 }
 void switchTo(){
  mouse.cancel();cancelHold();power=0;
  if(s.motors.inviting>=0)endInvite();
  if(afloat())boat().v=0;
  if(me().car>=0){tires[me().car]={};car().v=0;}
  me().idle=0;s.active=1-s.active;camera=focus();
  string t=names[s.active]+"   /   "+occupation(s.active);
  if(me().wage)t+="   +"+money(me().wage)+" SIDE WORK";
  me().wage=0;note(t,2);tone=3;
 }
 void stride(Controls c,double dt){
  auto &p=me();V d{double(c.x),double(c.y)};
  if(d.len()>0){p.a=atan2(d.y,d.x);d=d.unit()*dt*(belt().evade>0?308:c.fast?160:96);
   V n=p.p+V{d.x,0};if(walk(n))p.p=n;
   n=p.p+V{0,d.y};if(walk(n))p.p=n;p.steps+=dt*(c.fast?16:10);}
 }
 void drive(Hero&p,Controls c,double dt){
  Car &a=s.cars[p.car];double speed=abs(a.v),oldVelocity=a.v;
  if(mouse.brake)c.fast=true;
  double steer=c.x,throttle=c.y;
  double targetDistance=-1;
  if(mouse.drive){
   V target=mouseWorld()-a.p;
   targetDistance=target.len();
   if(!c.x&&target.len()>24){
    double heading=atan2(target.y,target.x)-a.a;
    double error=atan2(sin(heading),cos(heading));
    steer=clamp(error*1.8-tires[p.car].yaw*.4,-1.,1.);
   }
  }
  double &tank=s.coast.fuel[p.car];V start=a.p;
  bool motorcycle=bike(a.type),heavy=machine(a.type);
  double dirt=groundGrip(s.earth,a.p,wet());if(heavy)dirt=min(1.,dirt+.28);
  if(targetDistance>=0&&!c.y&&!c.fast){
   double targetSpeed=model(p.car).top*grip(p.car)*dirt*clamp((targetDistance-24.)/240.,0.,1.);
   throttle=-clamp((targetSpeed-a.v)/30.,-1.,1.);
  }
  if(c.fast)a.v*=pow(wet()?.046:.018,dt);
  else if(tank<=0)a.v*=pow(.17,dt);
  else if(throttle)a.v-=throttle*(a.v*throttle>0?285:motorcycle?196:155)*dt*(heavy?1.:.55+.45*dirt);
  else a.v*=pow(.47,dt);
  if(s.fight.body[p.car].hp==0){a.v=0;return;}
  a.v=clamp(a.v,-113.*dirt,model(p.car).top*grip(p.car)*dirt);if(abs(a.v)<.35)a.v=0;
  auto &motion=tires[p.car];
  tireStep(motion,a.v/10.,(a.v-oldVelocity)/(10.*max(dt,.001)),
   steer*(power==1?1.15:1.),clamp(dirt*grip(p.car),.18,1.),c.fast,dt);
  auto &t=s.motors.title[p.car].tyre;
  double pull=motorcycle?0:((t[0].psi-t[1].psi)*2+t[2].psi-t[3].psi)/225.;
  double an=a.a+motion.yaw*dt+dt*pull*clamp(a.v/90.,-1.,1.);
  if(space(a.p,p.car,an,true))a.a=an;
  V q=a.p+dir(a.a)*(a.v*dt)+dir(a.a).left()*(motion.lateral*10*dt);
  // Ease straight starts off the curb into the outbound lane.
  if(!worldWiped&&a.p.y<11500&&!steer&&a.v>0&&abs(sin(a.a))<.045){
   for(int y:rows)if(abs(a.p.y-y)<100&&(a.p.y-y)*cos(a.a)>0){
    double delta=y+copysign(34.,cos(a.a))-a.p.y;
    q.y+=clamp(delta,-a.v*dt*.35,a.v*dt*.35);
   }
  }
  if(space(q,p.car,a.a,true))a.p=q;
  else if(!steer&&space(a.p+dir(a.a)*(a.v*dt),p.car,a.a,true))a.p=a.p+dir(a.a)*(a.v*dt);
  else {bool following=false;
   for(int i=0;i<s.count;i++){
    auto &lead=s.cars[i];
    if(lead.traffic&&cos(lead.a-a.a)>.98&&samePlace(lead.p,a.p,79)&&(lead.p-a.p).dot(dir(a.a))>0){
     a.v=min(a.v,lead.v*.97);following=true;break;
    }
   }
   if(!following){if(speed>80){note("FENDER BENDER",1);tone=4;}a.v*=-.23;motion={};}}
  double moved=(a.p-start).len();
  if(moved>.4){
   V side=dir(a.a).left();double slip=clamp(speed/max(80.,double(model(p.car).top))+abs(steer)*.12,0.,1.);
   if(heavy)slip*=.45;
   earthTrack(s.earth,a.p+side*12,slip,wet());earthTrack(s.earth,a.p-side*12,slip,wet());
   machineryWork(p.car,moved);
  }
  s.motors.title[p.car].travel+=moved;
  double cost=moved*(motorcycle?.0018:a.type==1?.0033:.003)*(1+speed/1400.);
  if(tank>0&&cost>0){
   if(tank<=cost)note("OUT OF GAS   /   H FOR ROADSIDE HELP");
   else if(tank>15&&tank-cost<=15)note("LOW GAS   /   H TO LOCATE A PUMP");
   tank=max(0.,tank-cost);
  }
  p.p=a.p;p.a=a.a;
 }
 void interact(){
  auto &p=me();
  if((p.p-booth()).len()<107&&s.time>=s.ringAt&&s.mystery==0){
   s.mystery=1;s.caller=s.active;s.rumor=1;
   say(Hide,booth());note("VOICE: LOOK UNDER THE BLUE UMBRELLA AT BAIT & ICE.",7);return;
  }
  if(s.mystery==1&&(p.p-V{1458,1134}).len()<82){
   s.mystery=2;p.money+=180;note("A WET ENVELOPE.  $180.  AND A PHOTO OF "+names[1-s.caller]+".",6);return;
  }
  if(s.tow==1&&(p.p-runner()).len()<230){
   if(p.car<0){if((p.p-lanes).len()<85){view=4;pins=-1;aim=0;return;}note("GET A CAR AND GIVE HIM A LIFT");return;}
   if(p.job>=0||s.guest==s.active){note("FINISH THE CURRENT FARE FIRST");return;}
   s.start=min(s.start,s.time-4.);s.towAccel=s.time;s.tow=2;s.rider=s.active;note("CATCH THAT TOW TRUCK   /   EAST ON THE BRIDGE",4);return;
  }
  if(s.fare>=0&&s.guest<0&&(p.p-targets[s.fare]).len()<112&&(p.car>=0||(p.p-lanes).len()>103)){
   if(p.car<0||destination()>=0){note("YOU NEED A FREE CAR");return;}
   s.guest=s.active;note("FARE   /   "+places[destination()]);return;
  }
  if((p.p-lanes).len()<103){
   if(p.car>=0){note("GET OUT TO BOWL");return;}
   view=4;pins=-1;aim=0;return;}
  view=2;
 }
 void job(){
  if(me().job>=0){me().job=-1;note("JOB RETURNED TO DISPATCH");}
  else if(destination()>=0)note("FINISH YOUR RIDE FIRST");
  else{
   me().job=me().p.x>4600?(s.active?2:1):(s.active?3:0);
   if(me().p.y>1920||me().p.x>8320||trip().delivered>0){
    me().job=5+roll(stops-5);
    if(samePlace(targets[me().job],me().p,760))me().job=(me().job+1)%stops;
   }
   if(samePlace(me().p,targets[me().job],250))me().job=0;
   note("DELIVERY   /   "+places[me().job]);
  }view=0;
 }
 void activity(){
  if(view!=4)return;
  if(pins<0){pins=clamp(10-int(abs(sin(aim))*10.7),0,10);tone=2;
   me().outings++;if(me().outings==3)tone=3;
  }else view=0;
 }
 void taxi(){
  if(me().outings<3){note("JO   /   MEET ME AT LAST FRAME LANES");}
  else if(afloat()||me().car!=-1||me().heat>0)note("ON FOOT ONLY   /   NO HEAT");
  else {
   V q=me().p.x<4400?V{6330,878}:V{1200,870};
   if(walk(q)){me().p=q;camera=q;note("JO   /   THIS RIDE IS ON ME");}
   else note("JO   /   CURB IS BLOCKED");
  }view=0;
 }
 #include "routine.inc"
 void update(Controls c,double dt){
  syncWorld();
  if(visit>0){
   visit-=dt;
   if(visit<=0)note(club()?"LEN   /   +$25 ON EVERY CHOP SALE":"VERA   /   K THEN 9 FOR A PREMIUM CAR LEAD",5);
   return;
  }
  if(view==8){if(typing)return;camera.x=clamp(camera.x+c.x*dt*(c.fast?2100:410)/editorScale(),0.,double(MX));camera.y=clamp(camera.y+c.y*dt*(c.fast?2100:410)/editorScale(),0.,double(MY));return;}
  if(flight.kind){fly(c,dt);return;}
  if(worldWiped){if(!view)blankUpdate(c,dt);return;}
  if(view==4)aim+=dt*2.75;
  if(view!=0)return;
  ttl-=dt;
  powerTick(dt);if(power==1)dt*=.38;
  s.time+=dt;rubberTick(dt);
  Hero &p=me();if(!taleLive())background(1-s.active,dt);
  if(c.x||c.y){
   p.breakTime=0;
   if(file().yielded){file().yielded=false;file().cuffs=0;note("RESISTING ARREST");}
  }
  if(belt().dead>0||file().busted>0||file().yielded){}else if(afloat())sail(c,dt);else if(p.car>=0)drive(p,kitDriving(c,dt),dt);else stride(c,dt);
  streetPreTick(dt);
  for(int i=0;i<s.count;i++)if(s.cars[i].traffic)trafficTick(i,dt);
  streetTick(dt);
  journeyTick(dt);
  if(partnerWithRay())partnerTick(dt);
  taleTick(dt);gpsTick(dt);
  policeTick(dt);inviteTick();
  pocketCash();ambient(dt);
  if(s.mystery==0&&s.time>s.ringAt&&int(s.time*1.3)!=int((s.time-dt)*1.3)&&(p.p-booth()).len()<255)tone=3;

  if(s.tow==1&&elapsed()>21)s.tow=3;
  if(s.tow==2){
   auto &h=s.h[s.rider];
   if(h.p.x>1780&&abs(h.p.x-towPos().x)<255&&abs(h.p.y-960)<150){
    s.tow=4;h.money+=80;s.bell=s.time;if(&h==&p)note("...THAT'S NOT HIS CAR.   /   +$80",5);
   }else if(elapsed()>41){s.tow=3;if(&h==&p)note("HE GOT AWAY");}
  }
  if(s.fare<0&&s.time>=s.next){
   s.seed=s.seed*1664525u+1013904223u;s.fare=(s.seed>>8)%stops;
   s.next=s.time+80;
  }
  if(s.fare>=0&&s.guest<0&&s.time>s.next){s.fare=-1;s.next=s.time+15;}
  int dest=destination();
  if(dest>=0&&!(s.tow==2&&s.rider==s.active)&&(p.p-targets[dest]).len()<98){
   if(s.guest==s.active){p.money+=95;s.guest=s.fare=-1;s.next=s.time+25;s.rides++;note("FARE PAID   /   +$95");}
   else {trip().delivered++;p.money+=140;p.job=-1;note("DELIVERY COMPLETE   /   +$140");}tone=3;
  }
  V look=afloat()?dir(p.a)*(boat().v*.39):p.car>=0?dir(p.a)*clamp(car().v*.46,-60.,138.):V{};
  if(mouse.zoom|| (mouse.right&&gear[belt().weapon].alt==Focus))look=look+(mouse.at-center)*.36;
  V z=focus()+look;z.x=clamp(z.x,250.,MX-250.);z.y=clamp(z.y,180.,MY-180.);
  camera=camera+(z-camera)*min(1.,dt*6);
  combatTick(dt);
 }
};
