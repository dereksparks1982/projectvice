{
 g.init();
 check(g.streetSpawn(),"street carrier can spawn");
 int carrier=g.s.coast.street.car;
 constexpr int models[]={-1,20,3,6};
 check(carrier>=2&&g.s.coast.street.phase==1&&g.s.coast.street.amount>=3&&
       g.s.coast.street.cargo>=1&&g.s.coast.street.cargo<=3&&
       g.s.motors.title[carrier].model==models[g.s.coast.street.cargo],
       "ambient carrier variety keeps hidden cargo with its vehicle");
 if(carrier>=0){
  auto &a=g.s.cars[carrier];
  g.me().p=a.p-dir(a.a)*55;g.camera=g.me().p;
  check(g.streetGuard(carrier)&&g.s.coast.street.phase==2&&a.v>=205,"hijack attempt makes carrier flee");
  int hp=g.belt().hp;g.s.coast.street.shotAt=g.s.time;g.me().p=a.p+dir(a.a)*120;
  g.streetTick(step);check(g.s.coast.street.shotAt>g.s.time&&g.belt().hp<=hp,"armed passenger fires from carrier");
  g.streetMotorHit(carrier,24,0,200,0);
  check(g.s.coast.street.driverHp==0&&g.s.coast.street.phase==3&&!a.traffic,"driver can be shot");
  for(int i=0;i<360&&g.s.coast.street.phase==3;i++)g.streetPreTick(step);
  check(g.s.coast.street.phase==4&&abs(a.v)<1,"driverless carrier rolls to a stop");
  g.s.coast.street.passengerHp=0;g.s.coast.street.passengerOut=false;
  g.me().car=-1;g.me().p=a.p-dir(a.a)*47;
  int packs=g.s.coast.street.amount,cash=g.me().money,kind=g.s.coast.street.cargo;
  check(g.streetBootCar()==carrier&&g.streetAction()&&g.s.coast.streetHeld[0]==packs&&g.s.coast.street.taken,
        "boot keeps cargo after confrontation");
  g.me().p=yard;int price=kind==1?85:kind==2?65:55;
  check(g.streetAction()&&g.s.coast.streetHeld[0]==0&&g.me().money==cash+packs*price,
        "street cargo can be fenced for cash");
 }
}
