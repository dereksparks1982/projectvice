#pragma once
void decor(int type,V p,double t){
 if(!visible(p))return;
 bool wasPlaced=drawingPlacedNature;drawingPlacedNature=true;
 int x=p.x,y=p.y;
 switch(type){
 case Grass:case Sand:case Asphalt:case Paving:{
  U colours[]={0x619e6b,0xffdf97,0x41435d,0xb1a299};
  b(x-16,y-16,32,32,colours[type]);if(type==Paving){b(x-16,y-16,32,1,deep);b(x-16,y-16,1,32,deep);}break;}
 case Palm:palm(x,y,29);break;
 case Bush:case Flower:
  disk(x+2,y+3,14,0x184238);disk(x-4,y,12,0x34795b);disk(x+5,y-5,9,0x4bac65);
  if(type==Flower)for(int k=0;k<5;k++)disk(x+cos(k*1.25)*8,y+sin(k*1.25)*8,3,k%2?gold:pink);
  break;
 case Crate:box(x-13,y-13,26,26,0xb57544);line(p-V{10,10},p+V{10,10},3,paper);break;
 case Bench:for(int j:{-7,0,7})box(x-17,y+j-4,34,8,0xbd8153);break;
 case Lamp:lamp(x,y,t);break;
 case FuelPoint:box(x-12,y-17,24,34,red);box(x-8,y-12,16,11,cream);b(x+13,y-9,4,22,ink);break;
 case Clinic:box(x-15,y-15,30,30,cream);txt("+",x,y,3,red);break;
 case Helipad:disk(x,y,32,ink);disk(x,y,29,cream);disk(x,y,26,road);txt("H",x,y,4,gold);break;
 case LandPaint:case WaterPaint:case RoadPaint:case ClearNature:break;
 case Pine:pineCanopy(x,y,23);break;
 case Rock:disk(x,y,13,0x6c7073);disk(x-3,y-4,8,0x98968d);break;
 case TownBuilding:box(x-16,y-16,32,32,0x9d8276,ink,1);b(x-12,y-11,24,2,cream);break;
 default:label(type==Dealer?"K  AUTO":"K  TOW",p,type==Dealer?mint:gold);
 }
 drawingPlacedNature=wasPlaced;
}
U editorGround(V p){
 if(editedRoad(p))return road;
 if(worldWiped||terrainOverride(p)==1)return 0xc0b47c;
 V q=terrainOnly?p*(1./terrainScale):p;
 if(q.y<shoreY)return mainlandGround(q);
 auto tile=terrain(p);
 if(tile.street)return road;
 if(tile.soil==Wetland||tile.soil==Reed)return 0x607f4d;
 return tile.soil==Key?0xd8c18d:0x98a56c;
}
 void editorScene(Game &g){
  origin();fill(buf.begin(),buf.end(),0x158aa6);
  double scale=g.editorScale();
  for(int y=40;y<458;y+=3)for(int x=184;x<744;x+=3){
   V p=g.camera+(V{x+1.5,y+1.5}-center)*(1/scale);
   if(land(p)){
    b(x,y,3,3,editorGround(p));
   }
  }
  auto point=[&](V p){return (p-g.camera)*scale+center;};
  if(!worldWiped)for(auto l:highway){
   V a=point(l.a),z=point(l.b);
   if(max(a.x,z.x)<184||min(a.x,z.x)>744||max(a.y,z.y)<40||min(a.y,z.y)>458)continue;
   V d=l.b-l.a;int n=max(1,int(d.len()/32));
   for(int i=0;i<n;i++){V p=l.a+d*(i/double(n));if(land(p))line(point(p),point(p+d*(1./n)),max(1,int(180*scale)),road);}
  }
  if(!worldWiped)for(auto &s:sites){
   V p=point({double(s.r.x),double(s.r.y)});
   b(p.x,p.y,max(1,int(s.r.w*scale)),max(1,int(s.r.h*scale)),s.roof);
  }
  for(auto &a:g.draft)if(a.type!=WorldWipe&&!terrainProp(a.type)&&a.type!=RoadPaint&&a.type!=ClearNature&&g.layerShown(a.type)){
   V p=point(a.p);if(p.x<180||p.x>748||p.y<36||p.y>462)continue;
   U c=a.type==TownBuilding?0x9d8276:a.type<=Paving?array<U,4>{0x619e6b,0xffdf97,road,0xb1a299}[a.type]:
    g.propLayer(a.type)==1?0x34795b:g.propLayer(a.type)==2?cream:pink;
   int r=max(1,int(16*scale));b(p.x-r,p.y-r,r*2,r*2,c);
  }
 }
