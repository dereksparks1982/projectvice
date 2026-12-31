Driver& driver(){return s.motors.driver[s.active];}
const Model& model(int i){return rangeBook[s.motors.title[i].model];}
void seedCars(){
 for(int j:{0,1}){
  auto &n=s.fight.people[48+j];n.p=routines[j][4].p+V{24,0};s.coast.local[48+j].gun=0;
 }
 for(int i=0;i<s.count;i++){
  auto &a=s.cars[i];auto &title=s.motors.title[i];
  title.serial=19760+i;
  unsigned n=(s.seed+73*i)*2654435761u;n^=n>>16;
  bool money=a.p.y<590||a.p.x>8000;
  bool port=a.p.y>3000||a.p.x>5500;
  int z=n%100;
  int kind=z==99?9:z<(money?32:4)?4:z<(money?50:10)?8:z<56?(port?3:7):z<70?2:z<82?6:z<90?5:1;
  if(i>6&&(n>>10)%3==0){
   if(a.p.y>=12000&&a.p.y<18000&&a.p.x>=11000)kind=array{18,19,20,23}[(n>>12)%4];
   else if(port)kind=array{15,16,21,22}[(n>>12)%4];
   else kind=15+(n>>11)%9;
  }
  if(i>=158&&i<164)kind=15+(i-158);
  title.model=i==0?0:i==1||i==2?1:a.type==Dozer?24:a.type==Excavator?25:a.type==PoliceBike?12:a.type==CivilBike?int(array{10,11,13,14}[(n>>8)%4]):kind;
  if(s.fight.body[i].flat)title.tyre[0]={0,1};
 }
 constexpr int ruralModels[]={3,16,15,6};
 for(int i=0;i<s.count;i++){
  if(s.cars[i].traffic&&ruralTownAt(s.cars[i].p))
   s.motors.title[i].model=ruralModels[i%int(size(ruralModels))];
  for(int j=0;j<int(size(ruralCars));j++)
   if(samePlace(s.cars[i].p,ruralCars[j],1))s.motors.title[i].model=ruralModels[j];
 }
 for(int i:{0,1})s.motors.driver[i].known=s.h[i].car;
}
bool lockedCar(int i){return !machine(s.cars[i].type)&&model(i).price>=800&&!s.county.arcade&&!perk(Mid)&&driver().sales<3&&!masterKeys;}
void puncture(int i,double x,double y){
 auto &a=s.motors.title[i];int k=bike(s.cars[i].type)?int(x<0):int(x<0)*2+int(y>0);
 a.tyre[k].loss=min(6.,a.tyre[k].loss+.65);
 if(me().car==i)note("TYRE PUNCTURE   /   B AT PUMP");
}
double grip(int i){
 double low=32;
 for(auto &t:s.motors.title[i].tyre)low=min(low,t.psi);
 return .34+.66*low/32;
}
void rubberTick(double dt){
 for(int i=0;i<s.count;i++)if(s.cars[i].p.x>=0)for(auto &t:s.motors.title[i].tyre)if(t.loss>0){
  t.psi=max(0.,t.psi-dt*t.loss*(1.+abs(s.cars[i].v)/450));
  if(!t.psi)s.fight.body[i].flat=true;
 }
}
void identify(int id,int carId){
 s.motors.driver[id].known=carId;
 if(carId>=0)s.motors.title[carId].wantedUntil=s.time+240;
}
void observeSwap(int id){
 auto &h=s.h[id];auto &d=s.county.file[id];
 for(int i=0;i<units;i++){
  auto &u=s.county.unit[i];
  if(u.absent>0||(u.who>=0&&u.who!=id)||!sight(u.pos(),h.p,320))continue;
  if(d.stars){report(id,d.stars,h.p,i);return;}
 }
}
bool recognised(int id,V observer,double radius){
 auto &h=s.h[id];int k=s.motors.driver[id].known;
 bool match=h.car==k||(h.car>=0&&s.motors.title[h.car].wantedUntil>s.time);
 return sight(observer,h.p,match?radius:65);
}
void spotHotCar(int id){
 auto &h=s.h[id];
 if(h.car<0||s.county.file[id].stars||s.motors.title[h.car].wantedUntil<=s.time)return;
 for(int j=0;j<units;j++){
  auto &u=s.county.unit[j];
  if(u.who<0&&u.absent<=0&&sight(u.pos(),h.p,213)){
   report(id,1,h.p,j);if(id==s.active)note("PLATE MATCH   /   PULL OVER");return;
  }
 }
}
bool invincible=false,masterKeys=false;
int deskCar=-1;
V nearestService(int type){
 V q=type==Dealer?lot:type==Chop?yard:pads[0];
 auto consider=[&](V p){if((me().p-p).len()<(me().p-q).len())q=p;};
 if(type==Helipad)for(auto p:pads)consider(p);
 for(auto &a:world.objects)if(a.type==type)consider(a.p);
 return q;
}
bool nearService(int type){return samePlace(me().p,nearestService(type),120);}
void desk(){
 if(afloat()||file().yielded)return;
 mouse.cancel();view=9;deskCar=me().car>=0?me().car:nearest();
}
int offer(int i){return max(12,model(i).price*s.fight.body[i].hp/360)+(driver().contact[1]?25:0);}
void trade(int key){
 if(key=='l'){view=12;page=0;return;}
 if(key=='g'){view=11;return;}
 if(key==27||key=='k'){view=0;return;}
 if(key=='m'||key=='h'||key=='d'){
  trip().pin=nearestService(key=='m'?Chop:key=='d'?Dealer:Helipad);
  view=0;note("WAYPOINT SET");return;
 }
 if(file().stars||file().pending.witness>=0){view=0;note("LOSE THE HEAT FIRST");return;}
 if(key>='5'&&key<='7'&&me().car<0&&nearService(Helipad)){
  flight={key-'4',0,0,me().p};view=0;return;
 }
 if(key=='9'&&driver().contact[0]){
  int pick=-1;
  for(int j=2;j<s.count;j++){
   auto &a=s.cars[j];
   if(bayFor(j)<0&&a.owner<0&&!a.stolen&&!a.traffic&&s.fight.body[j].hp>0&&(pick<0||model(j).price>model(pick).price))pick=j;
  }
  view=0;
  if(pick<0){note("NO LEADS RIGHT NOW");return;}
  trip().pin=s.cars[pick].p;note(string("VERA   /   ")+model(pick).name+"   /   PIN SET");return;
 }
 if(key=='8'&&me().car<0){
  int &last=driver().garage;
  for(int j=0;j<s.count;j++){
   last=(last+1)%s.count;
   if(s.cars[last].owner==s.active){trip().pin=bayFor(last)<0?s.cars[last].p:homeBay();view=0;note(string("LOCATED   /   ")+model(last).name);return;}
  }
 }
 int i=deskCar;
 if(key=='4'&&me().car<0&&nearService(Dealer)){
  i=-1;
  for(int j=2;j<s.count;j++){
   auto &a=s.cars[j];
   if(bayFor(j)<0&&!a.stolen&&a.owner<0&&!occupied(j)&&!a.traffic&&s.fight.body[j].hp==145&&
    !samePlace(other().p,a.p,150)&&asking(j)<=me().money&&(i<0||asking(j)<asking(i)))i=j;
  }
  if(i<0){view=0;note("NO AFFORDABLE STOCK");return;}
  deskCar=i;trip().pin=s.cars[i].p;view=0;note(string("CLASSIFIED   /   ")+model(i).name+"   "+money(asking(i)));return;
 }
 if(i<2||i>=s.count)return;
 auto &a=s.cars[i];auto &t=s.motors.title[i];
 bool resale=key=='s'&&a.owner==s.active&&me().car==i&&nearService(Dealer);
 if((a.owner>=0&&!resale)||a.traffic||abs(a.v)>8||s.fight.body[i].hp<=0||s.fight.body[i].burn>0)return;
 if(key=='1'&&!a.stolen&&me().car<0){
  if(me().money<asking(i)){view=0;note("NOT ENOUGH CASH");return;}
  me().money-=asking(i);a.owner=s.active;view=0;note("SALE COMPLETE   /   KEYS AND TITLE");return;
 }
 if(!resale&&(!a.stolen||me().car!=i||!nearService(Chop)))return;
 if(key=='2'){
  int price=model(i).price/3;
  if(me().money<price){view=0;note("NOT ENOUGH CASH");return;}
  me().money-=price;a.owner=s.active;a.stolen=false;t.wantedUntil=0;view=0;note("NEW PAPERS   /   REGISTERED");return;
 }
 if(key!='3'&&!resale)return;
 // Retire the sold identity. Reuse its slot for a different car at a distant kerb.
 for(auto &j:crossings()){
  V q=j.p+V{174,-86};
  if(!space(q,i,PI)||samePlace(q,me().p,750)||samePlace(q,other().p,580))continue;
  int value=resale?collector(i):offer(i);
  enter();if(me().car>=0)return;
  me().money+=value;if(!resale)driver().sales++;
  a={q,PI,0,U(roll(2)?mint:paper)};s.coast.route[i]={};t={};t.serial=s.motors.seq++;t.model=1+roll(9);
  s.fight.body[i]={};s.coast.fuel[i]=40+roll(55);
  view=0;note(!resale&&driver().sales==3?"THREE SALES   /   KEY PRESS EARNED":"SOLD   /   +"+money(value));return;
 }
 view=0;note("YARD FULL");
}
