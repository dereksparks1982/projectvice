Trip& trip(){return s.coast.trip[s.active];}
bool afloat(){return trip().boat>=0;}
Boat& boat(){return s.coast.boats[trip().boat];}
bool wet()const{return s.time>=s.coast.squall&&s.time<s.coast.squall+38;}
bool armed(){auto group=gear[belt().weapon].group;return group>=Pistols&&group<=Heavy;}
int pier(){
 if(me().car>=0)return -1;
 for(int i=0;i<docks;i++)if(samePlace(me().p,afloat()?ports[i].berth():ports[i].quay(),afloat()?132:83))return i;
 return -1;
}
int tiedUp(int k){
 for(int j=0;j<docks;j++)if(j!=s.coast.trip[0].boat&&j!=s.coast.trip[1].boat&&samePlace(s.coast.boats[j].p,ports[k].berth(),130))return j;
 return -1;
}
bool board(){
 if(worldWiped)return afloat();
 int k=pier();
 if(afloat()){
  if(k<0){note("MOOR AT A BLUE DOCK");return true;}
  if(abs(boat().v)>48){note("BRAKE FIRST   /   SPACE");return true;}
  auto p=ports[k].quay();
  for(int j:{0,38,-38,73,-73}){
   V q=p+V{0,double(j)};
   if(walk(q)){
    boat().v=0;trip().boat=-1;me().p=q;tone=2;return true;
   }
  }
  note("PIER BLOCKED");return true;
 }
 if(k<0)return false;
 int id=tiedUp(k);
 if(id<0){note("NO BOAT   /   F FOR FERRY");return true;}
 trip().boat=id;boat().owner=s.active;me().p=boat().p;me().a=boat().a;tone=2;
 note("WASD   /   SPACE BRAKE   /   E AT BLUE DOCK");return true;
}
void sail(Controls c,double dt){
 auto &a=boat();
 if(c.fast)a.v*=pow(.002,dt);
 else if(c.y)a.v=clamp(a.v-c.y*189*dt,-104.,wet()?235.:343.);
 else a.v*=pow(.35,dt);
 a.a+=c.x*2.17*dt*(a.v<0?-1:1);
 V q=a.p+dir(a.a)*(dt*a.v);
 if(navigable(q))a.p=q;
 else a.v*=-.18;
 me().p=a.p;me().a=a.a;
}
int ferryTarget(int k){
 constexpr int to[]={1,0,8,2,9,6,5,9,2,4,7,9,1,1,1,1};
 return to[k];
}
void ferry(int k){
 if(me().heat>0){note("FERRY   /   LOSE THE PATROL FIRST");return;}
 if(wet()){note("SQUALL   /   FERRY RESUMES IN "+to_string(int(s.coast.squall+39-s.time))+"S");return;}
 int price=k>=10?0:8;
 if(me().money<price){note("FERRY COSTS $8");return;}
 V q=ports[ferryTarget(k)].quay();
 if(!walk(q)){note("FERRY SLIP BLOCKED");return;}
 me().money-=price;me().p=q;camera=focus();note("FERRY   /   "+region(q));
}
int station(){
 if(afloat())return -1;
 for(int i=0;i<pumps;i++){
  V p=me().car<0?stations[i].till():stations[i].pump();
  if(samePlace(p,me().p,me().car<0?72:105))return i;
 }return -1;
}
int closestPump(){
 int k=0;
 for(int i=1;i<pumps;i++)if((stations[i].pump()-me().p).len()<(stations[k].pump()-me().p).len())k=i;
 return k;
}
V nearestFuel(){
 V best=stations[closestPump()].pump();
 auto test=[&](V p){if((p-me().p).len()<(best-me().p).len())best=p;};
 for(auto q:fuelStops)test(q);
 for(auto &a:world.objects)if(a.type==FuelPoint)test(a.p);
 return best;
}
void roadside(){
 bool empty=me().car>=0&&s.coast.fuel[me().car]<=0;
 if(empty){
  int cost=min(12,me().money);
  me().money-=cost;s.coast.fuel[me().car]=28;
  note("ROAD SERVICE   /   RESERVE GAS   -"+money(cost));
 }
 trip().pin=nearestFuel();
 if(!empty)note("NEAREST GAS   /   PIN SET");
}
void repair(){
 if(me().car<0||(station()<0&&!service(FuelPoint)))return;
 auto &body=s.fight.body[me().car];
 if(abs(car().v)>12){note("STOP AT THE PUMP FIRST");return;}
 if(body.hp==145&&grip(me().car)==1&&!body.flat&&!body.glass){note("NO REPAIRS NEEDED");return;}
 if(body.hp<=0||body.burn>0){note("GET CLEAR OF THE FIRE");return;}
 if(me().money<35){note("REPAIR COSTS $35");return;}
 for(auto &tyre:s.motors.title[me().car].tyre)tyre={};
 body={};me().money-=35;note("REPAIRED   /   -$35");tone=3;
}
int fuelPrice(){return int(ceil(max(0.,100.-s.coast.fuel[me().car])/5));}
int clerk(int i){return crowd-pumps+i;}
bool locked(int i){return s.time<s.coast.opens[i];}
void cancelHold(){trip().rob=-1;trip().hold=0;}
void news(int id){s.coast.news=id;s.coast.bulletin=s.time+9;}
void stationAction(int i){
 if(me().car>=0){
  if(abs(car().v)>12){note("STOP NEXT TO THE PUMP");return;}
  int price=min(me().money,fuelPrice());
  if(!price){note(fuelPrice()?"NO CASH   /   H IF STRANDED":"TANK FULL");return;}
  auto &fuel=s.coast.fuel[me().car];fuel=min(100.,fuel+5*price);me().money-=price;
  note(string(stations[i].name)+"   /   GAS -"+money(price));tone=3;return;
 }
 if(trip().rob==i){cancelHold();note("YOU BACKED OUT");return;}
 if(locked(i)){note("TILL EMPTY   /   PUMPS STILL OPEN");return;}
 if(!armed()){note("ON FOOT WITH A GUN   /   F TO ROB");return;}
 trip().rob=i;trip().hold=3;
 int id=clerk(i);
 agitate(id,s.active,true);
 report(s.active,2,me().p);air(s.active,Alarm);
 note(s.coast.local[id].gun?"CLERK HAS A GUN!":"ALARM   /   STAY CLOSE TO THE TILL",2);
 tone=3;
}
void robberyTick(double dt){
 int i=trip().rob;if(i<0)return;
 if(station()!=i||me().car>=0||me().heat<=0||belt().dead>0||!armed()||locked(i)){
  cancelHold();note("HOLDUP INTERRUPTED");return;
 }
 trip().hold-=dt;
 if(trip().hold>0)return;
 int take=65+roll(146);if(perk(Mid))take=take*3/2;me().money+=take;
 s.tale.loot+=take;if(i==TaleStation&&s.tale.step)s.tale.facts|=StationTaken;credit(Mid,2);
 s.coast.opens[i]=s.time+180;cancelHold();news(1);
 note("REGISTER   +"+money(take)+"   /   LOSE THE PATROL");tone=3;
}
int salvage(){
 if(afloat())for(int i=0;i<int(size(wrecks));i++)
  if(!(s.coast.finds&(1u<<i))&&samePlace(me().p,wrecks[i],105))return i;
 return -1;
}
bool atStory(){
 int stage=s.coast.stage;
 return stage>0&&stage<=4&&!afloat()&&me().car<0&&
 (samePlace(me().p,cargo[stage-1],86)||(stage==4&&
  (samePlace(me().p,cargo[4],86)||samePlace(me().p,cargo[5],86))));
}
void dispatch(){
 view=0;
 if(s.coast.ending){
  const char* ending[]={"","CASA LUNA OWNS THE WATERFRONT","COUNTY BOSS INDICTED   /   FRONT PAGE",
   countyBase==CountyBase::Reference?"CAYO VISTA UNION KEEPS THE LEDGER OFF THE BOOKS":
    "PARROT COVE UNION KEEPS THE LEDGER OFF THE BOOKS"};
  note(ending[s.coast.ending]);return;
 }
 if(!s.coast.stage)s.coast.stage=1;
 trip().pin={};
 const char* tips[]={"","A TRUCK VANISHED. CHECK TANK FARM ON FOOT.",
  "ASK THE FISHERMAN ON NETTLE KEY.","TAKE A BOAT EAST TO RADIO CAY. CHECK THE MAST.",
  countyBase==CountyBase::Reference?"SELL TO CASA LUNA, TELL THE GAZETTE OR TAKE IT TO CAYO VISTA. M FOR MAP.":
   "SELL TO CASA LUNA, TELL THE GAZETTE OR TAKE IT TO PARROT COVE. M FOR MAP."};
 note(tips[s.coast.stage],6);
}
void investigate(){
 auto &c=s.coast;
 if(c.stage==4){
  bool press=samePlace(me().p,cargo[4],86);
  bool unionHall=samePlace(me().p,cargo[5],86);
  if(unionHall){me().money+=650;c.ending=3;news(5);
   note(countyBase==CountyBase::Reference?"CAYO VISTA UNION BUYS THE LEDGER   /   +$650":
    "PARROT COVE UNION BUYS THE LEDGER   /   +$650",7);}
  else if(press){me().money+=480;c.ending=2;news(3);note("GAZETTE EXPOSES COUNTY BOSS   /   +$480",7);}
  else{me().money+=900;c.ending=1;report(s.active,2,me().p);news(2);
   note("CASA LUNA PAYS $900. THE SHERIFF KNOWS.",7);}
  c.stage=0;
 }else{
  c.stage++;
  if(c.stage==2)note("MANIFEST   /   NETTLE PIER. ASK FOR MARA.",6);
  if(c.stage==3)note("MARA   /   BOAT EAST TO RADIO CAY. FIND THE LOG.",7);
  if(c.stage==4)note("SIGNED LEDGER   /   SELL AT LUNA OR GO TO PRESS.",7);
 }
 trip().pin={};tone=3;
}
void raceAction(){
 if(cityLive){streetRaceAction();return;}
 if(trip().race){trip().race=0;note("RUN CANCELLED");return;}
 if(me().car<0){note("BRING A CAR TO CYPRESS COUNTY");return;}
 trip().raceType=ruralTownAt(me().p)?1:0;
 const V *path=trip().raceType?ruralRacePath:racePath;
 if(!samePlace(me().p,path[0],110)){trip().pin=path[0];note("RACE START PINNED   /   PRESS T THERE");return;}
 trip().race=1;trip().pin={};trip().deadline=s.time+105;
 note(trip().raceType?"CYPRESS DERBY   /   BEAT 105 SECONDS":"COUNTY RUN   /   BEAT 105 SECONDS");tone=3;
}
bool regionalAction(){
 if(customService())return true;
 int i=station(),k=pier(),j=salvage();
 if(atStory()){investigate();return true;}
 if(i>=0){stationAction(i);return true;}
 if(j>=0){s.coast.finds|=1u<<j;me().money+=175;note("WRECK SALVAGE   /   +$175");return true;}
 if(!afloat()&&k>=0){ferry(k);return true;}
 if(afloat()){note("F AT WRECK   /   E AT A DOCK");return true;}
 if(me().car<0&&samePlace(me().p,fort,84)){
  if(!(s.coast.finds&32)){s.coast.finds|=32;me().money+=440;note("FORT PAY CHEST   /   +$440");}
  else note("JUST AN OLD RECEIPT FOR RUM.");
  return true;
 }
 return false;
}
void journeyTick(double dt){
 if(s.time>=s.coast.squall+38)s.coast.squall+=260+roll(140);
 if(s.time>=s.coast.squall&&s.time-dt<s.coast.squall)news(4);
 robberyTick(dt);
 auto &a=trip();
 if(a.pin.x&&samePlace(me().p,a.pin,82))a.pin={};
 if(a.race){
  const V *path=a.raceType?ruralRacePath:racePath;
  int routeLength=a.raceType?size(ruralRacePath):size(racePath);
  if(s.time>a.deadline||me().car<0){a.race=0;note("COUNTY RUN ENDED");}
  else if(samePlace(me().p,path[a.race],139)){
   if(++a.race==routeLength){a.race=0;me().money+=350;note(a.raceType?"CYPRESS DERBY   +$350":"COUNTY RUN   +$350");}
   else note("CHECKPOINT   /   "+to_string(a.race-1)+" OF 5",1);
   tone=3;
  }
 }
}
V goal(){
 if(trip().race)return (trip().raceType?ruralRacePath:racePath)[trip().race];
 if(trip().pin.x)return trip().pin;
 if(V t=taleGoal();t.x)return t;
 if(destination()>=0)return s.tow==2&&s.rider==s.active?towPos():targets[destination()];
 if(s.coast.stage)return cargo[s.coast.stage-1];
 return {};
}
