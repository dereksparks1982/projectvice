// A case belongs to a suspect, not to the active camera. The only target
// shared between officers is a reported position or a confirmed sighting.
bool reporting(int n){
 for(auto &d:s.county.file)if(d.pending.witness==n)return true;
 return false;
}
bool sight(V observer,V p,double radius=310){
 return samePlace(observer,p,radius)&&clear(observer,p);
}
bool alert(int id){
 if(s.county.file[id].stars==0)return false;
 for(auto &u:s.county.unit)if(u.who==id&&u.absent<=0&&samePlace(u.pos(),s.h[id].p,475))return true;
 return false;
}
int delayAt(V p){
 if(!inland(p))return 42;
 if(p.y>6000&&p.y<9000)return 36;
 if(p.x>11000||(p.y>=3800&&p.y<6000))return 27;
 return p.y>1800&&p.y<9000?19:12;
}
void report(int id,int level,V scene,int witness=-1,int described=-2){
 auto &d=s.county.file[id];auto &h=s.h[id];
 if(d.busted>0||s.fight.heroes[id].dead>0)return;
 if(!d.stars){
  d.delay=witness<0?delayAt(scene)+(perk(Passive)?8:0):0;d.talked=false;d.cuffs=0;
 }
 if(witness>=0){
  d.delay=0;d.visible=true;d.met=true;
  auto &u=s.county.unit[witness];
  u.who=id;u.returning=false;
 }
 identify(id,described==-2?h.car:described);
 d.pending={};d.last=scene;d.unseen=0;d.stars=clamp(max(level,d.stars),1,6);
 h.heat=d.stars;
 if(d.stars>3){d.yielded=false;d.cuffs=0;d.contact=-1;}
}
void crime(int id,int severity,double radius){
 auto &h=s.h[id];auto &d=s.county.file[id];
 if(d.busted>0||s.fight.heroes[id].dead>0)return;
 d.yielded=false;d.cuffs=0;
 for(int i=0;i<units;i++){
  auto &u=s.county.unit[i];
  if(u.absent>0||(u.who>=0&&u.who!=id)||!sight(u.pos(),h.p,315))continue;
  int level=severity;
  if(d.stars&&d.grace<=0&&severity>=2)level=max(level,d.stars+1);
  report(id,level,h.p,i);d.grace=3;
  return;
 }
 // No telepathy. A civilian needs a clear view and time to reach a phone.
 if(d.pending.witness>=0&&s.fight.people[d.pending.witness].hp>0){
  d.pending.stars=max(d.pending.stars,severity);return;
 }
 double best=1e8;Call call;
 for(int i=0;i<crowd;i++){
  auto &n=s.fight.people[i];
  if(n.hp<=0||n.mode>=2||reporting(i)||!sight(n.p,h.p,radius))continue;
  bool clerk=i>=crowd-pumps;
  V phone=n.p;
  double dist=0;
  if(!clerk){
   dist=550;
   for(auto &j:crossings()){
    V q=payphone(j.p);
    if(!samePlace(n.p,q,dist)||!clear(n.p,q))continue;
    dist=(q-n.p).len();phone=q;
   }
   if(dist>=550)continue;
  }
  double score=dist+(h.p-n.p).len()*.18;
  if(score<best){call={i,severity,h.p,phone,0,13};best=score;}
 }
 if(call.witness>=0){
  d.pending=call;s.motors.driver[id].callerCar=h.car;
  if(id==s.active)say(CallIn,s.fight.people[call.witness].p);
 }
}
void handleCall(int id,double dt){
 auto &c=s.county.file[id].pending;if(c.witness<0)return;
 auto &n=s.fight.people[c.witness];
 c.limit-=dt;
 if(n.hp<=0||c.limit<=0){c={};return;}
 if(n.stun>0)return;
 V delta=c.phone-n.p;
 if(delta.len()>15){
  V next=n.p+delta.unit()*(dt*99);
  if(openAt(next,6))n.p=next;
 }else if((c.dial+=dt)>=2.4){
  report(id,c.stars,c.scene,-1,s.motors.driver[id].callerCar);air(id,Respond);
 }
}
void release(Officer &u){
 u.who=-1;u.returning=true;u.route=0;u.nextSweep=0;
}
void closed(int id){
 for(auto &u:s.county.unit)if(u.who==id)release(u);
 s.h[id].heat=0;s.county.file[id]={};
}
void arrest(int id){
 if(s.h[id].car>=0)s.motors.title[s.h[id].car].wantedUntil=0;
 auto &h=s.h[id];auto &t=s.coast.trip[id];
 if(h.car>=0)s.cars[h.car].v=0;
 h.car=-1;t.race=0;t.rob=-1;s.county.kit[id].diamonds=false;
 if(s.guest==id){s.guest=s.fare=-1;s.next=s.time+20;}
 if(s.rider==id&&s.tow==2)s.tow=3;
 closed(id);s.county.file[id].busted=2.4;
 if(id==s.active){mouse.cancel();power=0;ttl=0;view=0;}
}
bool canYield(){
 if(terrainOnly)return streetSurrenderAsked&&streetStars>=1&&streetStars<=3&&!afloat()&&
  (mounted<0||abs(parking[mounted].speed)<9);
 auto &d=file();
 return d.stars>=1&&d.stars<=3&&!afloat()&&d.visible&&d.contact>=0&&(me().car<0||abs(car().v)<9);
}
void giveUp(){
 if(!canYield()){note(file().stars>3?"SURRENDER UNAVAILABLE ABOVE THREE STARS":"WAIT FOR POLICE / STOP IN VIEW");return;}
 mouse.cancel();power=0;
 if(me().car>=0)car().v=0;
 file().yielded=true;cancelHold();note("HANDS UP   /   MOVE TO RESIST");
}
void dismissStop(int line,string text){
 V p=s.county.unit[file().contact].pos();
 if(me().car>=0)s.motors.title[me().car].wantedUntil=0;
 closed(s.active);say(line,p,3);note(text);
}
void answerCop(int key){
 auto &d=file();
 if(d.contact<0||d.stars>1||d.yielded)return;
 auto &u=s.county.unit[d.contact];
 if(!sight(u.pos(),me().p,94))return;
 int trait=u.trait;
 if(key=='1'){
  if(!d.stars){dismissStop(GoHome,"WARNING   /   MOVE ALONG");return;}
  giveUp();if(d.yielded)credit(Passive,1);return;
 }
 if(key=='2'&&!d.talked){
  constexpr int odds[]={85,36,25,10,18,65};d.talked=true;
  if(int(roll(100))<odds[trait]+(perk(Passive)?25:0)){dismissStop(GoHome,"HE LET IT SLIDE");credit(Passive,1);}
  else note("OFFICER   /   I WAS BORN AT NIGHT. NOT LAST NIGHT.");
 }else if(key=='3'){
  if(me().money<50){note("NEED $50");return;}
  if(trait==2||(trait==5&&roll(3)==0)){
   me().money-=50;dismissStop(Dirt,"GREASED PALM   /   -$50");credit(Passive,1);
  }else{
   say(Honest,u.pos(),3);report(s.active,2,me().p,d.contact);d.contact=-1;
   note("BRIBE REFUSED   /   TWO STARS");
  }
 }else if(key=='5'){
  report(s.active,d.stars+1,me().p,d.contact);d.talked=false;
  if(d.stars>1)d.contact=-1;
  note("OFFICER   /   FUNNY GUY. STEP OUT.");
 }
}
void hitUnit(int i,int damage,int id){
 auto &u=s.county.unit[i];if(u.absent>0||damage<=0)return;
 auto &d=s.county.file[id];
 int before=d.stars;
 int health=u.hp;
 u.hp=max(0,u.hp-damage);
 if(id==s.active)officerHarmed(health,u.hp);
 if(sight(u.pos(),s.h[id].p,480)){
  report(id,max(3,before+int(!u.hp||d.grace<=0)),s.h[id].p,i);
  if(before<3)air(id,Hot);
  d.grace=2;
 }else crime(id,3,330);
 if(!u.hp){fxAt(u.pos(),{},.42,-2,id);release(u);u.absent=110;u.walking=false;}
}
void assign(int id){
 auto &d=s.county.file[id];
 int needed=d.stars;
 for(auto &u:s.county.unit)if(u.who==id)needed--;
 while(needed>0){
  int best=-1;double dist=1e10;
  for(int i=0;i<units;i++){
   auto &u=s.county.unit[i];if(u.absent>0||u.who>=0)continue;
   double r=(u.pos()-d.last).len();
   if(r<dist){dist=r;best=i;}
  }
  if(best<0)break;
  auto &u=s.county.unit[best];u.who=id;u.returning=false;u.route=u.nextSweep=0;u.gun=1.1;
  needed--;
 }
}
// The county grid is wider than a doorway. Walk a local grid around
// counters and through the only shop exit, in both directions.
V shopStep(V from,V to,bool canOpen){
 constexpr int stride=16,cols=30,rows=36,N=cols*rows;
 auto point=[](int i){return V{408.+i%cols*stride,408.+i/cols*stride};};
 static const auto pass=[&]{
  array<bool,N> valid{};
  for(int i=0;i<N;i++)valid[i]=openAt(point(i),9);
  return valid;
 }();
 auto permitted=[&](int i){
  return pass[i]&&(canOpen||!s.county.shut||!wcDoor.covers(point(i),8));
 };
 int src=-1,dst=-1;
 double best=1e9,end=1e9;
 for(int i=0;i<N;i++)if(permitted(i)){
  V a=point(i)-from,b=point(i)-to;
  if(a.dot(a)<best){best=a.dot(a);src=i;}
  if(b.dot(b)<end){end=b.dot(b);dst=i;}
 }
 if(src<0||dst<0||src==dst)return to;
 array<int,N> prev{},queue{};
 int count=1;queue[0]=src;prev[src]=-1;
 for(int j=0;j<count&&!prev[dst];j++){
  int n=queue[j];
  for(int i:{n-1,n+1,n-cols,n+cols}){
   if(i<0||i>=N||abs(i%cols-n%cols)>1||prev[i]||!permitted(i))continue;
   prev[i]=n+1;queue[count++]=i;
  }
 }
 if(!prev[dst])return from;
 // Skip intermediate points only if the whole body fits along the path.
 for(int i=dst;i!=src;i=prev[i]-1){
  V d=point(i)-from;double distance=d.len();bool free=true;
  for(double t=0;t<distance;t+=1){
   V p=from+d*(t/distance);
   if(!openAt(p,7)||(!canOpen&&s.county.shut&&wcDoor.covers(p,8))){free=false;break;}
  }
  if(free)return point(i);
 }
 return point(src);
}
void towards(Officer &u,V target,double speed,double dt){
 V &p=u.walking?u.feet:u.car;
 if(samePlace(p,target,3))return;
 u.route-=dt;
 if(u.route<=0||samePlace(p,u.next,4)){
  bool direct=sight(p,target,u.walking?320:158);
  if(u.walking&&goldsmith.covers(p,105)&&(goldsmith.covers(p,8)||goldsmith.covers(target,8)))
   u.next=shopStep(p,target,washroom.covers(target)||u.returning);
  else u.next=direct?target:grid().waypoint(p,target,u.walking);
  u.route=.38;
 }
 V d=u.next-p;if(d.len()<.001)return;
 V next=p+d.unit()*min(speed*dt,d.len());
 if(u.walking&&s.county.shut&&wcDoor.covers(next,8)){
  if(washroom.covers(target)||u.returning)s.county.shut=false;
  else {u.route=0;return;}
 }
 if(openAt(next,u.walking?7:14)){
  if(!u.walking)u.angle=atan2(d.y,d.x);
  p=next;
 }else u.route=0;
}
void onBeat(int i,double dt){
 auto &u=s.county.unit[i];auto b=beats[i];
 if(u.absent>0){
  u.absent-=dt;
  if(u.absent<=0){
   if(samePlace(me().p,{b.west+90.,b.y+34.},560)){u.absent=6;return;}
   u={};u.car={b.west+90.,b.y+34.};u.trait=roll(6);
  }
  return;
 }
 if(u.who>=0)return;
 if(u.walking){
  towards(u,u.car,104,dt);
  if(samePlace(u.feet,u.car,33)){u.walking=false;u.route=0;}
  return;
 }
 V q{double(u.east?b.east:b.west),b.y+(u.east?34.:-34.)};
 if(u.returning){
  towards(u,q,166,dt);
  if(samePlace(u.car,q,30))u.returning=false;
 }else{
  V d=q-u.car;u.angle=atan2(d.y,d.x);
  V next=u.car+d.unit()*(dt*108);
  bool blocked=false;
  for(auto &h:s.h)if(samePlace(next,h.p,h.car>=0?84:48))blocked=true;
  if(!blocked&&openAt(next,14))u.car=next;
 }
 if(samePlace(q,u.car,10))u.east=!u.east;
}
void stepOut(Officer &u){
 if(u.walking)return;
 for(int j:{1,-1,2,0}){
  V p=u.car+dir(u.angle+j*PI/2)*32;
  if(openAt(p,8)){u.feet=p;u.walking=true;u.route=0;break;}
 }
}
void obstruction(int id,double dt){
 auto &d=s.county.file[id];auto &h=s.h[id];
 bool stopped=h.car>=0&&abs(s.cars[h.car].v)<4&&
  (h.p.y>=shoreY?terrain(h.p).street>0:mainlandStreet(h.p,53));
 if(!stopped){
  d.blocking=0;
  for(auto &u:s.county.unit)if(u.who==id)release(u);
  d.contact=-1;return;
 }
 for(int i=0;i<units;i++){
  auto &u=s.county.unit[i];
  if(u.absent>0||(u.who>=0&&u.who!=id)||!sight(u.pos(),h.p,222))continue;
  if(u.who!=id&&((h.p-u.car).dot(dir(u.angle))<0||abs((h.p-u.car).dot(dir(u.angle).left()))>58))continue;
  d.blocking+=dt;
  if(d.blocking<2)return;
  if(u.who<0){u.who=id;u.returning=false;if(id==s.active){say(PullOver,u.car);note("MOVE YOUR CAR   /   POLICE");}}
  if(d.blocking<5)return;
  stepOut(u);
  if(!samePlace(u.pos(),h.p,54))towards(u,h.p,89,dt);
  else if(d.contact<0){d.contact=i;if(id==s.active)say(Problem,u.pos());}
  if(d.blocking>19)report(id,1,h.p,i);
  return;
 }
 d.blocking=0;
}
