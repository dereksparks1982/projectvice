#pragma once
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
 for(int i=0;i<s.count;i++)if(abs(s.cars[i].traffic)==2){
  auto t=s.coast.route[i].t;int sign=s.cars[i].traffic>0?1:-1;
  if(!(t>=0&&t<size(mile)&&floor(t)==t&&t-sign>=0&&t-sign<size(mile)))return false;
 }
 for(auto &c:s.earth.cell)if(c.key&&(c.level< -12||c.level>12||c.material>SurfaceMud))return false;
 for(auto &m:s.machine)if(m.spoil<0||m.spoil>1200)return false;
 for(auto &t:s.coast.trip)if(t.raceType<0||t.raceType>1||t.race<0||t.race>=int(size(ruralRacePath)))return false;
 auto &story=s.coast.street;
 if(story.car< -1||story.car>=s.count||story.phase<0||story.phase>5||story.cargo<0||story.cargo>3||
    story.amount<0||story.amount>20||story.driverHp<0||story.driverHp>60||
    story.passengerHp<0||story.passengerHp>60||story.passenger<0||story.passenger>=crowd)return false;
 for(int i=0;i<2;i++)if(s.coast.streetHeld[i]<0||s.coast.streetHeld[i]>99||
    s.coast.streetHeldKind[i]<0||s.coast.streetHeldKind[i]>3||
    (s.coast.streetHeld[i]&&s.coast.streetHeldKind[i]==0))return false;
 if(s.coast.ending<0||s.coast.ending>3)return false;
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
 auto &tale=s.tale;
 if(tale.step<TaleOff||tale.step>TaleDone||tale.car< -1||tale.car>=s.count)return false;
 for(int n:tale.style)if(n<0||n>999)return false;
 return true;
}
