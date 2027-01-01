#pragma once
string regionalHint(Game &g){
 if(int drop=g.nearbyLoot();drop>=0)
  return string("F  TAKE ")+gear[g.s.fight.drops[drop].item].name;
 if(auto msg=g.shopHint();!msg.empty())return msg;
 if(g.me().car>=0&&g.service(FuelPoint))return "F GAS   B REPAIR";
 if(g.me().car<0&&!g.afloat()&&g.service(Clinic))return "F FIRST AID $10";
 int station=g.station(),k=g.pier();
 if(g.atStory())return g.s.coast.stage==4?
  (samePlace(g.me().p,cargo[5],86)?(countyBase==CountyBase::Reference?"F  DELIVER LEDGER TO CAYO VISTA UNION":"F  DELIVER LEDGER TO PARROT COVE UNION"):
   samePlace(g.me().p,cargo[4],86)?"F  GIVE LEDGER TO PRESS":"F  SELL LEDGER"):"F  INVESTIGATE FREIGHT";
 if(station>=0){
  if(g.me().car>=0)return (g.fuelPrice()?"F  GAS "+g.money(min(g.fuelPrice(),g.me().money)):"TANK FULL")+string("   B  REPAIR $35");
  if(g.trip().rob>=0)return "STAY BY TILL    F CANCEL";
  if(g.locked(station))return "EMPTY TILL   /   "+to_string(int(g.s.coast.opens[station]-g.s.time)+1)+"S";
  return g.armed()?"F  ROB GAS STATION":"Q  EQUIP GUN TO ROB";
 }
 if(g.salvage()>=0)return "F  SALVAGE";
 if(k>=0)return g.afloat()?"E  MOOR   SPACE BRAKE":string(g.tiedUp(k)>=0?"E  BOAT   ":"")+(k>=10?"F  FREE FERRY":"F  FERRY $8");
 if(g.afloat())return "BLUE DOCK TO MOOR";
 if(g.nearbyFruit()>=0)return "F  EAT COCONUT";
 if(samePlace(g.me().p,fort,84))return "F  SEARCH THE FORT";
 if(g.me().car>=0&&!g.s.coast.fuel[g.me().car])return "H  ROADSIDE GAS";
 if(g.me().car>=0&&samePlace(g.me().p,racePath[0],110))return "T  COUNTY RUN";
 return "";
}
void regionalArt(Game &g,double night){
 for(int j=0;j<pumps;j++){
  V q=stations[j].pump();if(!visible(q,210))continue;
  int x=q.x,y=q.y;
  box(x-112,y-14,224,57,0xa8a6a1,cream,3);
  for(int k:{-1,1}){
   int u=x+k*76;
   box(u-16,y-21,32,45,red);box(u-13,y-16,26,20,cream);
   b(u-7,y-10,14,6,ink);b(u-12,y+10,24,3,gold);
   box(u+15,y-9,9,26,ink);b(u+16,y-4,3,15,ice);
   if(night>.1)glow({u*1.,y*1.},64,gold,63);
  }
  box(x-52,y-1,104,20,deep);txt("GAS",x,y+9,2,gold);
  banner(g.locked(j)?"TILL EMPTY":stations[j].name,x,y+78,g.locked(j)?pink:gold,2);
 }
 for(int j=0;j<docks;j++){
  auto &a=g.s.coast.boats[j];if(!visible(a.p))continue;
  Stamp k(a.p,a.a);
  for(int i=-39;i<45;i++){
   int r=i<9?17:17-(i-9)*(i-9)/78;
   k.r(i,-r,1,r*2+1,ink);if(r>3&&i> -36)k.r(i,3-r,1,r*2-5,cream);
  }
  k.r(6,-13,9,27,blue);k.r(-18,-12,19,25,j%2?red:0x419eaa);
  k.r(-45,-7,12,14,ink);k.r(19,-4,14,8,gold);
  if(abs(a.v)>30)for(int i:{-1,1})line(a.p-k.u*39+k.v*(i*10),a.p-k.u*74+k.v*(i*22),3,ice);
 }
 if(g.trip().race){
  auto q=racePath[g.trip().race];
  if(visible(q,190))for(int j=0;j<32;j++)disk(q.x+114*cos(j*PI/16),q.y+114*sin(j*PI/16),6,j%2?white:gold);
 }
 if(g.s.coast.stage){
  int i=g.s.coast.stage-1;
  for(int j=i;j<=(i==3?5:i);j++)if(visible(cargo[j])){
   person(cargo[j],pink,PI/2,0,2);label(storyName[j],cargo[j],gold);
  }
 }
}
void climate(Game &g){
 if(!g.wet())return;
 double t=g.s.time;shade(49);
 for(int i=0;i<154;i++){
  V p{fmod(i*161+t*200,994.)-15,fmod(i*89+t*620,590.)-25};
  line(p,p+V{4,11},1,ice);
 }
 if(fmod(t,9)<.065)for(auto &pixel:buf)pixel=mix(pixel,white,88);
}
void journeyHud(Game &g){
 auto &p=g.me();auto &s=g.s;
 if(p.car>=0){
  int n=int(ceil(s.coast.fuel[p.car]));
  b(18,100,215,26,ink);txt("GAS",30,112,2,cream,-1);b(79,107,101,10,road);b(79,107,n,10,n>15?gold:red);
  txt(to_string(n),224,112,2,n>15?gold:red,1);
 }
 auto goal=g.goal();int dest=g.destination();
 bool tale=g.taleGoal().x&&!g.trip().pin.x&&!g.trip().race;
 if(goal.x){
  bool tow=s.tow==2&&s.rider==s.active;
  string name=g.trip().race?string(g.trip().raceType?"DERBY ":"RUN ")+to_string(int(ceil(g.trip().deadline-s.time)))+"S":
    g.trip().pin.x?"WAYPOINT":tale?g.taleName():dest>=0?(tow?"TOW TRUCK":places[dest]):storyName[s.coast.stage-1];
  V v=goal-p.p;
  string nav=string(v.y>60?"S":v.y< -60?"N":"")+(v.x>60?"E":v.x< -60?"W":"");
  string msg=name+"  "+nav+" "+to_string(int(v.len()/5))+"M";
  meter(msg,480-width(msg)/2-10,19,width(msg)+20,gold);
  if(!g.mouse.zoom&&!tale&&(g.trip().pin.x||(!tow&&dest>=0))&&visible(goal-g.camera+center,0))
   label(g.trip().pin.x?"PIN":"DROP",goal-g.camera+center,gold);
 }
 if(auto task=g.taleObjective();!task.empty())meter(task,480-width(task)/2-10,54,width(task)+20,cream);
 if(g.trip().rob>=0){
  b(362,90,236,14,ink);b(365,93,int(230*(1-g.trip().hold/3)),8,pink);
 }
 if(g.ttl<=0&&(s.coast.bulletin>s.time||g.wet())){
  const char* lines[]={"","WPEN   /   GAS STATION ALARM","WPEN   /   FREIGHT CASE CLOSED",
   "WPEN   /   COUNTY BOSS INDICTED","WPEN   /   STORM. FERRIES HALTED.",
   "WPEN   /   PARROT COVE UNION BUYS THE FERRY DOCK"};
  string msg=lines[s.coast.bulletin>s.time?s.coast.news:4];
  meter(msg,470-width(msg)/2,395,width(msg)+20,ice);
 }
 if((p.car>=0||g.afloat()||g.taleLive())&&!g.view&&!g.mouse.zoom){
  b(18,334,142,142,ink);b(22,338,134,134,0x155c76);
  auto dot=[&](V q,U color,int r){
   V v=(q-p.p)*.055;v=v*(63/max(63.,max(abs(v.x),abs(v.y))));
   disk(89+v.x,405+v.y,r,color);
  };
  for(int j=-32;j<=32;j++)for(int i=-32;i<=32;i++){
   V q=p.p+V{i*36.36,j*36.36};
   if(!land(q))continue;
   bool street=editedRoad(q)||(q.y>=11500?terrain(q).street>0:!inland(q)||mainlandStreet(q,79));
   b(89+2*i,405+2*j,2,2,street?road:0x679779);
  }
 for(size_t i=1;i<g.route.size();i++){
   V a=g.route[i-1],d=g.route[i]-a;
   for(double n=0;n<d.len();n+=24){
    V v=(a+d*(n/d.len())-p.p)*.055;
    if(abs(v.x)<63&&abs(v.y)<63)b(88+v.x,404+v.y,3,3,pink);
   }
  }
  for(auto q:fuelStops)if(samePlace(q,p.p,1110))dot(q,gold,4);
  for(auto &a:stations)if(samePlace(a.pump(),p.p,1110))dot(a.pump(),gold,4);
  for(auto &a:ports)if(samePlace(a.quay(),p.p,1110))dot(a.quay(),ice,4);
  for(auto &u:s.county.unit)if(u.absent<=0&&samePlace(u.pos(),p.p,1150))dot(u.pos(),u.who>=0?pink:ice,4);
  if(goal.x)dot(goal,white,5);
  dot(p.p,ink,6);dot(p.p,colors[s.active],4);
  line({89,405},V{89,405}+dir(p.a)*11,3,white);
  txt("N",89,346,1,white);
 }
}
