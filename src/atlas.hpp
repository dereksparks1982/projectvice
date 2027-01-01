#pragma once
struct Atlas {
 double scale,scaleX,scaleY;
 V centre;
 Atlas(Game &g):scale(g.mapScale?.024*(1<<g.mapScale):416./MY),scaleX(scale),scaleY(scale),centre(g.me().p){
  if(!g.mapScale)centre={MX/2.,MY/2.};
  else{centre=centre+g.mapPan;centre.x=clamp(centre.x,300/scale,MX-300/scale);centre.y=clamp(centre.y,208/scale,MY-208/scale);}
  if(!g.mapScale&&countyBase==CountyBase::Reference)scaleX=600./MX;
 }
 V point(V p){return {334+(p.x-centre.x)*scaleX,273+(p.y-centre.y)*scaleY};}
 V world(V screen){return centre+V{(screen.x-334)/scaleX,(screen.y-273)/scaleY};}
 bool inside(V q,int d=0){return q.x>34+d&&q.y>65+d&&q.x<634-d&&q.y<481-d;}
};
void pinMap(Game &g,int button){
 Atlas m(g);V p=g.mouse.at;
 if(button==3){g.trip().pin={};return;}
 if(button!=1||!m.inside(p))return;
 V q=m.world(p);
 if(q.x>=1&&q.x<MX&&q.y>0&&q.y<MY){
  g.trip().pin=q;g.view=0;g.mouse.cancel();g.note("WAYPOINT SET",1);
 }
}
// Left drag moves the map; a click without a drag still drops a pin.
void mapPointer(Game &g,unsigned type,int button){
 if(type==0x401){
  if(button==1){g.mapDrag=true;g.mapDragged=false;g.dragFrom=g.mouse.at;}
  else pinMap(g,button);
  return;
 }
 if(!g.mapDrag)return;
 V moved=g.mouse.at-g.dragFrom;
 if(type==0x400&&(g.mapDragged||moved.len()>5)){
  if(!g.mapScale){g.mapScale=1;g.mapPan=V{MX/2.,MY/2.}-g.me().p;}
  Atlas m(g);
  g.mapPan=m.centre-V{moved.x/m.scaleX,moved.y/m.scaleY}-g.me().p;
  g.mapDragged=true;g.dragFrom=g.mouse.at;
  g.mapPan=Atlas(g).centre-g.me().p;
 }else if(type==0x402&&button==1){
  g.mapDrag=false;
  if(!g.mapDragged)pinMap(g,1);
 }
}
void atlasRoads(Atlas m,bool detail=true){
 auto patch=[&](double x,double y,double w,double h,U color){
  V a=m.point({x,y}),d=m.point({x+w,y+h});
  int l=max(34,int(a.x)),t=max(65,int(a.y));
  b(l,t,min(634,int(ceil(d.x)))-l,min(481,int(ceil(d.y)))-t,color);
 };
 b(34,65,600,416,0x10536a);
 for(auto r:spans)patch(r.x,r.y,r.w,r.h,0xf1c684);
 for(int pass=0;pass<int(size(zones));pass++){
  int i=pass==0?int(size(zones))-1:pass-1;
  auto [r,title,turf,roof]=zones[i];auto [x,y,w,h]=r;
  patch(x,y,w,h,mix(turf,deep,71));
  if(i>=9)continue;
  for(int a:cols)if(a>x&&a<x+w&&(i!=5||a<14000))patch(a-53,y,106,h,0x354155);
  for(int a:rows)if(a>y&&a<y+h)patch(x,a-53,i==5?1780:w,106,0x354155);
 }
 for(int y=65;y<481;y+=4)for(int x=34;x<634;x+=4){
  V p=m.world({double(x),double(y)});
  if(!mainIslandLand(p))continue;
  bool district=false;
  for(int i=0;i+1<int(zones.size());i++)if(zones[i].r.covers(p)){district=true;break;}
  if(!district)b(x,y,4,4,mainlandGround(p));
 }
 for(int id=0;id<int(size(zones));id++){
  auto r=zones[id].r;int h=max(1,int(1/m.scaleY));
  for(int y=0;y<r.h;y+=h)for(int k:{0,1}){
   int cut=trimEdge(id,y,k);if(!cut)continue;
   int edge=k?r.x+r.w-cut:r.x+cut;
   patch(k?edge:r.x-26,r.y+y,cut+26,h,0x10536a);
   patch(edge-17,r.y+y,35,h,0x76cdb4);
  }
 }
 auto drawStreet=[&](const Street &s){
  auto [x,y,w,h]=s.strip(s.radius());
  patch(x,y,w,h,s.kind==Farm?0xbc975f:s.kind==Boulevard?0xead19b:0x354155);
 };
 for(auto &s:interstateStreets){
  auto [x,y,w,h]=s.strip(s.radius()+22);
  patch(x,y,w,h,0x354155);
 }
 for(auto &s:countryStreets)drawStreet(s);
 for(auto &s:cityStreets)drawStreet(s);
 for(auto r:spans){
  auto c=channelAround(r);patch(c.x,c.y,c.w,c.h,0x10536a);
 }
 for(auto r:spans)patch(r.x,r.y,r.w,r.h,0xf1c684);
 if(m.centre.y+210/m.scaleY>shoreY){
  for(int y=65;y<481;y+=2)for(int x=34;x<634;x+=2){
   V p=m.world({double(x),double(y)});
   if(p.y<11500)continue;
   auto tile=terrain(p);
   if(tile.soil)b(x,y,2,2,tile.soil==Wetland||tile.soil==Reed?0x488663:0x78b787);
  }
  for(auto l:highway){
   V a=m.point(l.a),d=m.point(l.b)-a;
   double n=d.len();
   for(int j=0;j<n;j++){auto q=a+d*(j/n);if(m.inside(q,2))b(q.x,q.y,2,2,cream);}
  }
 }
 if(detail&&m.scale>.05)for(auto &s:sites){auto r=s.r;patch(r.x,r.y,r.w,r.h,0xefd092);}
 for(auto [key,solid]:terrainEdits){
  int x=key%(MX/TerrainCell)*TerrainCell,y=key/(MX/TerrainCell)*TerrainCell;
  patch(x,y,32,32,solid?0x78b787:0x10536a);
 }
 for(auto key:roadEdits){
  int x=key%(MX/TerrainCell)*TerrainCell,y=key/(MX/TerrainCell)*TerrainCell;
  patch(x,y,32,32,cream);
 }
 if(detail)for(auto key:buildingEdits){
  int x=key%(MX/TerrainCell)*TerrainCell,y=key/(MX/TerrainCell)*TerrainCell;
  patch(x,y,32,32,0xefd092);
 }
}
void mapScreen(Game &g){
 auto &s=g.s;Atlas m(g);
 b(16,12,928,516,ink);b(16,12,928,4,mint);
 txt("THE ROAD SOUTH",35,41,3,cream,-1,true);txt("PENINSULA COUNTY   /   1976",921,42,2,gold,1);
 atlasRoads(m);
 for(size_t i=1;i<g.route.size();i++){
  V a=m.point(g.route[i-1]),d=m.point(g.route[i])-a;
  for(double n=0;n<=d.len();n+=1){V q=a+d*(n/max(1.,d.len()));if(m.inside(q,2))b(q.x-1,q.y-1,3,3,pink);}
 }
 auto mark=[&](V p,string label,U color,int z=1){
  V q=m.point(p);if(!m.inside(q,7))return;
  int size=width(label,z)/2+3;
  b(q.x-size,q.y-6*z,size*2+1,12*z,ink);txt(label,q.x,q.y,z,color);
 };
 if(g.mapScale){
 for(auto p:fuelStops)mark(p,"G",gold);
 for(auto a:stations)mark(a.pump(),"G",gold);
 for(auto p:ports)mark(p.quay(),"D",ice);
 for(int j=0;j<int(size(wrecks));j++)if(!(s.coast.finds&(1u<<j)))mark(wrecks[j],"+",cream);
 for(auto &p:storePos)mark(p,"$",mint);
 if(g.mapScale)for(auto p:hospital)mark(p,"+",pink);
 }
 if(g.bag().diamonds){mark(precinct,"A",ice,2);mark(fence,"B",gold,2);}
 else mark(jewels,"J",gold);
 if(s.fare>=0&&s.guest<0)mark(targets[s.fare],"F",white);
 if(!g.bag().diamonds&&s.coast.stage==4){
  mark(cargo[3],"A",gold,2);mark(cargo[4],"B",pink,2);mark(cargo[5],"K",ice,2);
 }
 if(!g.bag().diamonds&&s.coast.stage)mark(cargo[s.coast.stage-1],"A",pink,2);
 if(!g.trip().race)mark(racePath[0],"T",gold);
 if(!g.mapScale){
  mark({3540,5980},countyBase==CountyBase::Reference?"MANGROVE COVE":"CYPRESS CROSSING",gold);
  mark({9680,2720},"PEN CITY",cream);
  mark(ruralRacePath[0],"T",gold);
  mark({14400,4480},"AIRPORT",cream);
  mark({6870,9880},"PORT",cream);
  mark({4620,14500},countyBase==CountyBase::Reference?"EVERGLADES":"BLACKWATER SWAMP",mint);
  mark(parrotCoveCenter,countyBase==CountyBase::Reference?"CAYO VISTA":"PARROT COVE",gold);
  mark({7200,4160},"I75",gold);
  mark({11200,3840},"I95",gold);
 }else{
  mark({9600,1920},"DOWNTOWN",cream);
  mark({10860,320},"QUAY",ice);
  mark({7680,3840},"FREIGHT",gold);
  mark({14400,4480},"AIRPORT",cream);
  mark({3800,5440},countyBase==CountyBase::Reference?"MANGROVE COVE":"MAIN STREET",gold);
  mark({7200,4160},"I75",gold);
  mark({11200,3840},"I95",gold);
  mark({5140,31040},"MARINA",ice);
 }
 if(g.goal().x){auto q=m.point(g.goal());if(m.inside(q,11)){
  for(int k:{-1,1}){b(q.x-9,q.y+k*9,19,2,gold);b(q.x+k*9,q.y-9,2,19,gold);}
 }}
 if(s.motors.accepted){V q=m.point(s.motors.meet);if(m.inside(q,14)){disk(q.x,q.y,13,gold);disk(q.x,q.y,10,deep);}}
 mark(g.homeBay(),"P",gold,2);
 if(g.mapScale)for(auto a:pads)mark(a,"H",mint);
 if(g.mapScale)for(auto a:world.objects)if(a.type>=Dealer&&a.type<=Clinic)mark(a.p,a.type==Clinic?"+":a.type==FuelPoint?"G":a.type==Helipad?"H":a.type==Chop?"X":"L",mint);
 for(int i:{1-s.active,s.active}){
  auto q=m.point(s.h[i].p);
  if(m.inside(q,7)){disk(q.x,q.y,7,ink);disk(q.x,q.y,5,colors[i]);}
 }
 int x=660;
 txt(region(g.me().p),x,84,2,mint,-1);
 b(x,104,255,2,road);
 txt("RAY",x,127,2,mint,-1);txt("KIT",x+70,127,2,pink,-1);
 txt("G  GAS   T  TIME TRIAL",x,161,2,gold,-1);
 txt("D  DOCK  +  WRECK",x,190,2,ice,-1);
 txt("$  SUPPLY   F  FARE",x,219,2,cream,-1);
 txt(s.fare>=0&&s.guest<0?"F  "+places[s.fare]:"H  NEAREST GAS",x,268,2,ice,-1);
 txt("E RAMP   S COVE",x,295,2,gold,-1);
 if(g.bag().diamonds){
  txt("A  EVIDENCE   $300",x,342,2,ice,-1);txt("B  FENCE      $750",x,370,2,gold,-1);
 }else{
 txt(s.coast.stage?"MISSING FREIGHT":s.coast.ending?"FREIGHT RESOLVED":"P THEN 5 FOR FREIGHT",x,342,2,pink,-1);
 if(s.coast.stage)txt(s.coast.stage==4?"A SELL   B EXPOSE":string("A  ")+storyName[s.coast.stage-1],x,370,2,white,-1);
 }
 if(!g.bag().diamonds&&!s.coast.stage)txt("J  MERCER JEWELS",x,370,2,gold,-1);
 txt("WHEEL   LEVEL "+to_string(g.mapScale+1),x,418,2,mint,-1);
 txt("P HOME  H PAD  M BACK",x,456,2,cream,-1);
 txt("DRAG  MOVE   CLICK  PIN   RIGHT CLICK  CLEAR   PINK  GPS ROUTE",35,505,2,cream,-1);
 cursor(g);
}
