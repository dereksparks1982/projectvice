#pragma once
#include "studio_art.hpp"
void decor(int type,V p,double t);
void streetHelicopterArt(V p,double angle,double time,U color,bool flying);
void streetPlaneArt(V p,double angle,U color){
 Stamp k(p,angle);
 k.r(-46,-15,92,30,ink);k.r(-43,-12,86,24,color);
 k.r(-9,-42,18,84,ink);k.r(-7,-39,14,78,color);
 k.r(8,-5,13,10,ice);k.r(-40,-20,10,40,cream);
}
void drawRider(int type,V p,double angle,double travel,bool occupied=true){
 if(!visible(p))return;
 if(type==CityBus){
  Stamp k(p,angle);k.r(-44,-15,88,30,ink);k.r(-42,-13,84,26,gold);
  for(int x=-39;x<34;x+=10)for(int y:{-12,8})k.r(x,y,8,4,deep);
  k.r(32,-11,7,22,ice);k.r(-23,-6,32,12,cream);return;
 }
 if(type==Walker||type==PatrolFoot){person(p,type==Walker?gold:blue,angle,travel*.17,type==Walker?1:2);return;}
 if(type==TrafficCar||type==PatrolCar){vehicle({p,angle,0,type==PatrolCar?white:mint,type==PatrolCar?2:0},false,false);return;}
 bool cop=policeRider(type),motorized=type>=MotorRider;
 Stamp t(p,angle);
 if(motorized)vehicle({p,angle,0,0xd57445,cop?PoliceBike:CivilBike},false,false);
 else{
  for(int x:{-21,10}){t.r(x,-2,12,5,ink);t.r(x+1,0,10,1,ice);}
  t.r(-14,-2,29,4,cop?white:gold);t.r(11,-10,3,21,ink);
  t.r(-12,-4,7,8,deep);
 }
 if(!occupied)return;
 person(p,cop?blue:motorized?red:mint,angle,motorized?0:travel*.12,cop?2:1);
 t.r(-4,-5,9,10,cop?white:gold);
 if(cop){t.r(-1,-5,3,10,blue);t.r(-8,-3,3,6,gold);}
}
void parkedArt(int type,V p,double angle,double travel,bool mounted,U color=0xe9864d){
 if(type==ParkedPickup||type==ParkedVan){
  Stamp k(p,angle);k.r(-33,-17,66,34,ink);k.r(-30,-14,60,28,color);
  for(int x:{-24,16})for(int y:{-18,12})k.r(x,y,12,6,ink);
  k.r(13,-12,7,24,ice);k.r(26,-12,4,24,cream);
  if(type==ParkedPickup){k.r(-28,-12,30,24,deep);k.r(-25,-10,25,20,0x827465);}
  else{k.r(-25,-11,35,22,dim(color,190));k.r(-28,-12,3,24,cream);}
  return;
 }
 if(type==SwampBuggy||type==Airboat){
  Stamp k(p,angle);k.r(-30,-18,60,36,ink);k.r(-26,-14,52,28,type==Airboat?cream:color==0xe9864d?0x82934b:color);
  if(type==SwampBuggy)for(int x:{-24,16})for(int y:{-23,13})k.r(x,y,12,10,ink);
  else{k.r(-30,-15,15,30,0x6a7882);k.r(-29,-2,13,4,ink);}
  k.r(3,-11,13,22,ice);k.r(-7,-8,9,16,gold);return;
 }
 if(type==ParkedCar)vehicle({p,angle,0,color,0},false,false);
 else drawRider(type==ParkedMotor?MotorRider:Cyclist,p,angle,travel,mounted);
}
constexpr const char *facilityLabels[]={"PWR","H2O","FIRE","PD","MED"};
U planColor(int t){
 if(businessTool(t))return t==SafeHouse?0x63856b:t==WarehouseLot?0x778591:t==Bank?0xb8a58a:0xad8870;
 if(utilityTool(t))return utilityColors[t-PowerLine];
 if(zoneTool(t))return zoneColors[t-Residential];
 if(facilityTool(t))return t==FireStation?red:t==PoliceStation?blue:ice;
 if(actorTool(t))return policeRider(t)||t==PatrolFoot||t==PatrolCar?ice:mint;
 if(roadControl(t))return gold;
 if(t==BikeLane)return 0x369372;
 return t==Sidewalk?0xaba8a4:cream;
}
void buildingTileArt(const Prop &a){
 auto found=buildingArt.find(terrainKey(a.p));
 if(found==buildingArt.end()||buildingAtlas.width!=768||buildingAtlas.height!=576)return;
 const auto &art=found->second;
 int col=int(a.p.x)/32-art.x,row=int(a.p.y)/32-art.y;
 int left=int(a.p.x)-16+ox,top=int(a.p.y)-16+oy;
 int atlasX=(art.sprite%8)*96,atlasY=(art.sprite/8)*96;
 for(int y=max(0,-top);y<min(32,H-top);y++){
  int sy=atlasY+(row*32+y)*96/(art.h*32);
  for(int x=max(0,-left);x<min(32,W-left);x++){
   int sx=atlasX+(col*32+x)*96/(art.w*32);
   U pixel=buildingAtlas.pixels[sy*buildingAtlas.width+sx];
   if(pixel!=0xff00ff)buf[(top+y)*W+left+x]=pixel;
  }
 }
}
void swampTree(V p){
 int x=int(p.x),y=int(p.y);unsigned n=terrainNoise(x/32,y/32);
 U shade=n&1?0x304d32:0x395438;
 for(int i=0;i<5;i++){
  V d=dir(i*2*PI/5+(n%7)*.1);
  line(p+d*7,p+d*(20+n%6),3,0x514b35);
 }
 disk(x+3,y+4,21,0x253d2b);
 for(int i=0;i<5;i++){
  V d=dir(i*2*PI/5+(n%7)*.1);
  disk(x+int(d.x*12),y+int(d.y*12),12,shade);
 }
 disk(x-5,y-7,11,0x50724a);
 for(int i=-1;i<=1;i++)b(x+i*10,y+8+(n%4),2,8,0x76845a);
}
void planArt(const Prop &a,double time,bool editing){
 if(!visible(a.p))return;
 if(studioTool(a.type)){studioArt(a);return;}
 int x=a.p.x,y=a.p.y,t=a.type;
 double angle=a.owner*PI/2;
 if(utilityTool(t)){
  if(editing)b(x-15,y-10+(t-PowerLine)*7,30,4,planColor(t));
  return;
 }
 if(t==SpriteCar){vehicle({a.p,angle,0,0xe9864d,100+int(cityModelOffset)+a.price},false,false);return;}
 if(t==ParkedHelicopter){streetHelicopterArt(a.p,angle,time,0xe9864d,false);return;}
 if(t==ParkedPlane){streetPlaneArt(a.p,angle,cream);return;}
 if(parkedTool(t)){parkedArt(t,a.p,angle,0,false);return;}
 if(businessTool(t)){
  U roof=planColor(t);
  b(x-16,y-16,32,32,roof);
  buildingTileArt(a);
  auto same=[&](V d){auto i=buildingTypes.find(terrainKey(a.p+d));return i!=buildingTypes.end()&&i->second==t;};
  if(!same({-32,0}))b(x-16,y-16,2,32,ink);
  if(!same({32,0}))b(x+14,y-16,2,32,ink);
  if(!same({0,-32}))b(x-16,y-16,32,2,ink);
  if(!same({0,32}))b(x-16,y+14,32,2,ink);
  if(!same({0,-32})&&!same({-32,0}))txt(brushes[t],x+14,y,1,cream);
  return;
 }
 if(actorTool(t)){drawRider(t,a.p,angle,0);return;}
 if(zoneTool(t)){
  if(editing)box(x-16,y-16,32,32,dim(planColor(t),180),planColor(t),1);
  return;
 }
 if(facilityTool(t)){
  const char *label=t==SewerWorks?"SEW":t==WasteDepot?"WST":facilityLabels[t-PowerPlant];
  box(x-16,y-16,32,32,planColor(t));txt(label,x,y,1,ink);return;
 }
 Stamp k(a.p,angle);
 switch(t){
 case RunwayMarking:k.r(-14,-3,28,6,white);break;
 case NoLeft:txt("L",x-10,y+9,1,red);break;
 case NoRight:txt("R",x+10,y+9,1,red);break;
 case BusRoute:if(editing)disk(x,y,4,gold);break;
 case BusStop:box(x-15,y+1,14,14,blue);txt("B",x-8,y+8,1,white);break;
 case TownBuilding:{
  // Neighbouring tiles join into one roof.
  auto same=[&](V d){auto i=buildingTypes.find(terrainKey(a.p+d));return i!=buildingTypes.end()&&i->second==t;};
  U roof=terrainOnly&&countyBase==CountyBase::Reference&&!imageGround.pixels.empty()
   ?referenceRoofColor(a.price):mix(0x9d8276,deep,a.price*14);
  b(x-16,y-16,32,32,roof);
  buildingTileArt(a);
  bool left=same({-32,0}),right=same({32,0}),up=same({0,-32}),down=same({0,32});
  if(!left)b(x-16,y-16,2,32,ink);
  if(!right)b(x+14,y-16,2,32,ink);
  if(!up)b(x-16,y-16,32,2,ink);
  if(!down)b(x-16,y+14,32,2,ink);
  if(buildingAtlas.pixels.empty()&&!up&&!left)for(int i=0;i<a.price;i++)b(x-11+i*5,y-10,3,6,cream);
  if(editing)txt(to_string(a.price),x,y+3,1,white);
  break;
 }
 case Sidewalk:box(x-16,y-16,32,32,planColor(t),0x868493,1);break;
 case Crosswalk:for(int i=-14;i<16;i+=6)k.r(-11,i,22,3,white);break;
 case BikeLane:k.r(-16,-16,32,32,planColor(t));k.r(-10,-1,20,2,white);break;
 case Parking:k.r(-16,-16,32,32,road);k.r(-16,-16,32,2,cream);k.r(-16,-16,2,32,cream);txt("P",x,y,2,cream);break;
 case OneWay:k.r(-11,-2,18,4,cream);for(int i=0;i<8;i++)k.r(4+i,i-8,1,17-i*2,cream);break;
 case SpeedLimit:box(x-15,y-15,15,12,white,ink,1);txt(to_string(a.price*10),x-8,y-9,1,ink);break;
 case StopSign:disk(x+8,y-8,8,red);txt("S",x+8,y-8,1,white);break;
 case TrafficLight:
  box(x+1,y-16,15,15,ink);
  b(x+3,y-10,11,3,greenLight(time,0)?mint:red);b(x+7,y-14,3,11,greenLight(time,1)?mint:red);break;
 default:decor(t,a.p,time);
 }
}
void decor(int type,V p,double t){
 if(!visible(p))return;
 bool wasPlaced=drawingPlacedNature;drawingPlacedNature=true;
 int x=p.x,y=p.y;
 switch(type){
 case Cyclist:case CycleCop:case MotorRider:case MotorCop:drawRider(type,p,0,0);break;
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
 case Pine:if(storySwamp(p))swampTree(p);else pineCanopy(x,y,23);break;
 case Rock:disk(x,y,13,0x6c7073);disk(x-3,y-4,8,0x98968d);break;
 case TownBuilding:box(x-16,y-16,32,32,0x9d8276,ink,1);b(x-12,y-11,24,2,cream);break;
 default:label(type==Dealer?"K  AUTO":"K  TOW",p,type==Dealer?mint:gold);
 }
 drawingPlacedNature=wasPlaced;
}
U editorGround(V p){
 if(p.x>=0&&p.y>=0&&p.x<MX&&p.y<MY&&paintedRoadEdits.count(terrainKey(p)))return road;
 if(terrainOnly)if(int color=terrainImage.get(terrainKey(p)))return inkColors[color];
 if(worldWiped||terrainOverride(p)==1)return 0xc0b47c;
 U mapColor;
 if(terrainOnly&&countyBase==CountyBase::Reference&&imageGroundPixel(p,mapColor))return mapColor;
 V q=terrainOnly?terrainSource(p):p;
 if(q.y<shoreY)return mainlandGround(q);
 auto tile=terrainOnly?sourceTile(q):terrain(p);
 if(tile.street)return road;
 if(tile.soil==Wetland||tile.soil==Reed)return 0x607f4d;
 return tile.soil==Key?0xd8c18d:0x98a56c;
}
bool visualLand(V p){
 if(p.x<0||p.y<0||p.x>=MX||p.y>=MY)return false;
 if(!terrainOnly)return land(p);
 if(paintedRoadEdits.count(terrainKey(p)))return true;
 int edited=terrainOverride(p);
 if(edited>=0)return edited!=0;
 return !worldWiped&&naturalLand(p);
}
bool imageBackground(V p,U &color){
 return terrainOnly&&countyBase==CountyBase::Reference&&!worldWiped&&
  p.x>=0&&p.y>=0&&p.x<MX&&p.y<MY&&terrainOverride(p)<0&&
  !paintedRoadEdits.count(terrainKey(p))&&imageGroundPixel(p,color);
}
 void editorScene(Game &g){
  origin();fill(buf.begin(),buf.end(),oceanColor());
  double scale=g.editorScale();
  int stride=(terrainOnly&&countyBase==CountyBase::Reference&&!imageMap.pixels.empty())||
   (g.editZoom>=4&&g.editZoom<=5)?1:3;
  for(int y=40;y<458;y+=stride)for(int x=184;x<744;x+=stride){
   V p=g.camera+(V{x+stride*.5,y+stride*.5}-center)*(1/scale);
   U color;
   if(imageBackground(p,color)){
    b(x,y,stride,stride,color);
   }else if(visualLand(p)){
    b(x,y,stride,stride,editorGround(p));
   }
  }
  if(terrainOnly&&terrainImage.painted&&g.editZoom>5){
   int step=1<<(g.editZoom-5);
   int x0=int(round(center.x-g.camera.x*scale)),y0=int(round(center.y-g.camera.y*scale));
   for(int y=max(40,y0);y<min(458,y0+(terrainHeight()+step-1)/step);y++){
    auto &row=terrainImage.overviewRow(y-y0,step);
    for(int x=max(184,x0);x<min(744,x0+int(row.size()));x++){
     int color=row[x-x0];
     V p=g.camera+(V{double(x),double(y)}-center)*(1/scale);
     if(color&&!paintedRoadEdits.count(terrainKey(p)))buf[y*W+x]=inkColors[color];
    }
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
  if(g.layerShown(RoadPaint))drawNetworkRoads(g.camera,scale);
  for(auto &a:g.draft)if(a.type!=WorldWipe&&!terrainProp(a.type)&&a.type!=RoadPaint&&a.type!=ClearNature&&g.layerShown(a.type)){
   if(markingTool(a.type))continue;
   V p=point(a.p);if(p.x<180||p.x>748||p.y<36||p.y>462)continue;
   U c=studioTool(a.type)?finishes[a.price-1]:a.type>=Cyclist?planColor(a.type):a.type==TownBuilding?
    (terrainOnly&&countyBase==CountyBase::Reference&&!imageGround.pixels.empty()?referenceRoofColor(a.price):0x9d8276):a.type<=Paving?array<U,4>{0x619e6b,0xffdf97,road,0xb1a299}[a.type]:
    g.propLayer(a.type)==1?0x34795b:g.propLayer(a.type)==2?cream:pink;
   bool referenceNature=terrainOnly&&countyBase==CountyBase::Reference&&!imageGround.pixels.empty()&&
    (a.type==Palm||a.type==Pine||a.type==Bush);
   if(referenceNature)c=a.type==Palm?0x356e39:a.type==Pine?0x275b31:0x306637;
   if((a.type==TownBuilding||referenceNature)&&scale<=1./32&&terrainOnly&&countyBase==CountyBase::Reference&&!imageGround.pixels.empty())
    b(int(p.x),int(p.y),1,1,c);
   else{int r=max(1,int(16*scale));b(p.x-r,p.y-r,r*2,r*2,c);}
  }
  if(g.layerShown(RoadPaint)&&(!terrainOnly||countyBase!=CountyBase::Reference||g.editZoom<4))drawNetworkMarkings(g.camera,scale);
  if(terrainOnly&&countyBase==CountyBase::Reference&&!imageGround.pixels.empty()&&!worldWiped&&g.editZoom>=8&&g.editZoom<=10){
   auto caption=[&](double x,double y,const string &text,U color=white){
    V p=point(imageMapOrigin()+V{x*imageScale,y*imageScale});
    if(p.x<220||p.x>710||p.y<53||p.y>445)return;
    txt(text,p.x+1,p.y+1,1,ink);txt(text,p.x,p.y,1,color);
   };
   auto shield=[&](double x,double y,const string &number){
    V p=point(imageMapOrigin()+V{x*imageScale,y*imageScale});
    if(p.x<195||p.x>730||p.y<50||p.y>448)return;
    box(p.x-8,p.y-7,16,14,0x24528c,white,1);b(p.x-7,p.y-6,14,3,red);
    txt(number,p.x,p.y+2,1,white);
   };
   caption(222,207,"MANGROVE");caption(222,224,"COVE");
   caption(725,302,"PEN CITY");caption(463,383,"EVERGLADES",cream);
   caption(481,711,"CAYO VISTA");
   shield(450,197,"75");shield(656,100,"95");shield(657,352,"95");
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
 if(g.view==8){for(auto &a:g.draft)if(g.layerShown(a.type))planArt(a,t,true);}
 else for(auto &a:world.objects)planArt(a,t,false);
 for(int id:{0,1})if(visible(routines[id][4].p,30))label(id?"BLUE ROOM":"PALM COURT",routines[id][4].p,pink);
 decor(Dealer,lot,t);decor(Chop,yard,t);for(auto p:pads)decor(Helipad,p,t);
 if(g.s.motors.accepted)label("LOOKOUT",g.s.motors.meet-V{0,46},gold);
}
void brushIcon(int type,int x,int y){
 if(int color=terrainInk(type)){box(x-19,y-15,38,30,inkColors[color],cream,1);return;}
 if(networkTool(type)){
  box(x-17,y-15,34,30,type==RoadDirt?0x985e3f:road);
  if(type!=RoadDirt)for(int j=-12;j<15;j+=8)b(x+j,y,5,2,gold);
  return;
 }
 if(markingTool(type)){
  box(x-17,y-15,34,30,road);
  if(type==MarkClear)txt("X",x,y,2,pink);
  else b(x-13,y-1,26,3,type==MarkYellow?gold:white);
  return;
 }
 if(studioTool(type)){studioArt({type,{double(x),double(y)},0,type==PhoneBooth?6:5});return;}
 if(type==LandPaint||type==WaterPaint||type==RoadPaint||type==ClearNature){
  box(x-16,y-16,32,32,type==WaterPaint?0x158aa6:type==LandPaint?0xc0b47c:type==RoadPaint?road:0x517b52);
  if(type==RoadPaint)for(int i=-12;i<15;i+=10)b(x+i,y-1,6,2,gold);
  if(type==ClearNature)txt("X",x,y,2,cream);
  return;
 }
 if(type==Dealer||type==Chop){txt(type==Dealer?"AUTO":"TOW",x,y,2,gold);return;}
 if(type==Palm||type==Pine||type==Lamp||type==Helipad||actorTool(type)){
  // Render oversized sprites once, away from the live map, then fit them into a card.
  static array<vector<U>,ToolsCount> icons;
  auto &icon=icons[type];
  if(icon.empty()){
   vector<U> scratch(W*H,ink);buf.swap(scratch);
   planArt({type,center},0,true);
   int scale=type==CityBus?3:2;
   for(int j=-17;j<17;j++)for(int i=-20;i<20;i++)
    icon.push_back(buf[(H/2+j*scale)*W+W/2+i*scale]);
   buf.swap(scratch);
  }
  for(int j=0;j<34;j++)copy_n(icon.begin()+40*j,40,buf.begin()+(y-17+j)*W+x-20);
  return;
 }
 planArt({type,{double(x),double(y)}},0,true);
}
void studioCatalogue(Game &g){
 b(0,0,W,40,ink);
 for(int i=0;i<int(size(categories));i++){
  int x=i*tabWidth;bool active=i==g.catalogue;
  bool hover=g.mouse.at.y<40&&g.mouse.at.x>=x&&g.mouse.at.x<x+tabWidth;
  b(x+1,3,tabWidth-2,33,active?mint:hover?road:deep);
  txt(categories[i],x+tabWidth/2,20,1,active?ink:cream);
  if(active)b(x+6,35,tabWidth-12,2,gold);
 }
 b(0,40,184,418,deep);
 box(4,43,145,27,ink,g.typing?mint:road,1);
 txt(g.typing?g.filter+"|":g.filter.empty()?"/ SEARCH ALL":g.filter,12,56,1,g.typing?mint:cream,-1);
 b(151,43,29,27,road);txt("X",165,56,1,cream);
 auto list=g.palette();
 if(list.empty()){
  txt(g.catalogue==favoriteTab?"NO FAVORITES":"NO MATCHES",92,134,2,gold);
  txt(g.catalogue==favoriteTab?"USE + ON ANY CARD":"CLEAR SEARCH WITH X",92,161,1,cream);
 }
 if(g.terrainPanel())for(int i=0;i<int(list.size());i++){
  int type=list[i],x=i%2*cardWidth,y=cardTop+i/2*groundHeight;
  U color=inkColors[terrainInk(type)];
  box(x+3,y+1,cardWidth-6,groundHeight-2,color,type==g.brush?mint:road,type==g.brush?3:1);
  txt(brushes[type],x+46,y+groundHeight/2+3,1,ink);
  txt(brushes[type],x+45,y+groundHeight/2+2,1,cream);
  b(x+75,y+3,13,11,g.favorites[type]?gold:deep);
  txt(g.favorites[type]?"-":"+",x+81,y+8,1,g.favorites[type]?ink:cream);
 }
 else for(int i=0;i<cardCount&&g.paletteTop+i<int(list.size());i++){
  int type=list[g.paletteTop+i],x=i%2*cardWidth,y=cardTop+i/2*cardHeight;
  bool hover=g.mouse.at.x>=x&&g.mouse.at.x<x+cardWidth&&g.mouse.at.y>=y&&g.mouse.at.y<y+cardHeight;
  bool active=type==g.brush;
  box(x+3,y+1,cardWidth-6,cardHeight-3,ink,active?mint:hover?ice:road,active?2:1);
  brushIcon(type,x+43,y+21);
  b(x+70,y+4,16,15,g.favorites[type]?gold:deep);
  txt(g.favorites[type]?"-":"+",x+78,y+11,1,g.favorites[type]?ink:cream);
  txt(brushes[type],x+46,y+47,1,active?mint:cream);
 }
 if(g.terrainPanel()){
  auto button=[&](int y,string name,U color){
   b(4,y,176,31,color);txt(name,92,y+15,1,color==road?cream:ink);
  };
  button(310,"PENCIL / 1 CELL",!g.bucket&&g.editMode==EditPaint&&!g.brushRadius?mint:road);
  button(345,"BUCKET FILL",g.bucket?mint:road);
  button(380,"WIPE MAP",pink);
  if(worldWiped)button(417,"RESTORE ORIGINAL",road);
  return;
 }
 for(int i=0;i<2;i++)b(4+92*i,425,84,28,road);
 txt("< PREV",46,439,1,g.paletteTop?cream:0x9292a6);
 txt("NEXT >",138,439,1,g.paletteTop+cardCount<int(list.size())?cream:0x9292a6);
}
void studioInspector(Game &g){
 auto a=g.activeProp();
 b(752,389,200,2,road);
 txt(brushes[a.type],755,407,1,gold,-1);
 txt(g.hasSelection()?"SELECTED":"BRUSH",947,397,1,ice,1);
 if(networkTool(g.brush)){
  if(g.editMode==EditPaint){
   b(753,421,95,30,road);b(854,421,96,30,road);
   txt("FINISH",800,436,1,cream);txt("CANCEL",902,436,1,cream);
  }else txt(g.editMode==EditErase?"CLICK WHOLE ROAD / U UNDO":"DRAG POINT / X DELETE",851,436,1,cream);
  return;
 }
 if(studioTool(a.type)){
  b(870,402,80,19,road);txt("ROTATE "+to_string(90*a.owner),910,411,1,cream);
  for(int i=0;i<9;i++)box(753+22*i,426,21,26,finishes[i],i+1==a.price?white:ink,i+1==a.price?3:1);
  return;
 }
 if(a.type==SpriteCar){
  b(753,402,110,19,road);txt("BROWSE MODELS",808,411,1,cream);
  b(870,402,80,19,road);txt("ROTATE "+to_string(90*a.owner),910,411,1,cream);
  b(753,421,95,30,road);b(854,421,96,30,road);
  txt("- MODEL "+to_string(a.price),800,436,1,cream);
  txt("+ MODEL "+to_string(a.price),902,436,1,cream);return;
 }
 if(directionalTool(a.type)){
  b(753,421,197,30,road);txt(string("ROTATE  ")+array{"EAST","SOUTH","WEST","NORTH"}[a.owner],851,436,1,cream);return;
 }
 string value;
 if(a.type==SpeedLimit)value="LIMIT "+to_string(a.price*10);
 else if(floorCountTool(a.type))value="FLOORS "+to_string(a.price);
 else if(radiusTool(a.type))value="RANGE "+to_string(a.price*128);
 else if(a.type==FuelPoint)value="FUEL/$ "+to_string(a.price);
 if(value.empty()){txt(g.hasSelection()?"X DELETE  P SAMPLE":"2 SELECT OBJECT",851,436,1,cream);return;}
 b(753,421,95,30,road);b(854,421,96,30,road);
 txt("-  "+value,800,436,1,cream);txt("+  "+value,902,436,1,cream);
}
void brushFootprint(Game &g,V q){
 U color=g.editMode==EditErase?pink:g.brush==WaterPaint?ice:mint;
 double scale=g.editorScale(),cellSize=TerrainCell*scale;
 int radius=g.brushRadius;
 V middle=(q-g.camera)*scale+center;
 auto inside=[&](int x,int y){
  V p=q+V{x*32.,y*32.};
  return x*x+y*y<=radius*radius&&p.x>=0&&p.y>=0&&p.x<MX&&p.y<MY;
 };
 for(int y=-radius;y<=radius;y++){
  int r=int(sqrt(radius*radius-y*y));
  int above=abs(y-1)<=radius?int(sqrt(radius*radius-(y-1)*(y-1))):-1;
  int below=abs(y+1)<=radius?int(sqrt(radius*radius-(y+1)*(y+1))):-1;
  int left=max(-r,int(ceil(-q.x/32.))),right=min(r,int(floor((MX-1-q.x)/32.)));
  if(!inside(0,y))continue;
  int inner=(inside(0,y-1)&&inside(0,y+1))?min(above,below):-1;
  for(int x=left;x<=right;x++){
   if(x>left&&x<right&&abs(x)<=inner){x=min(right-1,inner);continue;}
   if(!inside(x,y))continue;
   int left=round(middle.x+(x-.5)*cellSize),right=round(middle.x+(x+.5)*cellSize);
   int top=round(middle.y+(y-.5)*cellSize),bottom=round(middle.y+(y+.5)*cellSize);
   if(!inside(x-1,y))b(left,top,1,bottom-top+1,color);
   if(!inside(x+1,y))b(right,top,1,bottom-top+1,color);
   if(!inside(x,y-1))b(left,top,right-left+1,1,color);
   if(!inside(x,y+1))b(left,bottom,right-left+1,1,color);
  }
 }
 if(!g.editZoom&&g.editMode==EditPaint&&studioTool(g.brush))
  studioArt({g.brush,middle,g.brushFacing,g.finish});
 if(!g.editZoom&&g.editMode==EditPaint&&g.brush==SpriteCar)
  planArt({SpriteCar,middle,g.operatorId,g.vehicleSprite},0,true);
}
void brushSizeTag(Game &g){
 int diameter=2*g.brushRadius+1;
 string text=to_string(diameter)+(diameter==1?" CELL / ":" CELLS / ")+to_string(diameter*TerrainCell)+" U";
 int w=width(text,1)+12,x=g.mouse.at.x+16,y=g.mouse.at.y+16;
 if(x+w>=744)x=int(g.mouse.at.x)-w-16;
 if(y+19>=458)y=int(g.mouse.at.y)-35;
 box(x,y,w,19,ink,g.editMode==EditErase?pink:mint,1);
 txt(text,x+6,y+9,1,white,-1);
}
void editorBounds(Game &g){
 if(!terrainOnly)return;
 origin();
 double scale=g.editorScale();
 int x0=clamp(int(ceil(center.x+(mapArea.x-g.camera.x)*scale)),184,744);
 int x1=clamp(int(ceil(center.x+(mapArea.x+mapArea.w-g.camera.x)*scale)),184,744);
 int y0=clamp(int(ceil(center.y+(mapArea.y-g.camera.y)*scale)),40,458);
 int y1=clamp(int(ceil(center.y+(mapArea.y+mapArea.h-g.camera.y)*scale)),40,458);
 constexpr U outside=0x252137;
 b(184,40,560,y0-40,outside);b(184,y1,560,458-y1,outside);
 b(184,y0,x0-184,y1-y0,outside);b(x1,y0,744-x1,y1-y0,outside);
 if(x0>184&&x0<744)b(x0,y0,1,y1-y0,gold);
 if(x1>184&&x1<744)b(x1-1,y0,1,y1-y0,gold);
 if(y0>40&&y0<458)b(x0,y0,x1-x0,1,gold);
 if(y1>40&&y1<458)b(x0,y1-1,x1-x0,1,gold);
}
void roadPreviewLine(V a,V z,int thickness,U color){
 V d=z-a;double lo=0,hi=1;
 auto clip=[&](double p,double q){
  if(abs(p)<1e-9)return q>=0;
  double t=q/p;
  if(p<0)lo=max(lo,t);else hi=min(hi,t);
  return lo<=hi;
 };
 double m=thickness*.5+2;
 if(clip(-d.x,a.x-(184-m))&&clip(d.x,744+m-a.x)&&
    clip(-d.y,a.y-(40-m))&&clip(d.y,458+m-a.y))
  line(a+d*lo,a+d*hi,thickness,color);
}
void builderPanel(Game &g){
 if(g.cityView){
  origin();g.cityStats();
  if(g.cityView==FlowView)for(auto [key,count]:g.trafficVisits){
   V q{key%(MX/TerrainCell)*32.+16,key/(MX/TerrainCell)*32.+16};
   V p=(q-g.camera)*g.editorScale()+center;
   int r=max(1,int(14*g.editorScale()));
   b(p.x-r,p.y-r,r*2,r*2,count>=10?red:count>=4?gold:mint);
  }
  for(auto &a:g.draft){
   if(!g.layerShown(a.type)||a.type==WorldWipe)continue;
   V p=(a.p-g.camera)*g.editorScale()+center;
   if(g.cityView==ZoneView&&zoneTool(a.type)){
    int r=max(1,int(15*g.editorScale()));
    b(p.x-r,p.y-r,r*2,r*2,planColor(a.type));
   }
   if(g.cityView>=PowerView&&g.cityView<=SewerView){
    int n=g.cityView-PowerView;
    if(a.type==PowerLine+n||a.type==TownBuilding){
     auto entry=g.networks.find(terrainKey(a.p));
     bool supplied=entry!=g.networks.end()&&(entry->second&(8u<<n));
     int r=max(1,int(12*g.editorScale()));
     b(p.x-r,p.y-r,r*2,r*2,supplied?utilityColors[n]:pink);
    }else if(a.type==sources[n])disk(p.x,p.y,5,white);
   }
   if(g.cityView>=FireView&&g.cityView<=WasteView&&a.type==coverageSites[g.cityView-FireView]){
    int r=max(2,int(a.price*128*g.editorScale()));
    if(!visible(p,r))continue;
    for(int y=max(40,int(p.y)-r);y<=min(457,int(p.y)+r);y++){
     int w=int(sqrt(max(0.,r*r-(y-p.y)*(y-p.y))));
     for(int x=max(184,int(p.x)-w);x<=min(743,int(p.x)+w);x++){
      auto &pixel=buf[y*W+x];pixel=mix(pixel,mint,60);
     }
    }
    disk(p.x,p.y,3,white);
   }
  }
 }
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
 editorBounds(g);
 V q=g.spot();
 bool insideMap=!terrainOnly||g.streetKey(q)>=0;
 if(g.layerShown(RoadPaint)&&networkTool(g.brush)){
  double scale=g.editorScale();
  auto screen=[&](V p){return (p-g.camera)*scale+center;};
  if(!g.roadDraftNodes.empty()){
   RoadPath preview{g.roadDraftKind,g.roadDraftNodes};
   if(g.editCanvas()&&insideMap)preview.nodes.push_back(g.snapRoadPoint(q));
   auto points=roadCurve(preview);
   for(size_t i=1;i<points.size();i++){
    V a=screen(points[i-1]),z=screen(points[i]);
    vice_road_detail::drawSurfaceSegment(points[i-1],points[i],roadWidth(preview.kind),g.camera,scale,networkRoadColor(preview.kind));
    roadPreviewLine(a,z,1,mint);
   }
   for(V p:g.roadDraftNodes){
    V s=screen(p);if(s.x>=184&&s.x<744&&s.y>=40&&s.y<458)box(s.x-4,s.y-4,9,9,mint,ink,1);
   }
  }
  if(g.editMode==EditSelect)for(size_t i=0;i<roadPaths.size();i++)for(V p:roadPaths[i].nodes){
   V s=screen(p);if(s.x>=184&&s.x<744&&s.y>=40&&s.y<458)box(s.x-4,s.y-4,9,9,int(i)==g.roadSelected?gold:mint,ink,1);
  }
 }
 if((g.editCanvas()&&insideMap)||g.cityConfirm){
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
  else if(g.bucket)preview(q,inkColors[terrainInk(g.brush)]);
  else if(networkTool(g.brush)&&g.editMode==EditPaint)preview(q,mint);
  else if(networkTool(g.brush)&&g.editMode==EditErase)preview(q,pink);
  else if(g.editMode==EditPaint||g.editMode==EditErase)brushFootprint(g,q);
  else if(g.editMode==EditPolygon){
   auto screen=[&](V p){return (p-g.camera)*g.editorScale()+center;};
   for(size_t i=1;i<g.editPolygon.size();i++)line(screen(g.editPolygon[i-1]),screen(g.editPolygon[i]),2,gold);
   if(!g.editPolygon.empty())line(screen(g.editPolygon.back()),screen(q),2,mint);
   preview(q,gold);
  }
  else if(g.editMode==EditBlock){
   if(g.editAnchorSet){
    V a=(g.editAnchor-g.camera)*g.editorScale()+center,z=(q-g.camera)*g.editorScale()+center;
    line(a,{z.x,a.y},2,gold);line({z.x,a.y},z,2,gold);line(z,{a.x,z.y},2,gold);line({a.x,z.y},a,2,gold);
   }else{
    if(g.blockCopy.empty())preview(q,mint);
    for(auto &a:g.blockCopy)preview(q+a.p,mint);
    for(auto &run:g.blockInk){
     preview(q+run.start,mint);
     if(run.length>1)preview(q+run.start+run.step*(run.length-1),mint);
    }
   }
  }
  else if(g.editAnchorSet){
   auto cells=g.shapeCells(q);
   for(auto p:cells)preview(p,gold);
  }else preview(q,gold);
  origin();
 }
 if(!g.editCanvas()&&g.brushPreviewSet&&!g.bucket&&!networkTool(g.brush)&&!g.paintPrompt()&&!g.cityConfirm&&!g.wipeConfirm&&!g.importConfirm&&
    (g.editMode==EditPaint||g.editMode==EditErase)){
  brushFootprint(g,g.brushPreview);
 }
 if(g.editMode==EditSelect&&g.hasSelection()&&g.layerShown(g.draft[g.selected].type)){
  V p=(g.draft[g.selected].p-g.camera)*g.editorScale()+center;
  int r=max(3,int(16*g.editorScale()));
  for(int d:{-r,r}){b(p.x-r,p.y+d,2*r+1,1,gold);b(p.x+d,p.y-r,1,2*r+1,gold);}
 }
 if(g.outlineGuide){
  for(unsigned i=0;i<size(parrotCoveOutline);i++){
   V a=((terrainOnly?terrainWorld(parrotCoveOutline[i]):parrotCoveOutline[i])-g.camera)*g.editorScale()+center;
   V z=((terrainOnly?terrainWorld(parrotCoveOutline[(i+1)%size(parrotCoveOutline)]):parrotCoveOutline[(i+1)%size(parrotCoveOutline)])-g.camera)*g.editorScale()+center;
   line(a,z,2,mint);
  }
 }
 if(terrainOnly){
  V start=g.startSet?g.playStart:referenceCanvas()?imageMapOrigin()+V{560,213}*imageScale:g.me().p;
  V p=(start-g.camera)*g.editorScale()+center;
  if(p.x>=194&&p.x<734&&p.y>=50&&p.y<448){
   disk(p.x,p.y,7,ink);disk(p.x,p.y,5,gold);
   txt("START",p.x,p.y-13,1,gold);
  }
 }
 studioCatalogue(g);
 b(744,40,216,418,deep);txt("TOOLS",760,56,2,mint,-1);
 for(int i=0;i<EditModes;i++){
  int y=toolTop+i*toolHeight+toolHeight/2;
  U accent=i==EditErase?pink:gold;
  bool active=!g.bucket&&g.editMode==i;
  b(752,y-11,200,22,active?accent:road);
  txt(to_string(i+1)+"  "+editModes[i],762,y,2,active?ink:i==EditErase?pink:cream,-1);
 }
 txt("LAYERS   H TOGGLE",760,295,1,mint,-1);
 for(int i=0;i<4;i++){
  int y=315+i*20;bool shown=g.editVisible&(1u<<i);
  if(g.editLayer==i)b(752,y-10,200,20,road);
  txt(string(shown?"O  ":"-  ")+editLayers[i],762,y,2,g.editLayer==i?gold:shown?cream:0x76778c,-1);
 }
 studioInspector(g);
 b(0,458,W,82,ink);
 txt(g.editStatus,14,471,1,gold,-1);
 txt("RIGHT DRAG PAN   WHEEL ZOOM   F12 RETURN",580,471,1,ice);
 if(terrainOnly){
  bool hover=g.startButton.covers(g.mouse.at);
  box(g.startButton.x,g.startButton.y,g.startButton.w,g.startButton.h,g.placingStart?gold:road,gold,1);
  txt("SET START",803,470,1,g.placingStart||hover?white:cream);
 }
 txt(to_string(int(q.x))+" / "+to_string(int(q.y)),946,471,1,cream,1);
 if(g.cityView){
  string overlay="ZONING";
  if(g.cityView==FlowView)overlay="LAST TRAFFIC  GREEN 1+  GOLD 4+  RED 10+";
  else if(g.cityView>=FireView)overlay=string(brushes[coverageSites[g.cityView-FireView]])+" COVERAGE";
  else if(g.cityView>=PowerView){
   int n=g.cityView-PowerView;
   overlay=string(brushes[PowerLine+n])+" "+to_string(g.connectedBuildings[n])+"/"+to_string(g.buildingCount)+" LINKED  PINK OFFLINE";
  }
  txt(overlay+"   CAPACITY "+to_string(g.residents)+" RESIDENTS / "+to_string(g.jobs)+" JOBS   TAB NEXT VIEW",14,486,1,ice,-1);
 }else if(terrainOnly)txt("G SWITCH BASE: "+string(countyBaseName(countyBase))+"   / FIND   P SAMPLE   F REF   B IMPORT   E EXPORT",14,486,1,ice,-1);
 else txt("TAB CITY VIEWS   Y BUILD ZONES   / FIND   P SAMPLE   Z CITY Q PLACE   F REF   B IMPORT   E EXPORT   ESC DISCARD",14,486,1,ice,-1);
 if(networkTool(g.brush))
  txt(g.editMode==EditErase?"BULLDOZE / CLICK REMOVES WHOLE ROAD / U UNDO":string(brushes[g.brush])+" / DRAG AND RELEASE TO BUILD / SELECT DRAGS POINTS",14,500,1,cream,-1);
 else txt(string(g.editMode==EditErase?"BULLDOZE":brushes[g.brush])+" / "+to_string(g.brushRadius*64+32)+" UNITS / ZOOM 1:"+to_string(1<<g.editZoom)+" / "+to_string(terrainImage.painted)+" PAINTED CELLS / "+to_string(g.draft.size())+" OBJECTS",14,500,1,cream,-1);
 txt(worldWiped?"0 RESTORE MAP":"0 WIPE MAP",946,500,1,pink,1);
 for(int i=0;i<int(size(studioActions));i++){
  int x=i*actionWidth;
  bool hover=g.mouse.at.y>=510&&g.mouse.at.x>=x&&g.mouse.at.x<x+actionWidth;
  b(x+2,510,actionWidth-4,28,hover?gold:i>=8?mint:road);
  txt(studioActions[i],x+actionWidth/2,524,1,hover||i>=8?ink:cream);
 }
 if(g.wipeConfirm){
  box(130,130,700,280,ink,pink,4);
  if(wipedList(g.draft)&&!g.forceWipe){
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
  for(auto r:{g.confirmWipeButton,g.cancelWipeButton}){
   bool confirm=r.x==g.confirmWipeButton.x;
   U color=confirm?gold:mint;
   box(r.x,r.y,r.w,r.h,r.covers(g.mouse.at)?color:deep,color,2);
   txt(confirm?"Y  CONFIRM":"N / ESC  CANCEL",r.x+r.w/2,r.y+r.h/2,2,r.covers(g.mouse.at)?ink:color);
  }
 }
 if(g.paintPrompt()){
  shade(98);
  box(172,174,616,192,ink,gold,3);
  if(g.fillJob.target){
   auto &job=g.fillJob;
   txt(!job.seeds.empty()?"CHECKING FILL...":job.edge?"FILL REACHES THE MAP EDGE":"FILL UNDER OBJECTS?",480,208,2,gold);
   txt(to_string(job.count)+" CELLS"+(job.obstacle?" / OVERLAPS OBJECTS":""),480,245,2,cream);
   txt(job.edge?"CHECK YOUR OUTLINE FOR GAPS. CANCEL TO KEEP THE MAP UNCHANGED.":"CANCEL TO KEEP THE MAP UNCHANGED.",480,269,1,ice);
  }else{
   txt(g.pendingErase?"REMOVE LAND UNDER OBJECTS?":g.brush==WaterPaint||waterInk(terrainInk(g.brush))?"PAINT WATER UNDER OBJECTS?":"PAINT ROAD UNDER OBJECTS?",480,208,2,gold);
   txt("THIS EDIT OVERLAPS A ROAD OR PLACED OBJECT.",480,245,2,cream);
   txt("CANCEL SKIPS THE PENDING PAINT. YOUR EARLIER WORK STAYS.",480,269,1,ice);
  }
  auto button=[&](Rect r,string text,U color){
   bool hover=r.covers(g.mouse.at);
   box(r.x,r.y,r.w,r.h,hover?color:deep,color,2);
   txt(text,r.x+r.w/2,r.y+r.h/2,2,hover?ink:color);
  };
  if(g.fillJob.seeds.empty())button(g.acceptPaint,"Y  APPLY",gold);
  button(g.cancelPaint,"N / ESC  CANCEL",mint);
 }
 if(g.vehicleBrowser){
  shade(150);box(150,55,660,405,ink,mint,3);
  txt("CHOOSE A CITY VEHICLE",480,78,2,mint);
  txt("CLICK A MODEL / ARROWS CHANGE PAGE / ESC CLOSE",480,99,1,cream);
  for(int i=0;i<24;i++){
   int model=g.vehiclePage*24+i+1;
   if(model>int(citySpriteCount))break;
   int x=168+(i%6)*104,y=110+(i/6)*72;
   bool active=model==g.activeProp().price;
   box(x+2,y+2,100,68,deep,active?gold:road,active?2:1);
   vehicle({V{double(x+52),double(y+30)},0,0,0xe9864d,100+int(cityModelOffset)+model},false,false);
   txt(to_string(model),x+52,y+58,1,active?gold:cream);
  }
  box(168,410,182,38,road);txt("< PREVIOUS",259,429,1,cream);
  box(390,410,180,38,road);txt("CLOSE",480,429,1,cream);
  box(610,410,182,38,road);txt("NEXT >",701,429,1,cream);
  txt("PAGE "+to_string(g.vehiclePage+1)+" / "+to_string((int(citySpriteCount)+23)/24),480,452,1,gold);
 }
 if(g.editCanvas()&&!g.paintPrompt()&&!g.vehicleBrowser){
  if(!insideMap){
   box(int(g.mouse.at.x)+12,int(g.mouse.at.y)+12,100,19,ink,pink,1);
   txt("OUTSIDE MAP",int(g.mouse.at.x)+18,int(g.mouse.at.y)+21,1,white,-1);
  }else if(!g.bucket&&!networkTool(g.brush)&&(g.editMode==EditPaint||g.editMode==EditErase)&&!g.panHeld&&!g.cityConfirm&&!g.wipeConfirm&&!g.importConfirm&&g.pendingWater.empty())
    brushSizeTag(g);
  cursor(g);
 }
 else{
  int x=g.mouse.at.x,y=g.mouse.at.y;
  for(int i=0;i<15;i++){
   b(x,y+i,1+i/2,1,ink);
   if(i>2&&i<14)b(x+1,y+i,i/2-1,1,white);
  }
 }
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
