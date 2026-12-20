#pragma once
// Keep legacy slot layouts separate. The baton was appended after the
// previous 43 IDs, so every old selection and ammunition count is stable.
Belt upgradeBelt(const Loadout<43> &o){
 Belt v;
 v.weapon=o.weapon;v.hp=o.hp;v.armour=o.armour;v.shots=o.shots;
 copy_n(o.rounds,43,v.rounds);copy_n(o.reserve,43,v.reserve);
 v.cooldown=o.cooldown;v.reload=o.reload;v.swing=o.swing;v.flinch=o.flinch;
 v.kickback=o.kickback;v.hit=o.hit;v.dead=o.dead;v.evade=o.evade;v.heavy=o.heavy;
 return v;
}
template<class Legacy> bool migrate(ifstream &f,State &out,int version,U sum){
 Legacy a{};
 size_t bytes=version==1?offsetof(Legacy,fight):version==2?offsetof(Legacy,coast):offsetof(Legacy,county);
 f.read(reinterpret_cast<char*>(&a),bytes);
 if(!f||fingerprint(a,bytes)!=sum||a.count!=(version==3?158:54)||a.active<0||a.active>1)return false;
 Game g;auto &b=g.s;
 copy_n(a.h,2,b.h);copy_n(a.cars,a.count,b.cars);
 b.active=a.active;b.time=a.time;b.count=a.count;
 b.tow=a.tow;b.rider=a.rider;b.start=a.start;b.fare=a.fare;b.guest=a.guest;
 b.rides=a.rides;b.next=a.next;b.seed=a.seed;b.bell=a.bell;b.towAccel=a.towAccel;
 b.mystery=a.mystery;b.caller=a.caller;b.ringAt=a.ringAt;b.rumor=a.rumor;
 auto &v=b.fight;auto &o=a.fight;
 for(int i:{0,1})v.heroes[i]=upgradeBelt(o.heroes[i]);
 copy_n(o.people,size(o.people),v.people);copy_n(o.body,size(o.body),v.body);
 copy_n(o.effects,128,v.effects);copy_n(o.drops,32,v.drops);
 v.nextFx=o.nextFx;v.nextDrop=o.nextDrop;v.seed=o.seed;
 if(version==1)for(int i=0;i<50;i++)v.people[i].p=pedestrianPos(i,b.time);
 if(version==3)b.coast=a.coast;
 else{g.populate();b.coast.squall=b.time+155;}
 // A previous alley is now occupied by the shop. Preserve ownership and
 // place obstructed vehicles and their occupants together at the kerb.
 for(int i=0;i<b.count;i++){
  auto &car=b.cars[i];
  if(!goldsmith.covers(car.p,26))continue;
  for(int y:{875,1045,405,235})for(int x=455;x<835;x+=72){
   V p{double(x),double(y)};
   if(!goldsmith.covers(car.p,26)||!g.space(p,i,0))continue;
   car.p=p;car.a=car.v=0;
   for(auto &hero:b.h)if(hero.car==i)hero.p=p;
  }
 }
 for(auto &hero:b.h)if(hero.car<0&&goldsmith.covers(hero.p,10)&&!openAt(hero.p)){
  for(int x=642;x<820;x+=16)if(g.walk({double(x),850})){hero.p={double(x),850};break;}
 }
 g.openCounty(true);g.seedCars();out=b;return true;
}
bool validCounty(const State &s){
 bool parked[fleet]{};
 for(auto &d:s.motors.driver)for(int slot:d.bays)if(slot){
  if(slot<1||slot>s.count||slot>fleet)return false;
  int i=slot-1;
  if(parked[i]||s.h[0].car==i||s.h[1].car==i||
     s.cars[i].traffic||s.cars[i].p.x>=0)return false;
  parked[i]=true;
 }
 if(s.motors.inviting< -1||s.motors.inviting>1)return false;
 for(auto &t:s.motors.title){
  if(t.model<0||t.model>=int(size(rangeBook)))return false;
  for(auto &v:t.tyre)if(!(v.psi>=0&&v.psi<=32&&v.loss>=0&&v.loss<=6))return false;
 }
 for(auto d:s.motors.driver)if(d.callerCar< -1||d.callerCar>=s.count||d.known< -1||d.known>=s.count||d.garage<0||d.garage>=s.count)return false;
 for(auto &u:s.county.unit)if(u.who< -1||u.who>1||u.trait<0||u.trait>=6)return false;
 for(int id:{0,1}){
  auto &d=s.county.file[id];auto &k=s.county.kit[id];
  if(d.stars<0||d.stars>6||d.stars!=s.h[id].heat||d.contact< -1||d.contact>=units)return false;
  if(d.pending.witness< -1||d.pending.witness>=crowd||d.pending.stars<0||d.pending.stars>6)return false;
  if(k.coat<0||k.coat>=4||k.bank<0||!(k.carried&bit(Fists))||(k.carried&~k.owned))return false;
  int w=s.fight.heroes[id].weapon;
  if(w<0||w>=Arms||!(k.carried&bit(w)))return false;
 }
 return true;
}
