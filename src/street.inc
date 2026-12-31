// Street Stories: unscripted carrier traffic. No marker is placed on the map.
static constexpr int StreetPassenger=46;
unsigned streetRoll(unsigned limit){
 auto &n=s.coast.street.random;n=n*1664525u+1013904223u;return (n>>8)%limit;
}
void streetResetPassenger(){
 auto &story=s.coast.street;int id=story.passenger;
 if(id<0||id>=crowd)return;
 auto &n=s.fight.people[id];n=Bystander{};newLocal(id);n.p=haunt(id);
}
void streetResolve(){
 auto &story=s.coast.street;
 streetResetPassenger();
 double next=s.time+75+streetRoll(91);
 story={};story.passenger=StreetPassenger;story.nextAt=next;
}
void streetInit(){
 auto &story=s.coast.street;story={};story.passenger=StreetPassenger;story.random=s.seed^0x57ee77u;
 story.nextAt=22+streetRoll(24);
}
bool streetSpawn(){
 auto &story=s.coast.street;
 if(story.phase||story.car>=0)return false;
 int pick=-1;double best=1e9;
 for(int i=2;i<s.count;i++){
  auto &a=s.cars[i];
  if(abs(a.traffic)!=1||occupied(i)||a.owner>=0||a.stolen||a.type==2||bike(a.type)||machine(a.type)||s.fight.body[i].hp<=0)continue;
  double d=min((a.p-s.h[0].p).len(),(a.p-s.h[1].p).len());
  if(d<520||d>4200)continue;
  double score=abs(d-1500)+streetRoll(80);
  if(score<best){best=score;pick=i;}
 }
 if(pick<0){story.nextAt=s.time+12;return false;}
 story.car=pick;story.phase=1;story.cargo=1+streetRoll(3);story.amount=3+streetRoll(4);
 story.driverHp=60;story.passengerHp=60;story.passenger=StreetPassenger;
 story.deadline=s.time+105+streetRoll(50);story.shotAt=s.time;story.passengerOut=false;story.taken=false;
 auto &a=s.cars[pick];
 constexpr int models[]={20,3,6};
 constexpr U colors[]={0x9155a7,0x8c7555,0xc1955a};
 a.color=colors[story.cargo-1];
 s.motors.title[pick].model=models[story.cargo-1];
 auto &n=s.fight.people[StreetPassenger];n=Bystander{};n.p={-800,-800};
 s.coast.local[StreetPassenger]={-1,Pistol,0};
 return true;
}
bool streetGuard(int carId){
 auto &story=s.coast.street;
 if(story.car!=carId||story.phase<=0||story.phase>=3||story.driverHp<=0)return false;
 story.phase=2;story.deadline=max(story.deadline,s.time+75.);
 auto &a=s.cars[carId];a.v=max(abs(a.v),205.);
 note("THEY SPOTTED YOU   /   THEY'RE RUNNING",2.4);tone=4;
 return true;
}
void streetSpillPassenger(){
 auto &story=s.coast.street;
 if(story.passengerOut||story.passengerHp<=0||story.car<0||story.car>=s.count)return;
 auto &a=s.cars[story.car];auto &n=s.fight.people[story.passenger];
 V side=dir(a.a).left();
 for(int k:{1,-1,2,-2}){
  V q=a.p+side*(31.*k)+dir(a.a)*(-6.);
  if(!walk(q,story.car))continue;
  n=Bystander{};n.p=q;n.hp=story.passengerHp;
  s.coast.local[story.passenger]={s.active,Pistol,0};story.passengerOut=true;
  agitate(story.passenger,s.active,true);n.wait=.2;return;
 }
}
void streetMotorHit(int carId,double x,double y,int dmg,int who){
 auto &story=s.coast.street;
 if(story.car!=carId||story.phase<=0||story.phase>=5||who<0||who>1)return;
 if(story.phase==1){story.phase=2;story.deadline=max(story.deadline,s.time+75.);}
 // Front-quarter hits can reach the driver; broadside cabin hits can reach the passenger.
 if(story.driverHp>0&&x>15&&abs(y)<13){
  story.driverHp=max(0,story.driverHp-max(5,dmg/2));
  if(!story.driverHp){
   story.phase=3;auto &a=s.cars[carId];a.traffic=0;a.v=max(72.,abs(a.v));story.drift=5;
   if(who==s.active)note("DRIVER HIT   /   CAR IS STILL ROLLING",3);
  }
 }else if(story.passengerHp>0&&abs(y)>11&&abs(x)<22){
  story.passengerHp=max(0,story.passengerHp-max(4,dmg/2));
  if(!story.passengerHp&&who==s.active)note("PASSENGER DOWN",2);
 }
}
void streetPreTick(double dt){
 auto &story=s.coast.street;
 if(!story.phase){if(s.time>=story.nextAt)streetSpawn();return;}
 if(story.car<0||story.car>=s.count){streetResolve();return;}
 auto &a=s.cars[story.car];auto &body=s.fight.body[story.car];
 if(body.hp<=0){a.traffic=0;a.v=0;story.driverHp=0;story.phase=4;streetSpillPassenger();return;}
 if(story.phase==2&&story.driverHp>0)a.v=max(abs(a.v),min(245.,double(model(story.car).top)*.86));
 if(story.phase==3){
  story.drift=max(0.,story.drift-dt);
  V old=a.p,q=a.p+dir(a.a)*(a.v*dt);
  if(story.drift>0&&abs(a.v)>5&&space(q,story.car,a.a)){
   a.p=q;a.v*=pow(.47,dt);s.motors.title[story.car].travel+=(q-old).len();
  }else{
   if(!space(q,story.car,a.a)&&abs(a.v)>40)body.hp=max(0,body.hp-28);
   a.v=0;story.phase=4;streetSpillPassenger();
  }
 }
 if((story.phase==1||story.phase==2)&&s.time>story.deadline&&
    min((a.p-s.h[0].p).len(),(a.p-s.h[1].p).len())>850)streetResolve();
}
void streetTick(double){
 auto &story=s.coast.street;
 if(!story.phase||story.car<0||story.car>=s.count)return;
 auto &a=s.cars[story.car];
 if(story.passengerOut)story.passengerHp=max(0,s.fight.people[story.passenger].hp);
 if(story.phase==2&&story.passengerHp>0&&!story.passengerOut&&s.time>=story.shotAt){
  V from=a.p+dir(a.a).left()*11;V rel=me().p-from;double range=rel.len();
  if(range>70&&range<365&&clear(from,me().p)&&belt().dead<=0){
   story.shotAt=s.time+.82+streetRoll(48)*.01;
   V hit=me().p+rel.unit().left()*(jitter()*(8+range*.045));
   fxAt(from,hit,.11,-6,s.active);tone=5;
   if(samePlace(hit,me().p,me().car>=0?22:12))hurt(s.active,me().car>=0?6:12);
  }
 }
 if((story.phase==4||story.phase==5)&&story.passengerHp>0&&!story.passengerOut)streetSpillPassenger();
 if(story.phase==5&&s.time>story.deadline&&min((a.p-s.h[0].p).len(),(a.p-s.h[1].p).len())>700)streetResolve();
}
int streetBootCar(){
 auto &story=s.coast.street;
 if(me().car>=0||afloat()||story.car<0||story.car>=s.count||story.taken||story.amount<=0)return -1;
 auto &a=s.cars[story.car];
 if(abs(a.v)>11)return -1;
 V boot=a.p-dir(a.a)*47;
 return samePlace(me().p,boot,58)&&clear(me().p,boot)?story.car:-1;
}
bool streetAction(){
 auto &story=s.coast.street;
 if(me().car<0&&s.coast.streetHeld[s.active]>0&&nearService(Chop)&&samePlace(me().p,nearestService(Chop),135)){
  int packs=s.coast.streetHeld[s.active],kind=s.coast.streetHeldKind[s.active];
  constexpr int prices[]={0,85,65,55};
  constexpr const char* names[]={"","PACKS","FARM GOODS","LIQUOR CASES"};
  int each=kind==1&&driver().contact[1]?105:prices[kind];
  s.coast.streetHeld[s.active]=0;me().money+=packs*each;
  s.coast.streetHeldKind[s.active]=0;
  note("FENCE   /   "+to_string(packs)+" "+names[kind]+"   +"+money(packs*each),3);tone=3;return true;
 }
 int id=streetBootCar();if(id<0)return false;
 if(s.coast.streetHeld[s.active]&&s.coast.streetHeldKind[s.active]!=story.cargo){
  note("FENCE YOUR CURRENT LOAD FIRST");return true;
 }
 int packs=story.amount;story.amount=0;story.taken=true;story.phase=5;story.deadline=s.time+18;
 s.coast.streetHeldKind[s.active]=story.cargo;
 s.coast.streetHeld[s.active]+=packs;
 constexpr const char* names[]={"","COCAINE","FARM GOODS","BOOTLEG LIQUOR"};
 note(string(names[story.cargo])+"   /   "+to_string(packs)+" LOAD TAKEN",3.5);tone=3;
 return true;
}
