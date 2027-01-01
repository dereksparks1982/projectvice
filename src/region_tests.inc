// Runs against the same Game methods used for keyboard, mouse and SDL.
 g.init();
 for(int j=0;j<pumps;j++){
  g.init();g.me().p=stations[j].till()-V{42,0};
  check(openAt(g.me().p)&&openAt(stations[j].till())&&g.station()==j,"accessible till "+to_string(j));
  action(g,'f');check(g.trip().rob<0,"unarmed interaction");
  g.equip(Pistol);action(g,'f');check(g.trip().rob==j&&g.me().heat>0,"alarm");
  run(3.15);int paid=g.me().money;
  check(g.locked(j)&&paid>=305&&paid<=450&&g.me().heat>0,"hold-up paid "+to_string(j));
  action(g,'f');check(g.trip().rob<0&&g.me().money==paid,"empty till");
  g.s.time+=181;check(!g.locked(j),"till replenished");
  g.init();g.enter();g.me().p=g.car().p=stations[j].pump();
  g.s.coast.fuel[0]=60;action(g,'f');
  check(g.s.coast.fuel[0]==100&&g.me().money==232,"pump "+to_string(j));
 }
 g.init();g.me().p=stations[0].till();g.equip(Pistol);action(g,'f');g.me().p=lanes;run(.25);
 check(!g.locked(0)&&g.trip().rob<0&&g.me().money==240,"walking away cancels robbery");
 g.init();g.enter();g.me().p=g.car().p=stations[0].pump();g.s.fight.body[0]={62,true,true,0};
 action(g,'b');check(g.s.fight.body[0].hp==145&&!g.s.fight.body[0].flat&&g.me().money==205,"service bay");
 g.init();g.enter();run(1,{0,-1});check(g.s.coast.fuel[0]<87,"distance burns fuel");
 double used=g.s.coast.fuel[0];action(g,9);action(g,9);
 check(g.s.coast.fuel[0]==used,"same tank across protagonists");
 g.s.coast.fuel[0]=0;g.car().v=0;V stalled=g.me().p;run(1,{0,-1});
 check(samePlace(stalled,g.me().p,.01),"no throttle on empty");
 g.me().money=0;action(g,'p');action(g,'0');check(g.s.coast.fuel[0]>0&&g.me().money==0&&g.trip().pin.x,"stranded bailout");
 g.init();auto &ped=g.s.fight.people[3];auto &local=g.s.coast.local[3];
 ped.p={1172,1056};local.gun=Pistol;g.witness(3,10,0);g.closed(0);
 run(1.35);check(g.belt().armour<50&&ped.mode==3,"armed pedestrian fires back");
 int cash=local.cash;g.witness(3,80,0);g.me().p=ped.p;run(.05);
 check(g.belt().weapon==Fists&&g.me().money==240+cash&&g.nearbyLoot()>=0,"auto cash leaves weapon on ground");
 action(g,'f');
 check(g.me().money==240+cash&&g.belt().weapon==Pistol&&g.nearbyLoot()<0,"cash and matching weapon");
 g.init();ped.p=g.me().p-V{18,0};local.gun=0;g.witness(3,70,0);run(.05);
 check(g.me().money==240+local.cash&&g.belt().weapon==Fists,"unarmed cash only");
 g.init();ped.p={1200,625};g.me().p={1200,850};local.gun=Pistol;g.agitate(3,0,true);
 ped.wait=0;g.localTick(3,step);check(g.belt().armour==50&&ped.wait==0,"wall blocks shot");
 g.init();g.s.fight.people[52].p=g.me().p-V{60,0};run(1.8);
 check(g.belt().armour<50,"occasional unprovoked encounter");
 for(int j=0;j<docks;j++){
  g.init();g.me().p=ports[j].quay();action(g,'e');
  check(g.afloat()&&navigable(g.me().p),"boarding at "+to_string(j));
  if(!g.afloat())continue;
  action(g,'e');check(!g.afloat()&&land(g.me().p),"disembark at "+to_string(j));
  action(g,'f');check(samePlace(g.me().p,ports[g.ferryTarget(j)].quay(),1),"ferry "+to_string(j));
 }
 g.init();g.me().p=ports[7].quay();action(g,'e');
 V boatStart=g.boat().p;g.boat().a=atan2(ports[7].berth().y-ports[7].quay().y,ports[7].berth().x-ports[7].quay().x);
 V heading=dir(g.boat().a);run(4,{0,-1});
 check((g.me().p-boatStart).dot(heading)>100&&save(g,file)&&loadSave(copy,file)&&copy.afloat(),"save underway");
 g.me().p=g.boat().p=wrecks[1];g.boat().v=0;action(g,'f');action(g,'f');
 check(g.me().money==415,"wreck paid once");
 g.init();g.me().p=ports[2].quay();g.s.time=156;action(g,'f');check(g.pier()==2,"ferry delayed by storm");
 g.s.time=197;action(g,'f');check(g.pier()==8,"ferry returns after storm");
 check(region(parrotCoveCenter)=="CAYO VISTA"&&land(parrotCoveCenter)&&openAt(cargo[5]),
  "Cayo Vista is a traversable story destination");
 for(int ending:{1,2,3}){
  g.init();action(g,'p');action(g,'5');
  for(int n=0;n<3;n++){g.me().p=cargo[n];check(openAt(g.me().p),"story point");action(g,'f');}
  check(g.s.coast.stage==4,"recover ledger");
  g.me().p=cargo[ending+2];action(g,'f');
  int expected=ending==1?1140:ending==2?720:890;
  check(g.s.coast.ending==ending&&g.me().money==expected,"story ending "+to_string(ending));
 }
 g.init();g.enter();g.car().p=g.me().p=racePath[0];action(g,'t');
 for(int j=1;j<int(size(racePath));j++){g.car().p=g.me().p=racePath[j];g.journeyTick(step);}
 check(!g.trip().race&&g.me().money==590,"time trial finish");
 g.init();g.enter();g.car().p=g.me().p=ruralRacePath[0];g.raceAction();
 check(g.trip().race==1&&g.trip().raceType==1,"Cypress derby starts");
 for(int j=1;j<int(size(ruralRacePath));j++){
  g.car().p=g.me().p=ruralRacePath[j];g.journeyTick(step);
 }
 check(!g.trip().race&&g.me().money==590,"Cypress derby finishes");
 g.init();g.enter();g.car().p=g.me().p=racePath[0];action(g,'t');g.s.time+=106;g.journeyTick(step);
 check(!g.trip().race&&g.me().money==240,"time trial lost");
 g.init();action(g,'m');scroll(1);point(0x401,1,{344,254});point(0x402,1,{344,254});
 check(g.mapScale==1&&!g.view&&g.trip().pin.x>0&&g.belt().shots==0,"pin without firing");
 g.init();g.s.coast.fuel[1]=3.5;g.s.coast.opens[3]=136;g.s.coast.stage=3;
 g.s.coast.finds=15;g.s.coast.wallet[1]=8;g.s.fight.drops[1]={lanes,21,Pistol};
 check(save(g,file)&&loadSave(copy,file)&&copy.s.coast.fuel[1]==3.5&&copy.locked(3)&&copy.s.coast.stage==3&&
  copy.s.coast.finds==15&&copy.s.coast.wallet[1]==8,"persistent regional progress");
 fs::remove(file+".bak");fs::remove(file);fs::remove(tmp);
 g.init();
 int turns=0,mobile=0,total=0;bool bounded=true;
 double mileage[fleet]{};
 for(int frame=0;frame<90*60;frame++)for(int j=0;j<g.s.count;j++){
  auto &a=g.s.cars[j];if(!a.traffic)continue;
  V old=a.p;double ang=a.a;g.trafficTick(j,step);
  double moved=(old-a.p).len();mileage[j]+=moved;
  if(!land(a.p,14)||moved>5){
   if(bounded)cout<<"Traffic boundary: "<<j<<" @ "<<a.p.x<<"/"<<a.p.y<<" moved "<<moved<<endl;
   bounded=false;
  }
  if(abs(sin(ang-a.a))>.001)turns++;
 }
 for(int j=0;j<g.s.count;j++)if(g.s.cars[j].traffic){
  total++;if(mileage[j]>1800)mobile++;
 }
 cout<<"Traffic: "<<mobile<<" of "<<total<<" drivers covered 1800+ units. "<<g.s.count<<" vehicles."<<endl;
 check(bounded&&turns>150&&mobile>=total*.85,"continuous traffic stays on land and turns");
 // Each test uses player acceleration, steering, collisions and moving
 // traffic. Stop on reaching the next island instead of driving off a pier.
 auto leg=[&](V from,double angle,double distance,string name){
  g.init();g.enter();g.me().p=g.car().p=from;g.car().a=angle;
  for(int f=0;f<2700&&(g.me().p-from).dot(dir(angle))<distance;f++)g.update({0,-1},step);
  double made=(g.me().p-from).dot(dir(angle));
  cout<<name<<" "<<int(made)<<" / "<<int(distance)<<endl;
  check(made>=distance&&g.s.coast.fuel[0]<87&&land(g.me().p),name);
 };
 leg({1566,5150},PI/2,4100,"Cypress to Spoonbill");
 leg({2090,9954},0,3100,"Spoonbill to Port Lucero");
 leg({7326,4700},PI/2,4910,"Grand Palm via Nettle to Port Lucero");
 leg({7394,9350},-PI/2,4660,"Port Lucero back north");
 leg({2030,4194},0,4120,"Tank Farm cut-through");
 leg({13086,2250},PI/2,1850,"Coral to Kestrel");
 g.init();g.s.count=1;auto &car=g.s.cars[0];car={{100,926},PI,144,white,0,-1};
 for(int j=0;j<135;j++)g.trafficTick(0,step);
 check(car.p.x>215&&abs(car.p.y-994)<1&&cos(car.a)>.98,"west edge U-turn without wrap");
