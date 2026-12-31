{
 g.init();
 int dozer=-1,excavator=-1;
 for(int i=0;i<g.s.count;i++){if(g.s.cars[i].type==Dozer)dozer=i;if(g.s.cars[i].type==Excavator)excavator=i;}
 check(dozer>=0&&excavator>=0,"Everglades machinery spawned");
 V dirtTest{};
 for(int y=12160;y<18800&&!dirtTest.x;y+=64)for(int x=960;x<9600;x+=64){
  V q{double(x),double(y)};
  if(baseSurface(q)!=SurfaceHard&&openAt(q,48)){dirtTest=q;break;}
 }
 check(dirtTest.x>0,"soft Everglades work site");
 double fresh=groundGrip(g.s.earth,dirtTest,false);
 for(int i=0;i<24;i++)earthTrack(g.s.earth,dirtTest,.8,false);
 check(groundGrip(g.s.earth,dirtTest,false)<fresh,"repeated passes reduce soft-ground grip");
 int dug=earthDig(g.s.earth,dirtTest,58,2,32);auto dugCell=earthCell(g.s.earth,dirtTest);
 check(dug>0&&dugCell&&dugCell->level<0,"excavation lowers persistent ground");
 int beforeFill=dugCell?dugCell->level:0,filled=earthFill(g.s.earth,dirtTest,16);
 dugCell=earthCell(g.s.earth,dirtTest);
 check(filled>0&&dugCell&&dugCell->level>beforeFill,"spoil fills excavated ground");
 if(excavator>=0){
  g.me().car=excavator;g.me().p=g.s.cars[excavator].p=dirtTest;g.camera=dirtTest;g.mouse.at=center;
  g.machineryAction();check(g.s.machine[excavator].spoil>0,"excavator loads bucket");
  int load=g.s.machine[excavator].spoil;g.machineryPointer(true,true);
  check(g.s.machine[excavator].spoil<load,"excavator dumps bucket");
  Event secondary{};secondary.type=0x401;secondary.scan=4;secondary.key=int(center.x);
  int y=int(center.y);memcpy(secondary.tail,&y,4);pointerEvent(g,secondary);
  load=g.s.machine[excavator].spoil;
  check(load>0&&!g.mouse.brake,"first side button operates machinery without braking");
  secondary.scan=5;pointerEvent(g,secondary);
  check(load>0&&g.s.machine[excavator].spoil<load&&!g.mouse.drive,"side button retains machinery dump");
 }
 if(dozer>=0){
  g.me().car=dozer;g.me().p=g.s.cars[dozer].p;g.camera=g.me().p;g.machineryAction();
  check(g.s.machine[dozer].tool,"dozer blade lowers");
  int before=g.s.machine[dozer].spoil;g.machineryWork(dozer,48);
  check(g.s.machine[dozer].spoil>=before,"dozer collects spoil");
 }

 g.init();action(g,'k');action(g,'l');auto offers=g.adverts();
 check(g.view==12&&offers.size()>7&&g.asking(offers[0])<=g.asking(offers.back()),"classified prices");
 action(g,'d');action(g,'1');check(samePlace(g.trip().pin,g.s.cars[offers[7]].p,1),"classified pin");
 g.init();g.me().p=g.s.cars[2].p;g.desk();g.trade('1');g.enter();
 unsigned plate=g.s.motors.title[2].serial;
 g.me().p=g.car().p=lot;g.desk();g.trade('s');
 check(g.me().car<0&&g.me().money>55&&g.s.motors.title[2].serial!=plate&&g.driver().sales==0,"legitimate resale retires plate");
 g.init();
 for(int i=0;i<g.s.count;i++)if(abs(g.s.cars[i].traffic)==2){
  g.trafficTick(i,step);check(g.s.motors.title[i].travel>0,"highway odometer");
 }

 for(auto link:highway){
  bool free=true;double distance=(link.a-link.b).len();
  for(double t=0;t<distance;t+=9)if(!openAt(link.a+(link.b-link.a)*(t/distance),20))free=false;
  check(free,"highway open "+to_string(int(link.a.x))+" "+to_string(int(link.a.y)));
 }
 for(int way:{1,-1})for(unsigned i=1;i<size(mile);i++){
  g.init();g.enter();V a=mile[i-1],b=mile[i];if(way<0)swap(a,b);
  auto &car=g.car();car.p=g.me().p=a;car.a=atan2(b.y-a.y,b.x-a.x);
  for(int n=0;n<1700&&!samePlace(car.p,b,18);n++)g.drive(g.me(),{0,-1},step);
  check(samePlace(car.p,b,18),"drive highway segment "+to_string(i)+" dir "+to_string(way));
 }
 for(unsigned i=1;i<size(creek);i++){
  bool free=true;
  for(int n=0;n<100;n++)if(!navigable(creek[i-1]+(creek[i]-creek[i-1])*(n/100.)))free=false;
  check(free,"navigable Everglades channel");
 }
 for(auto p:fuelStops)check(openAt(p),"southern fuel access "+to_string(int(p.x)));
 g.init();action(g,'m');action(g,'e');check(g.trip().pin.x==ports[13].quay().x,"pin Glades");

 g.init();g.startEdit();for(char k:string("/fuel"))g.editKey(k);g.editKey(13);
 check(g.brush==FuelPoint&&!g.typing,"palette filter");
 g.editKey('o');g.editKey('=');g.mouse.at=center;g.camera=g.me().p;g.paint(false);
 world.path=file+".layer";g.editKey(13);
 Canvas layer;check(layer.read(world.path)&&layer.objects.size()==1&&layer.objects[0].owner==1&&layer.objects[0].price==6,"service properties saved");
 g.enter();g.s.coast.fuel[0]=70;action(g,'f');
 check(g.s.coast.fuel[0]==100&&g.me().money==235,"custom station");
 g.init();world.objects={{Clinic,g.me().p}};g.belt().hp=50;action(g,'f');
 check(g.belt().hp==100&&g.me().money==230,"custom clinic");
 fs::remove(world.path);fs::remove(file+".bak");fs::remove(file);fs::remove(tmp);world={};
}
