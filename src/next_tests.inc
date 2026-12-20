{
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
 fs::remove(world.path);fs::remove(tmp);world={};
}
