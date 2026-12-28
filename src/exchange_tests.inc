{
 g.init();g.enter();
 g.motorHit(0,g.car().p+V{21,16},6,0);
 auto &w=g.s.motors.title[0].tyre;
 check(w[1].loss>0&&w[1].psi==32&&!g.s.fight.body[0].flat,"puncture retains pressure");
 g.rubberTick(10);check(w[1].psi>20&&w[1].psi<32&&w[0].psi==32&&g.grip(0)>.75,"independent slow leak");
 check(save(g,file)&&loadSave(copy,file)&&copy.s.motors.title[0].tyre[1].psi==w[1].psi,"leak persists");
 g.rubberTick(50);check(w[1].psi==0&&g.s.fight.body[0].flat,"rim");
 g.me().p=g.car().p=stations[0].pump();g.repair();g.rubberTick(4);
 check(w[1].psi==32&&!w[1].loss,"patch stops leak");
 g.init();g.enter();g.report(0,2,g.me().p,0);
 auto &cop=g.s.county.unit[0];cop.car={1000,994};
 g.me().car=1;g.me().p={1190,994};
 check(!g.recognised(0,cop.car,330),"unseen switch loses distant observer");
 g.observeSwap(0);check(g.recognised(0,cop.car,330)&&g.driver().known==1,"observed switch linked");
 g.closed(0);g.me().car=0;g.spotHotCar(0);check(g.file().stars==1,"return to hot car");
 g.closed(0);g.s.time+=241;g.spotHotCar(0);check(!g.file().stars,"plate expires");
 g.init();g.me().p=g.s.cars[2].p;action(g,'k');action(g,'1');g.enter();
 check(g.me().car==2&&g.car().owner==0&&!g.car().stolen&&g.me().money==55&&!g.file().stars,"legitimate sale");
 g.init();g.s.motors.title[4].model=8;g.me().p=g.s.cars[4].p;g.enter();check(g.me().car<0,"premium gated");
 for(int i:{2,3,6}){
  g.me().p=g.s.cars[i].p;g.enter();check(g.me().car==i,"enter for sale");
  if(g.me().car!=i)break;
  g.closed(0);g.me().p=g.car().p=yard;g.desk();g.trade('3');check(g.me().car<0&&!g.s.cars[i].stolen,"retired vehicle");
 }
 check(g.driver().sales==3&&!g.lockedCar(4),"earn key press");
 g.me().p=g.s.cars[4].p;g.enter();g.closed(0);
 if(g.me().car==4){g.car().p=g.me().p=yard;g.me().money=500;g.desk();g.trade('2');}
 check(g.s.cars[4].owner==0&&!g.s.cars[4].stolen,"register at front");
 for(int id:{0,1}){
  g.init();g.s.active=1-id;bool visited[5]={};int cash=g.other().money;
  for(int j=0;j<60*230;j++){
   g.background(id,step);auto &h=g.other();
   if(h.breakTime>0)visited[h.errand]=true;
  }
  check(all_of(begin(visited),end(visited),[](bool v){return v;})&&g.other().money>=cash,"full background routine "+to_string(id));
  cash=g.other().money;g.hurt(id,300);check(g.other().money==cash,"offscreen cash protected");
  g.init();g.me().p=routines[id][4].p;action(g,'o');action(g,27);check(g.me().money==240,"free to leave venue");
  action(g,'o');action(g,'1');run(2.5);check(g.driver().contact[id]&&g.me().money==(id?225:200),"opt-in venue");
  if(!id){g.desk();g.trade('9');check(g.trip().pin.x>0,"car lead");}
  else check(g.offer(2)==185*145/360+25,"contact premium");
 }
 g.init();g.s.time=60;g.other().breakTime=15;g.inviteTick();action(g,'n');
 check(g.s.motors.inviting<0&&!g.driver().opinion&&g.me().money==240,"decline free");
 g.s.time+=110;g.inviteTick();action(g,'j');check(g.s.motors.accepted,"offer again");
 g.me().p=g.other().p;run(4.2);
 check(g.me().money==285&&g.driver().opinion==2&&!g.s.motors.accepted,"lookout together");
 check(save(g,file)&&loadSave(copy,file)&&copy.driver().opinion==2,"opinion persists");
 g.init();g.startEdit();g.mouse.at=center;g.paint(false);g.editKey('u');check(g.draft.empty(),"undo");
 g.editKey('r');world.path=file+".layer";g.editKey(13);Canvas readBack;
 check(readBack.read(world.path)&&readBack.objects.size()==1,"external world file");
 g.startEdit();g.paint(true);g.editKey(27);check(world.objects.size()==1,"cancel draft");
 fs::remove(world.path);world={};
 for(int i:{5,6,7}){
  g.init();g.me().p=pads[0];action(g,'k');action(g,'0'+i);g.update({0,-1},step);
  check(g.flight.kind==i-4&&g.me().p.x>pads[0].x,"fly");
  g.landFlight();check(!g.flight.kind,"land");
 }
 for(int id:{0,1}){
  g.init();g.s.active=id;g.me().p=g.s.cars[2].p;g.enter();g.closed(id);
  g.s.coast.fuel[2]=37;g.s.fight.body[2].hp=111;
  g.s.motors.title[2].wantedUntil=54;g.puncture(2,20,-16);g.rubberTick(8);
  double psi=g.s.motors.title[2].tyre[0].psi;
  int cash=g.me().money;
  action(g,'u');action(g,'g');check(g.bayFor(2)==id&&g.me().car<0&&g.me().money==cash,"free garage");
  check(save(g,file)&&loadSave(copy,file)&&copy.bayFor(2)==id,"garage survives reload");
  copy.rubberTick(9);
  copy.me().p=copy.homeBay();action(copy,'u');action(copy,'1');
  check(copy.me().car==2&&copy.bayFor(2)<0&&copy.s.coast.fuel[2]==37&&copy.s.fight.body[2].hp==111&&
    copy.s.motors.title[2].tyre[0].psi==psi&&copy.s.motors.title[2].wantedUntil==54&&copy.s.cars[2].stolen,"collect same car at apartment");
  copy.enter();copy.me().p=copy.homeBay();copy.belt().hp=27;action(copy,'u');action(copy,'r');
  check(copy.belt().hp==100&&copy.me().money==cash,"apartment rest");
 }
 g.init();for(int i=2;i<11;i++){
  g.me().car=i;g.me().p=g.s.cars[i].p;g.storeRide();
 }
 check(g.bayFor(2)==0&&g.bayFor(9)==0&&g.bayFor(10)<0&&g.me().car==10,"garage never overwrites");
 g.init();g.driver().contact[0]=true;g.other().p=g.s.fight.people[48].p;
 g.witness(48,4,0);check(g.driver().opinion==-3&&!g.driver().contact[0],"witnessed betrayal changes trust");
 g.endInvite();g.s.time+=500;check(g.driver().opinion==-3,"trust does not decay");
 g.init();g.startEdit();g.mouse.at={65,80+3*23};g.paint(false);
 check(g.brush==Paving&&g.draft.empty(),"click palette");
 world={};world.path=file+".builder";g.init();g.startEdit();g.camera=g.me().p;g.mouse.at=center;g.editMode=EditLine;
 g.paint(false);g.mouse.at=center+V{96,0};g.paint(false);
 check(g.draft.size()==4&&g.history.size()==1,"line tool places one undoable stroke");
 g.editKey('u');check(g.draft.empty(),"line undo");g.editKey('r');check(g.draft.size()==4,"line redo");
 g.editMode=EditSelect;g.mouse.at=center;g.paint(false);check(g.selected>=0,"select object");
 double oldx=g.draft[g.selected].p.x;g.editKey(1073741903);
 check(g.draft[g.selected].p.x==oldx+32,"nudge selection");
 g.mouse.at=center+V{160,0};g.editKey('d');check(g.draft.size()==5&&g.selected==4,"duplicate selection");
 g.editKey('x');check(g.draft.size()==4&&g.selected<0,"delete selection");
 g.editLayer=0;g.editKey('h');check(!(g.editVisible&1)&&g.propAt(g.draft[0].p)<0,"hidden layer locked");g.editKey('a');
 g.editKey('s');check(g.view==8&&world.objects.size()==4&&fs::exists(world.path),"save draft without closing");
 g.editKey('v');check(!g.view&&g.editPlay&&world.objects.size()==4,"playtest draft");
 g.startEdit();check(g.view==8&&!g.editPlay&&g.draft.size()==4,"return from playtest");g.editKey(27);
 fs::remove(world.path);world={};
 fs::remove(file+".bak");fs::remove(file);fs::remove(tmp);
}
