// Shared actions for Ray and Kit. Only Ray has the department cover.
int rack=0,power=0;
bool quietVoices=false;
Utterance speech;
double banter=9;
int answer=-1,listener=-1;
KitBag& bag(){return s.county.kit[s.active];}
Dossier& file(){return s.county.file[s.active];}
bool carrying(int w){return (bag().carried&bit(w))!=0;}
bool owned(int w){return (bag().owned&bit(w))!=0;}
void say(int line,V source,int priority=2,bool radio=false){
 if(!radio&&!samePlace(me().p,source,365))return;
 if(speech.left>0&&speech.priority>priority)return;
 speech={line,priority,source,radio,clamp(strlen(dialogue[line])*.067+1.,2.3,5.5),speech.serial+1};
}
void air(int id,int line){
 if(id==s.active)say(line,me().p,3,true);
}
void ambient(double dt){
 speech.left=max(0.,speech.left-dt);
 banter-=dt;
 if(banter>0||speech.left>0||file().stars||belt().dead>0||file().busted>0)return;
 banter=5;
 if(answer>=0){
  auto &n=s.fight.people[listener];
  if(n.hp>0&&n.scared<=0&&samePlace(n.p,me().p,320))say(answer,n.p,1);
  answer=listener=-1;banter=19+roll(14);return;
 }
 int a=-1,b=-1;
 for(int i=0;i<crowd;i++){
  auto &n=s.fight.people[i];
  if(n.hp<=0||n.scared>0||!samePlace(n.p,me().p,288)||!clear(n.p,me().p))continue;
  if(a<0){a=i;continue;}
  if(samePlace(n.p,s.fight.people[a].p,250)&&clear(n.p,s.fight.people[a].p)){b=i;break;}
 }
 if(a<0)return;
 if(b<0){say(Cafe+a%8,s.fight.people[a].p,1);banter=24;return;}
 int line=FreeParking+roll(3)*2;
 say(line,s.fight.people[a].p,1);listener=b;answer=line+1;banter=speech.left+.18;
 s.fight.people[a].wait=s.fight.people[b].wait=banter+3;
}
void intro(){
 note(s.county.arcade?"SANDBOX   /   ALL ARMS":"UNDERCOVER   /   RAY   /   PISTOL AND BATON",4);
 if(!s.county.arcade)air(0,Handler);
}
void openCounty(bool legacy){
 auto &c=s.county;
 s.cars[0].color=marlinBlue;s.cars[0].type=Marlin;
 for(int i=2;i<s.count;i++){
  auto &a=s.cars[i];if(a.traffic||a.stolen||a.owner>=0||occupied(i))continue;
  if(i==3||i%11==0){a.type=CivilBike;a.color=0xe48147;}
  if(i==6||i%17==0){a.type=PoliceBike;a.color=white;}
 }
 for(int i=0;i<units;i++){
  auto [west,east,y,motor]=beats[i];auto &u=c.unit[i];
  u.car={west+90.,y+34.};u.next=u.car;u.trait=(s.seed+i*5)%6;
 }
 for(int id:{0,1}){
  auto &k=c.kit[id];
  if(legacy)k.owned=k.carried=allArms;
  else if(id)k.owned=k.carried=bit(Fists)|bit(Bat)|bit(Revolver);
  if(s.h[id].heat>0)report(id,2,s.h[id].p);
 }
 c.arcade=legacy;
}
bool atBoot(){
 if(me().car>=0||afloat())return false;
 auto &a=s.cars[s.active];
 return s.fight.body[s.active].hp>0&&samePlace(me().p,a.p-dir(a.a)*49,57);
}
void cabinet(int kind){
 if(kind==1&&!atBoot()){note("STAND BEHIND YOUR OWN CAR");return;}
 mouse.cancel();rack=kind;view=6;hover=belt().weapon;category=gear[hover].group;
}
int priceOf(int id){return 35+int(gear[id].group)*28+(id%4)*5;}
string slotLabel(int id){
 if(!owned(id))return rack==2?money(priceOf(id)):"LOCKED";
 if(rack)return carrying(id)?"CARRY":"BOOT";
 if(!carrying(id))return "BOOT";
 return gear[id].mag?to_string(belt().rounds[id])+"/"+to_string(belt().reserve[id]):"---";
}
void selectSlot(int id){
 if(!rack){if(carrying(id))equip(id);return;}
 if(id==Fists)return;
 if(rack==2){
  if(owned(id))return;
  int cost=priceOf(id);
  if(me().money<cost){view=0;note("NOT ENOUGH CASH");return;}
  me().money-=cost;bag().owned|=bit(id);bag().carried|=bit(id);
  equip(id);say(Sale,me().p);note(string(gear[id].name)+"   -"+money(cost));return;
 }
 if(!owned(id))return;
 bag().carried^=bit(id);
 if(!carrying(belt().weapon)){belt().weapon=Fists;belt().reload=0;}
 tone=2;
}
void wardrobe(){
 if(!atBoot()){note("CHANGE AT THE BOOT OF YOUR CAR");return;}
 bag().coat=(bag().coat+1)%4;note(coats[bag().coat]);
}
void bank(bool deposit){
 int amount=min(100,deposit?me().money:bag().bank);
 if(!deposit)amount=-amount;
 me().money-=amount;bag().bank+=amount;
 note("SAVINGS   "+money(bag().bank)+"   /   CASH "+money(me().money));
 view=0;
}
void recoverCar(){
 view=0;
 int id=s.active;auto &a=s.cars[id];
 if(bayFor(id)>=0){trip().pin=homeBay();note("IN YOUR GARAGE   /   U AT HOME");return;}
 if(occupied(id)||file().stars||afloat()||!inland(me().p)){note("NEED A CLEAR KERB AND NO HEAT");return;}
 for(int j=0;j<24;j++){
  V q=me().p+dir(j*PI/12)*105;
  if(!space(q,id,0)||samePlace(q,other().p,65))continue;
  a.p=q;a.a=a.v=0;
  if(!s.fight.body[id].hp){s.fight.body[id]=Metal{};for(auto &t:s.motors.title[id].tyre)t={};s.coast.fuel[id]=35;}
  note("MOTOR POOL   /   YOUR CAR IS HERE");return;
 }
 note("NO SPACE   /   TRY THE NEXT CORNER");
}
void ability(int p){
 if(power==p){power=0;return;}
 if(bag().adrenaline<10||file().yielded){note("NEED ADRENALINE");return;}
 power=p;tone=2;
}
void powerTick(double dt){
 if(belt().dead>0||file().yielded||file().busted>0)power=0;
 auto &energy=bag().adrenaline;
 energy=clamp(energy+dt*(power?-12.:3.),0.,100.);
 if(energy==0)power=0;
}
