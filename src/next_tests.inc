{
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
