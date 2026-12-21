{
 g.init();
 check(g.streetSpawn(),"street carrier can spawn");
 int carrier=g.s.coast.street.car;
 check(carrier>=2&&g.s.coast.street.phase==1&&g.s.coast.street.amount>=3&&
       g.s.motors.title[carrier].model==20,"lowrider has persistent hidden cargo");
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
  int packs=g.s.coast.street.amount,cash=g.me().money;
  check(g.streetBootCar()==carrier&&g.streetAction()&&g.s.coast.streetHeld[0]==packs&&g.s.coast.street.taken,
        "boot keeps cocaine after confrontation");
  g.me().p=yard;check(g.streetAction()&&g.s.coast.streetHeld[0]==0&&g.me().money==cash+packs*85,
        "street cargo can be fenced for cash");
 }
}