void apartment(Game &g){
 bool inside=g.atHome()&&g.me().car<0&&!g.file().stars&&g.file().pending.witness<0;
 box(56,34,848,474,ink,deep,5);
 txt(g.s.active?"EAST QUAY   /   KIT":"BAYFRONT   /   RAY",88,75,3,mint,-1,true);
 txt("HOME GARAGE",875,75,3,gold,1);
 b(440,107,2,327,road);
 for(int j=0;j<8;j++){
  int i=g.driver().bays[j]-1,y=128+j*39;
  b(470,y-17,402,35,j%2?ink:deep);
  txt(to_string(j+1),481,y,2,gold,-1);
  if(i<0)txt("EMPTY",535,y,2,0x8c91aa,-1);
  else{
   auto a=g.s.cars[i];a.p={550.,double(y)};a.a=0;vehicle(a,false,false);
   txt(g.model(i).name,600,y,2,cream,-1);
   txt(a.stolen?"S":"R",856,y,2,a.stolen?pink:mint);
  }
 }
 if(inside){
  box(91,117,315,145,0xb37152,cream,4);
  for(int y=129;y<256;y+=13)b(95,y,307,2,0x9a5644);
  box(102,132,113,85,ice,ink,4);box(109,136,24,76,cream);
  box(235,145,107,88,g.s.active?0x406581:0x34857b,gold);
  box(265,164,48,51,paper);disk(288,187,12,0xa05248);
  box(350,130,40,111,deep);b(354,140,8,92,0xc06658);
  person({242,220},cloth[g.bag().coat],0,0);
  txt("C  "+string(coats[g.bag().coat]),100,296,2,ice,-1);
  txt("R  REST AND RECOVER",100,332,2,cream,-1);
  txt("B  BANK     W  WITHDRAW",100,368,2,cream,-1);
  txt("SAVINGS   "+g.money(g.bag().bank),100,404,2,gold,-1);
 }else{
  txt("FREE FROM DAY ONE",244,158,2,mint);
  txt("H  PIN APARTMENT",244,210,2,cream);
  txt("STOP IN A VEHICLE",244,267,2,gold);
  txt("G  SEND TO GARAGE",244,300,2,cream);
  txt("COLLECT ON FOOT AT HOME",244,372,2,ice);
 }
 txt(inside?"1-8  TAKE OUT     S STOLEN   R REGISTERED     ESC LEAVE":"U OR ESC  CLOSE   /   H  HOME WAYPOINT",480,466,2,mint);
}
void cityLayer(Game &g,double t){
 V q=g.homeBay();
 if(visible(q)){
  for(int d:{-1,1}){b(q.x-46,q.y+d*22,92,3,gold);b(q.x+d*46,q.y-22,3,46,gold);}
  txt("P",q.x,q.y,2,gold);label("U HOME",q+V{0,69},mint);
 }
 if(g.view==8){for(auto &a:g.draft)if(g.layerShown(a.type))decor(a.type,a.p,t);}
 else for(auto &a:world.objects)decor(a.type,a.p,t);
 for(int id:{0,1})if(visible(routines[id][4].p,30))label(id?"BLUE ROOM":"PALM COURT",routines[id][4].p,pink);
 decor(Dealer,lot,t);decor(Chop,yard,t);for(auto p:pads)decor(Helipad,p,t);
 if(g.s.motors.accepted)label("LOOKOUT",g.s.motors.meet-V{0,46},gold);
}
void builderPanel(Game &g){
 if(g.referenceVisible&&!g.reference.pixels.empty()){
  double scale=g.editorScale(),h=g.referenceWidth*g.reference.height/g.reference.width;
  double left=g.referenceCenter.x-g.referenceWidth/2,top=g.referenceCenter.y-h/2;
  for(int y=40;y<458;y++){
   double worldY=g.camera.y+(y-center.y)/scale;
   int iy=int(floor((worldY-top)*g.reference.height/h));
   if(iy<0||iy>=g.reference.height)continue;
   for(int x=184;x<744;x++){
    double worldX=g.camera.x+(x-center.x)/scale;
    int ix=int(floor((worldX-left)*g.reference.width/g.referenceWidth));
    if(ix<0||ix>=g.reference.width)continue;
    auto &pixel=buf[y*W+x];pixel=mix(pixel,g.reference.pixels[size_t(iy)*g.reference.width+ix],128);
   }
  }
 }
 V q=g.spot();
 if(g.editCanvas()||g.cityConfirm){
  origin();
  auto preview=[&](V p,U c){
   V s=(p-g.camera)*g.editorScale()+center;int r=max(1,int(16*g.editorScale()));
   box(s.x-r,s.y-r,r*2,r*2,deep,c,1);
  };
  if(g.cityConfirm){
   auto &layout=cityPresets[g.cityPreset];
   for(size_t i=0;i<layout.count;i++){
    auto tile=layout.tiles[i];V p=g.cityAnchor+V{tile.x*32.,tile.y*32.};
    V screen=(p-g.camera)*g.editorScale()+center;
    if(screen.x>=184&&screen.x<744&&screen.y>=40&&screen.y<458)preview(p,tile.kind?gold:mint);
   }
  }
  else if(g.editMode==EditPaint){for(auto p:g.brushCells(q))preview(p,g.brush==WaterPaint?pink:mint);}
  else if(g.editMode==EditPolygon){
   auto screen=[&](V p){return (p-g.camera)*g.editorScale()+center;};
   for(size_t i=1;i<g.editPolygon.size();i++)line(screen(g.editPolygon[i-1]),screen(g.editPolygon[i]),2,gold);
   if(!g.editPolygon.empty())line(screen(g.editPolygon.back()),screen(q),2,mint);
   preview(q,gold);
  }
  else if(g.editAnchorSet){
   auto cells=g.editMode==EditBox?g.editStroke(g.editAnchor,q,true):g.expandedStroke(g.editAnchor,q);
   for(auto p:cells)preview(p,gold);
  }else preview(q,gold);
  if(g.selected>=0&&g.selected<int(g.draft.size()))preview(g.draft[g.selected].p,cream);
  origin();
 }
 if(g.outlineGuide){
  for(unsigned i=0;i<size(parrotCoveOutline);i++){
   double scale=terrainOnly?terrainScale:1.;
   V a=(parrotCoveOutline[i]*scale-g.camera)*g.editorScale()+center;
   V z=(parrotCoveOutline[(i+1)%size(parrotCoveOutline)]*scale-g.camera)*g.editorScale()+center;
   line(a,z,2,mint);
  }
 }
 b(0,0,W,40,ink);txt("PROJECT VICE / BUILDER",20,20,2,mint,-1);
 txt(g.editStatus,540,20,1,gold);
 txt(to_string(int(q.x))+"   "+to_string(int(q.y)),940,20,2,cream,1);
 b(0,40,184,418,deep);txt("CATALOGUE",12,56,2,mint,-1);
 auto list=g.palette();
 for(int row=0;row<16&&row+g.paletteTop<int(list.size());row++){
  int i=list[row+g.paletteTop],y=80+row*23;
  if(g.brush==i)b(5,y-10,174,21,mint);
  txt(brushes[i],36,y,2,g.brush==i?ink:cream,-1);
  if(i<=Paving)box(10,y-8,17,17,array<U,4>{0x619e6b,0xffdf97,road,0xb1a299}[i]);
  else if(i<Crate||i==Pine){disk(18,y,8,0x34795b);disk(16,y-2,3,i==Flower?pink:mint);}
  else if(i>=LandPaint)box(10,y-8,17,17,i==WaterPaint?blue:i==LandPaint?gold:i==RoadPaint?road:cream);
  else txt(array<const char*,8>{"X","=","*","$","T","H","G","+"}[i-Crate],18,y,2,i==g.brush?ink:gold);
 }
 txt("J / WHEEL SCROLL",12,447,1,ice,-1);
 b(744,40,216,418,deep);txt("TOOLS",760,56,2,mint,-1);
 for(int i=0;i<EditModes;i++){
  int y=82+i*28;if(g.editMode==i)b(752,y-12,200,24,gold);
  txt(to_string(i+1)+"  "+editModes[i],762,y,2,g.editMode==i?ink:cream,-1);
 }
 txt("LAYERS   L NEXT",760,224,2,mint,-1);
 for(int i=0;i<4;i++){
  int y=252+i*28;bool shown=g.editVisible&(1u<<i);
  if(g.editLayer==i)b(752,y-12,200,24,road);
  txt(string(shown?"O  ":"-  ")+editLayers[i],762,y,2,g.editLayer==i?gold:shown?cream:0x76778c,-1);
 }
 txt("H HIDE/SHOW A ALL",760,360,1,ice,-1);
 b(752,373,200,2,road);
 txt("SELECTION",760,390,2,mint,-1);
 if(g.selected>=0&&g.selected<int(g.draft.size())){
  auto &a=g.draft[g.selected];
  txt(brushes[a.type],760,412,2,gold,-1);
  txt("X DELETE   D COPY",760,432,2,cream,-1);
  txt("ARROWS MOVE",760,450,2,ice,-1);
 }else txt("CLICK WITH TOOL 2",760,420,2,cream,-1);
 b(0,458,W,82,ink);
 txt(g.typing?"FIND "+g.filter+"_":"[ ] BRUSH   WHEEL ZOOM   M MAP   K ISLAND   C GUIDE   U/R UNDO/REDO",18,473,2,mint,-1);
 txt("Z CITY Q PLACE   / FIND P SAMPLE   F REF N HIDE ; ' SCALE   B IMPORT",18,493,1,ice,-1);
 txt(string(brushes[g.brush])+" / "+to_string(g.brushRadius*64+32)+" UNITS / ZOOM 1:"+to_string(1<<g.editZoom)+" / "+to_string(g.draft.size()-wipedList(g.draft))+" OBJECTS",18,507,1,gold,-1);
 txt(wipedList(g.draft)?"0 RESTORE MAP":"0 WIPE MAP",940,507,1,pink,1);
 txt("S SAVE   E EXPORT   V PLAYTEST   ENTER SAVE+EXIT   ESC DISCARD",18,526,2,cream,-1);
 if(g.wipeConfirm){
  box(130,130,700,280,ink,pink,4);
  if(wipedList(g.draft)){
   txt(terrainOnly?"RESTORE TERRAIN?":"RESTORE THE ORIGINAL MAP?",480,185,3,mint);
   txt("YOUR PAINT AND PLACED OBJECTS STAY ON TOP OF IT.",480,260);
  }else{
   txt("WIPE THE ENTIRE MAP?",480,170,3,pink);
   txt("ALL TERRAIN, ROADS, BUILDINGS AND OBJECTS GO.",480,215);
   txt("EVERYTHING BECOMES WATER, INCLUDING BOTH SPAWNS.",480,245,2,gold);
   txt("NO TRAFFIC, PEOPLE, POLICE, JOBS, STORY OR MAP.",480,275,2,gold);
   txt("PAINT LAND THEN PRESS T TO PLACE YOURSELF.",480,305);
   txt("U UNDOES. ESC DISCARDS. 0 RESTORES LATER.",480,335,2,ice);
  }
  txt("Y  CONFIRM      N  CANCEL",480,380,2,cream);
 }
 cursor(g);
}
void paperPanel(Game &g){
 auto a=g.adverts();
 box(65,37,830,466,0xefd9ae,ink,5);txt("PENINSULA GAZETTE",480,80,4,ink,0,true);
 txt("OWNER SALES     /     "+to_string(g.page+1)+" OF "+to_string(max(1,(int(a.size())+6)/7)),480,120,2,deep);
 b(92,138,775,3,deep);
 for(int row=0;row<7;row++){
  int k=g.page*7+row;if(k>=int(a.size()))break;
  int i=a[k],y=166+row*36;auto &car=g.s.cars[i];
  txt(to_string(row+1)+"  "+to_string(g.year(i))+" "+g.model(i).name,98,y,2,ink,-1);
  txt(region(car.p),505,y,2,ink);
  txt(to_string(g.mileage(i))+" MI",730,y,2,deep,1);
  txt(g.money(g.asking(i)),857,y,2,ink,1);
 }
 b(92,403,775,3,deep);
 txt("COLLECTOR SEEKS   "+string(rangeBook[g.wantedModel()].name)+"   /   PREMIUM FOR GOOD CONDITION",480,429,2,ink);
 txt("1-7 PIN     A D PAGES     ESC CLOSE",480,470,2,deep);
}
void motorPanel(Game &g){
 box(100,45,760,450,ink,deep,5);int i=g.deskCar;
 txt("MOTOR EXCHANGE",135,85,3,mint,-1,true);txt(g.money(g.me().money),825,85,3,gold,1);
 txt("D  FIND DEALER      M  FIND YARD      H  FIND HELIPAD",480,132,2,ice);
 txt("8  LOCATE OWNED RIDES     4  CLASSIFIEDS AT DEALER",480,165);
 if(i>=0){
  auto &a=g.s.cars[i];
  string status=a.owner>=0?"REGISTERED":a.stolen?"STOLEN":a.traffic?"IN TRAFFIC":"FOR SALE";
  txt(string(g.model(i).name)+"   /   PC "+to_string(g.s.motors.title[i].serial)+"   /   "+status,480,211,2,gold);
  if(a.stolen)txt("AT YARD   2  PAPERS "+g.money(g.model(i).price/3)+"   3  SELL "+g.money(g.offer(i)),480,250);
  else if(a.owner<0&&!a.traffic)txt("1  BUY "+g.money(g.asking(i))+(g.lockedCar(i)?"     THEFT REQUIRES KEY PRESS":""),480,250);
  else if(i>=2&&g.me().car==i&&a.owner==g.s.active)txt("S  SELL AT DEALER   "+g.money(g.collector(i)),480,250);
  else txt("PARK BESIDE A CAR TO BUY IT ON FOOT",480,250);
 }else txt("APPROACH A PARKED VEHICLE FOR ITS PRICE",480,224);
 txt("CHOP SALES  "+to_string(g.driver().sales)+(g.driver().sales>=3?"   KEY PRESS EARNED":"   KEY PRESS AT THREE"),480,292,2,mint);
 txt("AT PAD ON FOOT   5 SCOUT   6 UTILITY   7 TWIN PROP",480,338,2,ice);
 txt(string(g.driver().contact[0]?"9 VERA CAR TIP":"VERA AT PALM COURT")+"    "+(g.driver().contact[1]?"LEN SALES +$25":"LEN AT BLUE ROOM"),480,421,2,mint);
 txt("L  CLASSIFIEDS    G  GARAGE    ESC  CLOSE",480,466,2,gold);
}
void aircraft(Game &g){
 auto &f=g.flight;V p=g.me().p;
 disk(p.x+30,p.y+34,20,deep);
 Stamp a(p,f.angle);
 if(f.kind==3){
  a.r(-8,-65,24,130,cream);a.r(-42,-26,10,52,cream);
  for(int k:{-1,1}){a.r(-5,k*32-6,27,12,red);a.r(22,k*32-14,3,28,ink);}
 }else{
  a.r(-55,-4,48,8,ink);a.r(-51,-14,7,28,gold);
 }
 int h=f.kind==2?19:13;
 a.r(-29,-h,66,2*h,ink);a.r(-26,2-h,60,2*h-4,f.kind==1?gold:f.kind==2?mint:cream);
 a.r(12,5-h,14,2*h-10,blue);
 if(f.kind!=3)for(int j=0;j<2;j++){
  V v=dir(g.rotor+PI*.5*j)*(f.kind==1?48:62);
  line(p-v,p+v,3,ink);disk(p.x,p.y,6,cream);
 }

}
void trimArt(Game &g,int i){
 auto &a=g.s.cars[i];if(!visible(a.p))return;
 Stamp s(a.p,a.a);int shape=g.model(i).shape;
 if(shape==3||shape==5||shape==2){s.r(-32,-12,26,24,shape==3?deep:a.color);s.r(-26,-10,5,20,ink);}
 if(shape==4){s.r(-14,-11,27,22,cream);s.r(30,-10,4,20,gold);}
 if(shape==7)s.r(-13,-10,22,20,deep);
 if(shape==6)s.r(-17,-10,10,20,ice);
 if(shape>=8)s.r(-14,-9,12,18,shape==9?red:shape==10?white:shape==11?gold:a.color);
 if(g.s.motors.title[i].model==9||g.s.motors.title[i].model==5)for(int k:{-5,3})s.r(-30,k,61,3,cream);
 if(a.type==Dozer&&g.s.machine[i].tool){s.r(34,-24,5,48,cream);s.r(29,-20,5,40,gold);}
 if(a.type==Excavator&&g.s.machine[i].spoil)disk(a.p.x+dir(a.a).x*62,a.p.y+dir(a.a).y*62,6,0x805b3d);
 int n=0;
 for(auto &t:g.s.motors.title[i].tyre){
  if(t.loss>0)s.r((bike(a.type)?n==0:n<2)?15:-22,bike(a.type)?-3:n%2?12:-17,9,6,t.psi<6?red:gold);
  n++;
 }
}
void roadHud(Game &g){
 auto &m=g.s.motors;
 if(m.inviting>=0){
  string who=names[m.inviting];
  meter(who+(m.accepted?(m.watch>0?"   ON WATCH   "+to_string(int(ceil(4-m.watch)))+"S   N CANCEL":"   MEET FOR LOOKOUT   M MAP   N CANCEL"):"   SCOUT WITH ME?   J YES   N PASS"),225,301,536,ice);
 }
 if(g.me().car>=0){
  int i=g.me().car;auto &title=m.title[i];
  string msg=g.model(i).name;
  if(title.wantedUntil>g.s.time)msg+="  HOT";
  else if(g.file().stars&&g.driver().known!=i)msg+="  SWITCHED";
  meter(msg,270,18,width(msg)+24,title.wantedUntil>g.s.time?pink:mint);
  int surface=surfaceAt(g.s.earth,g.car().p);auto ground=earthCell(g.s.earth,g.car().p);
  if(surface!=SurfaceHard||machine(g.car().type)){
   string terrain=string(surfaceName(surface));
   if(ground&&ground->rut>25)terrain+="   RUT "+to_string(int(ground->rut));
   if(machine(g.car().type))terrain+="   SPOIL "+to_string(g.s.machine[i].spoil);
   meter(terrain,270,84,width(terrain)+24,surface==SurfaceMud?gold:cream);
  }
  if(g.grip(i)<1){
   string pressure="PSI";
   for(int j=0;j<(bike(g.car().type)?2:4);j++)pressure+="  "+to_string(int(title.tyre[j].psi));
   meter(pressure,270,52,width(pressure)+24,gold);
  }
 }
 if(g.invincible||g.masterKeys)txt("GM",722,33,2,pink);
 if(g.editPlay)meter("WORLD BUILDER PLAYTEST   /   F12 RETURN",265,446,430,gold);
}
