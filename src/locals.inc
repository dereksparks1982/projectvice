void newLocal(int i){
 auto &person=s.coast.local[i];
 person={-1,roll(100)<21?(roll(2)?Pistol:Revolver):0,int(3+roll(48))};
 if(i>=crowd-pumps){
  s.fight.people[i].p=stations[i-(crowd-pumps)].till();
  person.gun=roll(4)==0?Snub:0;
 }else if((i>=88&&i<100)||(i>=100&&i<112)){
  person.gun=0;
 }else if(i==48||i==49||(s.tale.step&&(i==StoreGuard||i==StoreClerk)))person.gun=0;
 else if(i>=50&&i%13==0)person.gun=Pistol;
}
V haunt(int i){
 if(s.tale.step&&i==StoreGuard)return guardPost;
 if(s.tale.step&&i==StoreClerk)return clerkPost;
 if(i==48||i==49)return routines[i-48][4].p+V{24,0};
 return i>=crowd-pumps?stations[i-(crowd-pumps)].till():pedestrianPos(i,s.time);
}
void agitate(int i,int who,bool direct){
 auto &n=s.fight.people[i];auto &local=s.coast.local[i];
 if(n.hp<=0)return;
 bool ready=n.mode>=2&&n.scared>0&&local.target==who;
 local.target=who;
 n.scared=direct?9:5;
 if(ready)return;
 if(local.gun&&(direct||clear(n.p,s.h[who].p))){
  n.mode=3;n.wait=.7+roll(45)*.01;
 }else {n.mode=direct&&i%5==0?2:1;n.wait=.45;}
}
bool cover(V p,V q,int car){
 V d=q-p,u=d.unit();
 for(int j=0;j<s.count;j++)if(car!=j){
  auto &a=s.cars[j];V k=dir(a.a),l=k.left(),v=p-a.p;
  if(rayBox({v.dot(k),v.dot(l)},{u.dot(k),u.dot(l)},{34,16})<d.len())return true;
 }
 return false;
}
void localTick(int i,double dt){
 auto &n=s.fight.people[i];auto &local=s.coast.local[i];V home=haunt(i);
 if(n.hp<=0){
  n.down-=dt;
  if(n.down<=0&&!samePlace(home,camera,590)&&!samePlace(n.p,camera,590)){
   n=Bystander{};newLocal(i);n.p=home;
  }
  return;
 }
 n.stun=max(0.,n.stun-dt);n.wait=max(0.,n.wait-dt);
 if(n.stun>0||reporting(i))return;
 bool clerk=i>=crowd-pumps;
 // A few local toughs at the outer stops pick fights. Everyone else
 // needs a provocation. Warnings give the player time to leave.
 if(!clerk&&i>=50&&i%13==0&&local.gun&&n.wait<=0&&n.scared<=0&&
    me().car<0&&!afloat()&&belt().dead<=0&&samePlace(n.p,me().p,147)&&clear(n.p,me().p)){
  agitate(i,s.active,true);n.wait=1.45;say(Block,n.p,2);note("YOU'RE ON OUR BLOCK. MOVE!",1.45);
 }
 V d=home-n.p;double speed=52;
 if(n.scared>0&&local.target>=0){
  int id=local.target;Hero &h=s.h[id];V rel=h.p-n.p;double range=rel.len();
  n.scared=max(0.,n.scared-dt);
  if(s.fight.heroes[id].dead>0||range>520)n.scared=0;
  if(!n.scared){n.mode=0;n.wait=3;local.target=-1;return;}
  if(n.mode==3&&local.gun){
   d=range>185?rel:range<65?rel*(-1):V{};
   if(range<=288&&n.wait<=0&&clear(n.p,h.p)&&!cover(n.p,h.p,h.car)){
    n.wait=.94+roll(42)*.01;
    V hit=h.p+rel.unit().left()*(jitter()*(7+range*.065));
    fxAt(n.p+rel.unit()*12,hit,.11,-6,id);
    if(id==s.active)tone=5;
    if(samePlace(hit,h.p,h.car>=0?20:12))hurt(id,h.car>=0?5:local.gun==Revolver?15:11);
   }
  }else if(n.mode==2&&range<154){
   d=rel;
   if(range<31&&n.wait<=0&&clear(n.p,h.p)){hurt(id,11);n.wait=.78;}
  }else d=rel*(-1);
  speed=85;
 }else if(n.wait>0)return;
 if(clerk)return;
 V q=n.p+d.unit()*min(speed*dt,d.len());
 if(walk(q))n.p=q;
 else if(n.scared>0){V aside=n.p+d.unit().left()*(speed*dt);if(walk(aside))n.p=aside;}
}
void pocketCash(){
 if(me().car>=0||afloat()||belt().dead>0||file().busted>0)return;
 int total=0;
 for(int i=0;i<32;i++){
  auto &d=s.fight.drops[i];auto &cash=s.coast.wallet[i];
  if(d.duration<=0||cash<=0||!samePlace(me().p,d.p,34)||!clear(me().p,d.p))continue;
  total+=cash;cash=0;if(!d.item)d.duration=0;
 }
 if(total){me().money+=total;note("CASH   +"+money(total),1.4);tone=3;}
}
void collect(int i){
 auto &d=s.fight.drops[i];int id=d.item;
 if(!id||me().car>=0||afloat())return;
 bag().owned|=bit(id);bag().carried|=bit(id);
 belt().reserve[id]+=gear[id].mag;
 d.item=0;if(!s.coast.wallet[i])d.duration=0;
 equip(id);note(string(gear[id].name)+"   /   PICKED UP",2);tone=3;
}
