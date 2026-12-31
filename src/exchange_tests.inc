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
 check(g.me().money==285&&!g.s.motors.accepted&&g.driver().opinion==0,"lookout together without relationship score");
 check(save(g,file)&&loadSave(copy,file)&&copy.me().money==285,"lookout earnings persist");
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
 g.witness(48,4,0);check(g.driver().opinion==0&&!g.driver().contact[0],"harming a contact removes their benefit without scoring the partnership");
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

 applyTerrain({});g.init();world.path=file+".terrain";g.startEdit();
 g.camera={8000,27000};g.mouse.at=center;V terrainPoint=g.spot();
 check(!land(terrainPoint),"terrain test starts over sea");
 g.brush=LandPaint;g.brushRadius=1;g.paint(false);
 check(land(terrainPoint)&&g.draft.size()==5,"land brush changes navigable terrain");
 g.editKey('u');check(!land(terrainPoint)&&g.draft.empty(),"terrain brush undo restores water");
 g.editKey('r');check(land(terrainPoint)&&g.draft.size()==5,"terrain brush redo restores land");
 g.brush=Palm;g.brushRadius=0;g.paint(false);
 check(land(terrainPoint)&&g.draft.size()==6,"decoration preserves terrain underneath");
 g.brush=Grass;g.paint(false);
 check(g.draft.size()==7&&g.propAt(terrainPoint)>=0,"ground paint preserves nature at the same location");
 g.brush=RoadPaint;g.paint(false);
 check(!editedRoad(terrainPoint)&&!g.pendingWater.empty(),"road warns before covering decoration");
 g.editKey('n');check(!editedRoad(terrainPoint),"road warning can be cancelled");
 g.brush=LandPaint;g.paint(true);
 check(land(terrainPoint)&&!g.pendingWater.empty(),"erasing land warns before stranding decoration");
 g.editKey('n');
 g.editKey('s');Canvas terrainFile;
 check(terrainFile.read(world.path)&&terrainFile.objects.size()==7&&land(terrainPoint),"terrain and decoration survive save and load");
 string importPath=file+".import";
 check(world.write({{WaterPaint,{6000,27024},0,5}},importPath)&&g.importDraft(importPath)&&
  terrainOverride({6000,27024})==0&&terrainOverride(terrainPoint)<0,"import replaces draft with exported terrain");
 g.editKey('u');check(land(terrainPoint)&&g.draft.size()==7,"import can be undone");
 {ofstream invalid(importPath);invalid<<"PEN3 1\n999 0 0 0 5\n";}
 check(!g.importDraft(importPath)&&land(terrainPoint)&&g.draft.size()==7,"invalid import preserves draft");
 {ofstream legacy(importPath);legacy<<"PEN3 1\n"<<LandPaint<<" 4016 27024 0 5\n";}
 check(g.importDraft(importPath)&&land({4016,27024}),"PEN3 shoreline maps remain compatible");
 g.editKey('u');check(land(terrainPoint)&&g.draft.size()==7,"undo restores draft after legacy import");
 {ofstream invalid(importPath);invalid<<"PEN3 1\n"<<RoadPaint<<" 4016 27024 0 5\n";}
 check(!g.importDraft(importPath)&&land(terrainPoint),"older map format rejects newer road type");
 fs::remove(importPath);
 g.brush=WaterPaint;g.paint(false);
 check(land(terrainPoint)&&!g.pendingWater.empty(),"water warns before flooding decoration");
 g.editKey('y');check(!land(terrainPoint),"confirmed water brush removes land");
 g.editKey('v');check(!land(terrainPoint),"playtest uses unsaved terrain");
 g.startEdit();g.editKey(27);check(land(terrainPoint),"discard restores saved shoreline after playtest");
 fs::remove(world.path);world={};applyTerrain({});

 g.init();g.startEdit();g.brush=LandPaint;g.editMode=EditPolygon;
 g.editPolygon={{4016,27024},{4112,27024},{4112,27120},{4016,27120}};
 g.editKey(13);check(land({4048,27056})&&!land({4208,27056}),"polygon fills only its interior");
 g.editKey('u');check(!land({4048,27056}),"polygon is a single undo operation");
 for(vector<V> poly:{
   vector<V>{{4016,27024},{4176,27024},{4176,27184},{4016,27184}},
   vector<V>{{4016,27024},{4176,27024},{4176,27088},{4080,27088},{4080,27184},{4016,27184}},
   vector<V>{{4016,27024},{4176,27184},{4016,27184},{4176,27024}}
  }){
  for(int reverseOrder=0;reverseOrder<2;reverseOrder++){
   if(reverseOrder)reverse(poly.begin(),poly.end());
   g.editPolygon=poly;unordered_set<int> actual,expected;
   for(auto p:g.polygonCells())actual.insert(terrainKey(p));
   for(int y=27024;y<=27184;y+=32)for(int x=4016;x<=4176;x+=32){
    V p{double(x),double(y)};bool inside=false;
    for(size_t i=0,j=poly.size()-1;i<poly.size();j=i++){
     V a=poly[i],b=poly[j];
     if((a.y>p.y)!=(b.y>p.y)&&p.x<(b.x-a.x)*(p.y-a.y)/(b.y-a.y)+a.x)inside=!inside;
    }
    if(inside)expected.insert(terrainKey(p));
   }
   check(actual==expected,"polygon geometry preserves boundary and even-odd fill");
  }
 }
 g.editPolygon.clear();
 g.editMode=EditPaint;g.editDragging=true;g.editDragRecorded=false;
 g.editCells({{4016,27024}});g.editCells({{4048,27024},{4080,27024}});
 g.editDragging=false;g.editKey('u');
 check(!land({4016,27024})&&!land({4080,27024}),"drag stroke undoes as one operation");
 g.editKey(27);world={};applyTerrain({});

 g.init();g.startEdit();g.brush=LandPaint;g.camera={4000,27000};
 Event drag{};drag.type=0x401;drag.scan=1;drag.key=480;int dragY=270;
 memcpy(drag.tail,&dragY,4);pointerEvent(g,drag);
 drag.type=0x400;drag.key=576;pointerEvent(g,drag);
 drag.type=0x402;drag.scan=1;pointerEvent(g,drag);
 check(land({4000,27000})&&land({4096,27000})&&g.history.size()==1,"mouse drag paints continuous undoable terrain");
 g.editKey('u');check(!land({4000,27000})&&!land({4096,27000}),"mouse drag undo restores original shoreline");
 g.editKey(27);world={};applyTerrain({});

 g.init();g.startEdit();g.camera={4000,27000};
 string bmpPath=file+".bmp";
 vector<unsigned char> bmp(70,0);
 bmp[0]='B';bmp[1]='M';bmp[2]=70;bmp[10]=54;bmp[14]=40;bmp[18]=2;bmp[22]=2;bmp[26]=1;bmp[28]=24;
 bmp[54]=255;bmp[57]=255;bmp[58]=255;bmp[59]=255;bmp[64]=255;bmp[66]=255;
 {ofstream image(bmpPath,ios::binary);image.write(reinterpret_cast<const char*>(bmp.data()),bmp.size());}
 check(g.loadReference(bmpPath)&&g.reference.width==2&&g.reference.height==2&&
  g.reference.pixels==vector<U>({0xff0000,0x00ff00,0x0000ff,0xffffff}),"BMP reference decodes orientation and colours");
 g.mouse.at={10,10};fill(buf.begin(),buf.end(),0);origin();builderPanel(g);
 check(buf[270*W+480]==mix(0,0xffffff,128),"reference overlays the editor canvas");
 double referenceSize=g.referenceWidth;g.editKey(';');check(g.referenceWidth<referenceSize,"reference resizes");
 g.editKey('n');check(!g.referenceVisible,"reference can be hidden");
 bmp[22]=254;bmp[23]=255;bmp[24]=255;bmp[25]=255;
 {ofstream image(bmpPath,ios::binary|ios::trunc);image.write(reinterpret_cast<const char*>(bmp.data()),bmp.size());}
 check(g.loadReference(bmpPath)&&g.reference.pixels.front()==0x0000ff,"top-down BMP reference preserves row orientation");
 g.editKey('n');
 bmp[18]=255;bmp[19]=255;bmp[20]=255;bmp[21]=127;
 {ofstream image(bmpPath,ios::binary|ios::trunc);image.write(reinterpret_cast<const char*>(bmp.data()),bmp.size());}
 check(!g.loadReference(bmpPath)&&g.reference.width==2,"oversized BMP is rejected without replacing the image");
 {ofstream bad(bmpPath,ios::binary|ios::trunc);bad<<"BM";}
 check(!g.loadReference(bmpPath)&&g.reference.width==2&&!g.referenceVisible,"invalid reference preserves existing image");
 fs::remove(bmpPath);g.editKey(27);world={};applyTerrain({});

 g.init();world.path=file+".road";g.startEdit();g.brush=RoadPaint;g.brushRadius=2;
 vector<V> roadCells=g.expandedStroke({4016,27056},{4144,27056});
 V bridgePoint{4064,27040};
 check(!land(bridgePoint)&&navigable(bridgePoint),"road test begins as open water");
 g.editCells(roadCells);
 int node=int(bridgePoint.x/Streets::stride)+int(bridgePoint.y/Streets::stride)*Streets::nx;
 check(land(bridgePoint,16)&&openAt(bridgePoint,16)&&baseSurface(bridgePoint)==SurfaceHard&&
  grid().pass[node]==2&&navigable(bridgePoint),"authored bridge supports vehicles and police paths without blocking boats");
 g.s.count=1;g.me().car=0;g.s.cars[0].p=bridgePoint;g.s.cars[0].a=0;g.s.cars[0].v=0;g.me().p=bridgePoint;
 for(int n=0;n<30;n++)g.drive(g.me(),{0,-1,false},step);
 check(g.s.cars[0].p.x>bridgePoint.x+5,"car can drive on an authored bridge");
 g.editKey('s');Canvas roadsFile;
 check(roadsFile.read(world.path)&&editedRoad(bridgePoint),"authored road persists in map file");
 g.editCells({{4080,27056}},true);
 check(!editedRoad(bridgePoint),"road eraser removes authored road");
 g.editKey('u');check(editedRoad(bridgePoint),"road eraser is undoable");
 g.editKey(27);fs::remove(world.path);world={};applyTerrain({});

 g.init();world.path=file+".base-edits";g.startEdit();
 V basePoint{1200,1200};
 check(land(basePoint),"base eraser starts on built-in land");
 g.brush=LandPaint;g.editCells({basePoint},true);
 if(!g.pendingWater.empty())g.editKey('y');
 check(!land(basePoint)&&terrainOverride(basePoint)==0,"eraser turns built-in land to water");
 g.editKey('u');check(land(basePoint),"undo restores built-in terrain");
 g.editKey('r');check(!land(basePoint),"redo removes built-in terrain again");
 g.editKey('u');
 g.brush=Palm;g.editCells({basePoint},true);
 check(natureCleared(basePoint),"vegetation eraser suppresses built-in plants");
 auto savedPixels=buf;V savedOrigin=offset;origin(center-basePoint);fill(buf.begin(),buf.end(),0);
 palm(basePoint.x,basePoint.y,29);
 check(none_of(buf.begin(),buf.end(),[](U pixel){return pixel!=0;}),"cleared built-in tree is not drawn");
 decor(Palm,basePoint,0);
 check(any_of(buf.begin(),buf.end(),[](U pixel){return pixel!=0;}),"placed tree remains visible in cleared cell");
 buf=move(savedPixels);origin(savedOrigin);
 g.editKey('u');check(!natureCleared(basePoint),"undo restores built-in vegetation");
 g.editKey('r');check(natureCleared(basePoint),"redo suppresses built-in vegetation again");
 V fruitPalm=crossings()[0].p+V{-132,-135};
 V fruitCell{floor(fruitPalm.x/32)*32+16,floor(fruitPalm.y/32)*32+16};
 g.s.time=22;check(g.ripe(0),"junction palm has ripe fruit before clearing");
 g.brush=ClearNature;g.editCells({fruitCell});
 check(!g.ripe(0),"cleared junction palm no longer supplies coconuts");
 g.editKey('u');
 g.editKey('s');Canvas baseFile;
 check(baseFile.read(world.path)&&natureCleared(basePoint),"vegetation suppression survives save and load");
 g.brush=ClearNature;g.editCells({basePoint},true);
 check(!natureCleared(basePoint),"clear trees eraser restores generated vegetation");
 g.editKey(27);check(natureCleared(basePoint),"discard restores saved vegetation edit");
 {ofstream legacy(world.path);legacy<<"PEN4 1\n"<<ClearNature<<" 1200 1200 0 5\n";}
 Canvas invalidNature;check(!invalidNature.read(world.path),"PEN4 rejects newer vegetation records");
 fs::remove(world.path);world={};applyTerrain({});

 g.init();g.s.count=2;g.me().car=0;g.s.cars[0].p={3840,10148};g.s.cars[0].a=0;
 g.s.cars[1].p={3890,10148};g.s.cars[1].a=0;g.s.cars[1].traffic=0;
 check(!g.space(g.s.cars[0].p,0,0)&&g.space(g.s.cars[0].p-V{1,0},0,0,true)&&
  !g.space(g.s.cars[0].p+V{1,0},0,0,true),"overlapping cars can separate but cannot move deeper");
 V before=g.s.cars[0].p;
 for(int n=0;n<40;n++)g.drive(g.me(),{0,1,false},step);
 check(g.s.cars[0].p.x<before.x-5,"driver can reverse away from an overlapping car");
 TireMotion dry{},slippery{};
 for(int n=0;n<60;n++){tireStep(dry,15,0,1,1,false,step);tireStep(slippery,15,0,1,.3,false,step);}
 check(isfinite(dry.yaw)&&isfinite(dry.lateral)&&abs(dry.yaw-slippery.yaw)>.01,
  "tire dynamics respond to surface grip without instability");
 TireMotion corner{},handbrake{};
 for(int n=0;n<120;n++){
  tireStep(corner,15,0,.5,1,false,step);
  tireStep(handbrake,15,0,1,1,true,step);
 }
 check(abs(corner.lateral)<2&&abs(corner.yaw)<.5,"ordinary fast corner keeps rear stable");
 check(abs(handbrake.lateral)>abs(corner.lateral)+1.5,"handbrake retains deliberate slide response");
 check(inKeyWest({5800,30900})&&!inKeyWest({3520,32700})&&region({5800,30900})=="KEY WEST",
  "Key West has an elongated outline and correct region");
 fs::remove(file+".bak");fs::remove(file);fs::remove(tmp);
}
