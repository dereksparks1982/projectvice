// The opening story, Kit as a partner, and the passive / mid / psycho tracks.
bool taleLive(){return !worldWiped&&s.tale.step>TaleOff&&s.tale.step<TaleDone;}
bool partnerWithRay(){return taleLive()&&s.tale.step>TaleStore&&s.active==0;}
bool shotgun(){return partnerWithRay()&&s.tale.seat&&s.tale.riding&&me().car>=0;}
bool perk(int style){return s.tale.style[style]>=PerkAt;}
bool unpredictable(){
 for(int n:s.tale.style)if(n<MixedAt)return false;
 return true;
}
void credit(int style,int points){
 int before=s.tale.style[style];bool mixed=unpredictable();
 s.tale.style[style]=min(999,before+points);
 const char *earned[]={"PASSIVE PERK   /   BETTER PRICES AND SMOOTHER TALK",
  "STREET PERK   /   BIGGER TAKES AND EVERY CAR OPENS",
  "PSYCHO PERK   /   STEADIER AIM AND FASTER RELOADS"};
 if(before<PerkAt&&s.tale.style[style]>=PerkAt)note(earned[style],5);
 else if(!mixed&&unpredictable())note("UNPREDICTABLE   /   POLICE HESITATE TO SHOOT",5);
}
int discounted(int price){return perk(Passive)?price*4/5:price;}
void civilianHarmed(int i,int before,int after,int who){
 if(who!=s.active||before<=0)return;
 auto &t=s.tale;
 if(after<=0){
  t.civiliansDown++;
  if(t.step&&i==StoreGuard)t.facts|=GuardDown;
  if(t.step&&i==StoreClerk)t.facts|=StoreClerkDown;
  credit(Psycho,2);
 }else if(before==Bystander{}.hp)credit(Mid,1);
}
void officerHarmed(int before,int after){
 if(after<=0){s.tale.copsDown++;credit(Psycho,3);}
 else if(before==100)credit(Mid,1);
}
void placeStoreStaff(){
 for(int i:{StoreGuard,StoreClerk}){
  s.fight.people[i]=Bystander{};s.fight.people[i].p=i==StoreGuard?guardPost:clerkPost;
  s.coast.local[i]={-1,0,i==StoreGuard?18:35};
 }
}
// Ray is an ex-convict with a cheap street pistol, not a police officer.
void exConvict(){
 auto &k=s.county.kit[0];
 k.owned=k.carried=bit(Fists)|bit(Snub);
 s.fight.heroes[0].weapon=Snub;
}
void startStory(){
 exConvict();
 s.tale={};s.tale.step=TaleStore;s.active=0;
 s.h[0].money=40;s.h[0].p=rayStart;s.h[0].car=-1;s.h[0].a=-.4;
 s.h[1].p=kitStart;s.h[1].car=-1;s.h[1].a=PI;
 s.tow=3;s.mystery=2;s.ringAt=1e12;
 placeStoreStaff();
 for(int i=2;i<s.count;i++){
  auto &a=s.cars[i];
  if(a.traffic||a.owner>=0||occupied(i)||a.type!=0||machine(a.type))continue;
  a.p=getaway;a.a=PI;a.v=0;a.stolen=true;a.color=0xd8a13c;s.coast.fuel[i]=90;s.tale.car=i;break;
 }
 camera=focus();
 note("MASON'S   /   A GUARD HAS A SHOPLIFTER. WALK OVER.",7);
}
string taleName(){
 if(s.tale.step==TaleStore)return "MASON'S";
 if(s.tale.step==TaleRun)return countyBase==CountyBase::Reference?"EVERGLADES":"BLACKWATER SWAMP";
 if(s.tale.step==TaleLieLow)return "OLD SHACK";
 return "LUCERO GAS";
}
string taleObjective(){
 if(!taleLive())return "";
 switch(s.tale.step){
  case TaleStore:return "HELP KIT   /   F AT THE GUARD";
  case TaleDrive:return "FIRST JOB TOGETHER   /   LUCERO GAS";
  case TaleHoldup:return "AT THE TILL, WITH A GUN, PRESS F";
  case TaleRun:return countyBase==CountyBase::Reference?"GET OUT   /   DRIVE TO THE EVERGLADES":
   "GET OUT   /   DRIVE TO THE BLACKWATER SWAMP";
  case TaleDitch:return me().car>=0?"STOP AND DITCH THE CAR   /   E":"WALK AWAY FROM THE CAR";
  case TaleLieLow:return "FIND THE OLD SHACK AND LIE LOW   /   F";
 }
 return "";
}
V taleGoal(){
 if(!taleLive()||s.active!=0)return {};
 switch(s.tale.step){
  case TaleStore:return guardPost;
  case TaleDrive:case TaleHoldup:return me().car>=0?stations[TaleStation].pump():stations[TaleStation].till();
  case TaleRun:return gladesMark;
  case TaleLieLow:return hideout;
 }
 return {};
}
void kitBreaksFree(string line){
 s.tale.step=TaleDrive;s.tale.timer=0;
 note(line,6);tone=3;
}
bool taleAction(){
 if(!taleLive()||s.active!=0||me().car>=0)return false;
 auto &t=s.tale;
 if(t.step==TaleStore&&(me().p-s.fight.people[StoreGuard].p).len()<80){
  auto &guard=s.fight.people[StoreGuard];
  if(guard.hp<=0)return false;
  t.spared=true;credit(Passive,3);
  guard.scared=0;guard.mode=0;guard.wait=4;
  kitBreaksFree("RAY: SHE'S WITH ME. I'LL PAY. ...  KIT: NICE. I'M KIT.");return true;
 }
 if(t.step==TaleLieLow&&(me().p-hideout).len()<90){
  closed(0);closed(1);bag().coat=(bag().coat+1)%4;
  t.step=TaleDone;t.riding=t.seat=false;t.timer=0;
  view=13;mouse.cancel();note("NEW CLOTHES. NEW DAY.   TAB PLAYS AS KIT",6);tone=3;return true;
 }
 return false;
}
void policeArrive(){
 V spots[]={{5340,9954},{4920,9886}};int sent=0;
 for(int i=0;i<units&&sent<2;i++){
  if(beats[i].motor)continue;
  auto &u=s.county.unit[i];
  u={};u.car=spots[sent];u.next=u.car;u.angle=sent?0:PI;u.trait=1;u.who=0;u.gun=1.6+sent*.5;
  stepOut(u);sent++;
  if(sent==1)report(0,3,me().p,i);
 }
 s.tale.step=TaleRun;air(0,Hot);
 note("A CRUISER SAW IT ALL   /   SHOOT IT OUT OR RUN",5);
}
// A stopped, empty cruiser can be driven away.
int cruiserNear(){
 if(me().car>=0||afloat())return -1;
 for(int i=0;i<units;i++){
  auto &u=s.county.unit[i];
  if(u.absent<=0&&u.walking&&(me().p-u.car).len()<62&&clear(me().p,u.car))return i;
 }
 return -1;
}
bool commandeer(){
 int i=cruiserNear();
 if(i>=0){
  auto &u=s.county.unit[i];
  int slot=-1;double far=900;
  for(int j=2;j<s.count;j++){
   auto &a=s.cars[j];double d=(a.p-me().p).len();
   if(a.traffic||a.owner>=0||occupied(j)||j==s.tale.car||machine(a.type)||d<=far)continue;
   slot=j;far=d;
  }
  if(slot<0)return false;
  auto &a=s.cars[slot];
  a={u.car,u.angle,0,white,beats[i].motor?PoliceBike:2,0,-1,true};
  s.fight.body[slot]=Metal{};for(auto &ty:s.motors.title[slot].tyre)ty={};
  s.coast.fuel[slot]=85;s.motors.title[slot].model=0;
  release(u);u.absent=110;u.walking=false;
  me().car=slot;me().p=a.p;me().a=a.a;tires[slot]={};tone=2;
  s.tale.facts|=CruiserTaken;credit(Mid,1);
  crime(s.active,2,300);note("POLICE CRUISER   /   YOURS NOW",3);return true;
 }
 return false;
}
bool swapSeats(){
 if(taleLive()&&s.tale.step==TaleStore){note("SHE HAS A PROBLEM FIRST");return true;}
 if(!partnerWithRay())return false;
 if(me().car<0||!s.tale.riding){note("KIT IS WITH YOU   /   TAB SWAPS SEATS IN A CAR");return true;}
 s.tale.seat=!s.tale.seat;s.tale.stuck=s.tale.back=0;mouse.cancel();
 note(s.tale.seat?"KIT DRIVES   /   MOUSE TO SHOOT":"YOU DRIVE   /   KIT SHOOTS",3);return true;
}
Controls kitSteering(Controls c,double dt){
 if(!shotgun()||c.x||c.y||c.fast)return c;
 auto &a=car();auto &t=s.tale;
 if(route.size()<2){c.fast=true;return c;}
 V aim=route[1];
 for(size_t i=1;i<route.size();i++){aim=route[i];if((aim-a.p).len()>110)break;}
 double heading=atan2(aim.y-a.p.y,aim.x-a.p.x)-a.a;
 double error=atan2(sin(heading),cos(heading));
 if(t.back>0){t.back-=dt;return {error>0?-1:1,1,false};}
 double distance=(goal()-a.p).len();
 if(distance<150){c.fast=true;return c;}
 // Kit is a practised driver: she turns in tightly instead of fighting the tyres.
 double turned=a.a+clamp(error,-2.8*dt,2.8*dt);
 if(abs(a.v)>4&&space(a.p,me().car,turned,true))a.a=turned;
 double wanted=abs(error)>.7?60.:abs(error)>.3?150.:min(260.,distance);
 c.y=a.v<wanted?-1:0;
 c.fast=a.v>wanted+50;
 t.stuck=abs(a.v)<12?t.stuck+dt:0;
 if(t.stuck>1.2){t.stuck=0;t.back=.9;}
 return c;
}
void kitShoots(){
 auto &t=s.tale;
 if(t.holdFire||s.time<t.kitShot||me().heat<3||belt().dead>0)return;
 V from=other().p;int target=-1;double best=300;
 for(int i=0;i<units;i++){
  auto &u=s.county.unit[i];if(u.absent>0||u.who!=s.active)continue;
  double d=(u.pos()-from).len();
  if(d<best&&clear(from,u.pos())){best=d;target=i;}
 }
 if(target<0)return;
 t.kitShot=s.time+.85;
 V hit=s.county.unit[target].pos();
 other().a=atan2(hit.y-from.y,hit.x-from.x);
 fxAt(from,hit,.09,-1);tone=5;
 // Kit's shots are hers: they raise the heat but not your reputation.
 auto &u=s.county.unit[target];
 u.hp=max(0,u.hp-17);
 report(s.active,max(3,me().heat>0?int(me().heat):3),me().p,target);
 if(!u.hp){s.tale.copsDown++;fxAt(u.pos(),{},.42,-2,s.active);release(u);u.absent=110;u.walking=false;}
}
void partnerTick(double dt){
 auto &kit=other();auto &t=s.tale;
 kit.car=-1;
 if(me().car>=0){
  if(!t.riding){
   double d=(kit.p-me().p).len();
   if(d<110)t.riding=true;
   else{V step=(me().p-kit.p).unit()*min(230*dt,d);if(walk(kit.p+step,me().car))kit.p=kit.p+step;else kit.p=me().p;}
  }
  if(t.riding){kit.p=me().p;kit.a=me().a;}
 }else{
  if(t.riding){
   t.riding=t.seat=false;
   for(int k=0;k<12;k++){V q=me().p+dir(k*PI/6)*38.;if(walk(q)){kit.p=q;break;}}
  }
  V d=me().p-kit.p;double range=d.len();
  if(range>620){kit.p=me().p;}
  else if(range>48){
   V step=d.unit()*min(175*dt,range-48);
   kit.a=atan2(d.y,d.x);kit.steps+=dt*14;
   if(walk(kit.p+step))kit.p=kit.p+step;
   else{
    if(walk(kit.p+V{step.x,0}))kit.p.x+=step.x;
    if(walk(kit.p+V{0,step.y}))kit.p.y+=step.y;
   }
  }
 }
 kitShoots();
}
void taleTick(double dt){
 if(!taleLive())return;
 auto &t=s.tale;
 if(s.active!=0)return;
 if(belt().dead>0||file().busted>0){
  t.seat=t.riding=false;
  if(t.step==TaleRun){t.step=TaleHoldup;s.coast.opens[TaleStation]=0;}
  return;
 }
 if(t.step==TaleStore){
  auto &guard=s.fight.people[StoreGuard];
  if(guard.hp<=0)kitBreaksFree("KIT: ...YOU DIDN'T HAVE TO DO THAT. COME ON.");
  else if(guard.hp<Bystander{}.hp)kitBreaksFree("KIT: GOOD SWING. COME ON, BEFORE HE GETS UP.");
  return;
 }
 if(t.step==TaleRun&&me().p.y>13600&&region(me().p)==taleName()){
  t.step=TaleDitch;t.car=me().car;note("THE GLADES. THE CAR HAS TO GO.",4);
 }
 if(t.step==TaleDrive||t.step==TaleHoldup){
  bool near=samePlace(me().p,stations[TaleStation].till(),260);
  if(t.step==TaleDrive&&near){t.step=TaleHoldup;note("KIT: FIRST TIME FOR EVERYTHING.",4);}
  bool robbing=trip().rob==TaleStation,killed=s.fight.people[clerk(TaleStation)].hp<=0;
  if(t.timer>0||robbing||(near&&killed)){
   if(t.timer<=0)t.timer=1.6;
   else if((t.timer-=dt)<=0){t.timer=0;policeArrive();}
  }
 }else if(t.step==TaleDitch){
  if(me().car>=0){t.car=me().car;return;}
  if(t.car<0||(me().p-s.cars[t.car].p).len()>140){
   if(t.car>=0){s.cars[t.car].p={-900,-900};s.cars[t.car].v=0;}
   t.car=-1;closed(0);t.step=TaleLieLow;
   note("THE SWAMP TAKES IT. NOBODY FOLLOWED.",5);
  }
 }
}
