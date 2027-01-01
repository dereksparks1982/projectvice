#pragma once
ReferenceImage vehicleAtlas;
ReferenceImage cityVehicleAtlas;
int vehiclePalette(U color){
 const U shades[]={0x303030,0x3569a0,0x4c8b49,0xb63e3e,0xe3c73c};
 int best=0,distance=INT_MAX;
 for(int i=0;i<5;i++){
  int r=int((color>>16)&255)-int((shades[i]>>16)&255);
  int g=int((color>>8)&255)-int((shades[i]>>8)&255);
  int b=int(color&255)-int(shades[i]&255),d=r*r+g*g+b*b;
  if(d<distance){distance=d;best=i;}
 }
 return best;
}
void playerLights(Game &g){
 bool car=g.inVehicle();
 if(car?!g.headlightsOn:!g.flashlightOn)return;
 V p=g.me().p;double angle=g.mounted>=0?g.parking[g.mounted].angle:g.me().a;
 double reach=car?240:160;
 for(double distance=24;distance<reach;distance+=24){
  V at=p+dir(angle)*distance;
  if(!(terrainOnly?g.sightLine(p,at):g.clear(p,at)))break;
  glow(at,int(10+distance*.18),cream,int(64*(1-distance/reach)));
 }
}
void vehicle(const Car&a,bool flash,bool night){
 if(!visible(a.p))return;
 Stamp t(a.p,a.a);U f=a.color;auto r=[&](int x,int y,int w,int h,U c){t.r(x,y,w,h,c);};
 if(a.type>=106&&a.type<=100+int(cityModelOffset+citySpriteCount)&&
    cityVehicleAtlas.width==512&&cityVehicleAtlas.height==128){
  int index=a.type-106,ox=(index%16)*32,oy=(index/16)*16;
  bool reverse=citySpriteFacesLeft(index+1);
  for(int y=0;y<16;y++)for(int x=0;x<32;x++){
   U pixel=cityVehicleAtlas.pixels[(oy+(reverse?15-y:y))*512+ox+(reverse?31-x:x)];
   if(pixel!=0xff00ff)r(x*2-32,y*2-16,2,2,pixel);
  }
  if(night)for(int i:{-1,1})glow(a.p+dir(a.a)*57+dir(a.a).left()*(i*12),33,cream,42);
  return;
 }
 if(a.type>=101&&a.type<=105&&vehicleAtlas.width==160&&vehicleAtlas.height==80){
  int ox=(a.type-101)*32,oy=vehiclePalette(f)*16;
  for(int y=0;y<16;y++)for(int x=0;x<32;x++){
   U pixel=vehicleAtlas.pixels[(oy+y)*160+ox+x];
   if(pixel!=0xff00ff)r(x*2-32,y*2-16,2,2,pixel);
  }
  return;
 }
 if(a.type==Dozer){
  for(int y:{-17,10}){r(-28,y,57,8,ink);r(-24,y+2,49,4,0x645b4b);}
  r(-25,-12,48,24,0xd9a329);r(-8,-9,21,18,0x805f3b);r(-3,-7,15,14,ice);
  r(27,-23,8,46,ink);r(31,-21,5,42,gold);return;
 }
 if(a.type==Excavator){
  for(int y:{-17,10}){r(-28,y,57,8,ink);r(-24,y+2,49,4,0x645b4b);}
  r(-24,-11,40,22,0xd88a34);r(-4,-15,22,30,0xa76331);r(0,-11,14,13,ice);
  r(14,-5,35,9,gold);r(44,-5,18,8,ink);r(57,-8,11,15,0xb36d31);return;
 }
 if(bike(a.type)){
  bool police=a.type==PoliceBike;
  for(int v:{-26,14}){r(v,-5,14,11,ink);r(v+2,-2,10,4,0x6c7789);}
  r(-18,-8,38,16,ink);r(-16,-6,32,12,police?white:f);
  r(-14,-5,14,10,deep);r(10,-13,4,26,ink);r(18,-4,5,8,cream);
  if(police){r(-18,-12,9,8,flash?ice:blue);r(-18,5,9,8,flash?red:pink);}
  return;
 }
 r(-31,-11,71,33,0x272640);
 for(int j:{-24,15})r(j,-18,11,36,0x110f21);
 r(-35,-16,70,32,ink);r(-32,-13,64,26,f);r(-30,-13,56,3,mix(f,white,118));r(-28,10,58,3,dim(f,185));
 r(-21,-13,41,26,ink);r(-18,-10,35,20,0x34536e);r(12,-10,4,15,0x75acb4);r(-13,-12,24,24,ink);r(-11,-10,20,20,f);r(-11,-9,20,2,mix(f,white,110));
 for(int j:{-10,5}){r(31,j,4,6,cream);r(-35,j,4,6,red);}
 if(a.type==Marlin){
  r(-37,-14,4,28,cream);r(34,-13,3,26,cream);
  for(int k:{-6,3}){r(17,k,16,3,deep);r(-30,k,9,3,deep);}
  r(21,-4,8,8,0x164984);r(27,-3,2,6,ice);r(-9,-9,16,18,0x263957);
 }
 if(a.type==ClassicCamaro){
  // Long hood, short deck, twin stripes and a little age in the paint.
  r(-35,-16,6,32,ink);r(-32,-14,3,28,dim(f,150));
  for(int k:{-6,3}){r(14,k,21,3,cream);r(-31,k,10,3,cream);}
  r(19,-3,9,6,dim(f,145));r(32,-12,3,24,ink);
  r(-27,9,6,3,0x8a5a3c);r(24,-12,4,2,0x8a5a3c);
 }
 if(a.type==1){r(-8,-7,14,14,ink);r(-6,-5,10,10,white);r(-2,-5,3,10,ink);}
 if(a.type==2){r(-7,-11,12,22,white);r(-5,-10,8,9,flash?pink:red);r(-5,1,8,9,flash?blue:ice);}
 if(a.type==3){r(-39,-15,43,30,ink);r(-35,-9,36,18,road);r(-34,-10,34,3,gold);r(-34,7,34,3,gold);r(-56,-4,52,9,deep);r(-49,-2,47,4,0xb7b2c1);r(1,-16,10,32,0xee7432);r(2,-14,8,8,flash?white:gold);r(2,5,8,8,flash?gold:white);}
 if(night)for(int i:{-1,1})glow(a.p+dir(a.a)*57+dir(a.a).left()*(i*12),33,cream,42);
}
void person(V p,U col,double a,double step,int skin=0,bool armed=false){
 if(!visible(p))return;
 Stamp t(p,a);int k=round(4*sin(step));U c=skin%2?0xbd6648:0xe7a576;
 b(p.x-6,p.y-6,19,22,0x3d364d);
 for(int i:{-1,1}){
  t.r(i*k-5,i*7-3,11,6,ink);t.r(i*k-2,i*7-2,7,4,white);
  if(!armed)t.r(-i*k-6,i*10-2,12,5,c);
 }
 t.r(-9,-10,17,20,ink);t.r(-7,-8,14,16,col);t.r(0,-5,8,10,c);t.r(-5,-6,10,12,skin==2?0x714630:ink);t.r(-3,-4,6,7,skin==2?0xbc7337:0x513449);
}
string clockstr(double t){
 int m=(1110+int(t*1.5))%1440;
 char a[20];snprintf(a,sizeof(a),"%02d:%02d",m/60,m%60);return a;
}
#include "fight_ui.hpp"
string regionalHint(Game&);
string activityText(Game &g){
 auto &p=g.me();auto &s=g.s;
 if(g.atHome())return "U  HOME GARAGE";
 if(g.nightOut())return "O  NIGHTLIFE";
 if(g.streetBootCar()>=0)return "F  SEARCH BOOT";
 if(p.car<0&&s.coast.streetHeld[s.active]>0&&g.nearService(Chop))return "F  SELL STREET CARGO";
 auto hint=regionalHint(g);if(!hint.empty())return hint;
 if(p.car>=0&&machine(g.car().type)){
  auto &u=s.machine[p.car];
  if(g.car().type==Dozer)return string("F/LMB  BLADE ")+(u.tool?"UP":"DOWN")+"   RMB DUMP   SPOIL "+to_string(u.spoil);
  return "F/LMB DIG   RMB DUMP   BUCKET "+to_string(u.spoil)+"/96";
 }
 if(g.atBoot())return "E CAR   L BOOT   C OUTFIT";
 if(g.shotgun())return "LMB  SHOOT   TAB  TAKE THE WHEEL";
 if(g.partnerWithRay()&&p.car>=0)return "TAB  SWAP SEATS   I  KIT FIRE";
 if(g.cruiserNear()>=0)return "E  TAKE CRUISER";
 if(p.car<0&&!g.scripted()){
  if(g.vendor())return g.vendor()==2?"F  CLINIC":"F  SUPPLIES";
  if((!g.partnerWithRay()&&(p.p-g.other().p).len()<55)||g.nearestPerson()>=0||(p.p-V{1238,873}).len()<32||
   ((s.tow==1||s.tow==3)&&(p.p-g.runner()).len()<39))return "F  TALK";
 }
 if(s.mystery==0&&s.time>=s.ringAt&&(p.p-g.booth()).len()<107)return "F  ANSWER";
 if(s.mystery==1&&(p.p-V{1458,1134}).len()<82)return "F  LOOK UNDER TABLE";
 if((p.p-lanes).len()<85&&p.car<0)return "F  BOWL WITH JO";
 if(s.tow==1&&(p.p-g.runner()).len()<230&&(p.car>=0||g.elapsed()>3))return p.car>=0?"F  OFFER A LIFT":"E  GET IN A CAR TO HELP";
 if(s.fare>=0&&s.guest==-1&&(p.p-targets[s.fare]).len()<112&&p.car>=0)return "F  PICK UP FARE";
 if((p.p-lanes).len()<103&&p.car<0)return "F  BOWL WITH JO";
 if(p.car<0&&g.nearest()>=0)return bike(s.cars[g.nearest()].type)?"E  RIDE MOTORCYCLE":"E  ENTER CAR";
 if(p.car>=0)return "E  EXIT   SPACE  BRAKE";
 return "SHIFT  RUN";
}
void meter(string n,int x,int y,int w,U col){b(x,y,w,32,0x1a0b33);b(x,y,w,2,0x45e6ff);b(x,y+30,w,2,0xff3fa4);txt(n,x+10,y+16,2,col,-1);}
#include "atlas.hpp"
#include "journey_ui.hpp"
void phone(Game &g){
 auto &p=g.me();auto &a=g.s;
 b(310,10,17,130,ink);b(315,10,6,120,0xa59899);box(270,48,420,456,0xd2bda1,ink,6);
 box(284,62,392,431,0xf3ddba,0xab927f,4);
 for(int i=0;i<9;i++)b(356+i*28,78,18,9,deep);
 box(302,106,356,113,0x152c34,deep,5);
 txt("PEN MOBILE    "+clockstr(a.time),320,135,2,mint,-1);
 txt(names[a.active]+"   "+g.money(p.money),320,166,2,mint,-1);
 txt("BANK "+g.money(g.bag().bank)+"  /  JO "+to_string(p.outings),320,193,2,mint,-1);
 int y=236;auto item=[&](string key,string v){box(300,y-17,42,28,road);txt(key,321,y,2,white);txt(v,355,y,2,ink,-1);y+=29;};
 item("1",p.job>=0?"CANCEL DELIVERY":"DELIVERY   +$140");
 item("2",p.outings>=3?"JO'S FREE CAB":"CALL JO");
 item("3","CITY MAP");
 item("4","CHECK ON "+names[1-a.active]);
 item("5","MISSING FREIGHT");
 item("6","RECOVER MY CAR");
 item("7","DEPOSIT UP TO $100");
 item("8","DRAW UP TO $100");
 item("9","PEN DAILY");
}
void help(Game&g){
 b(105,33,750,474,ink);b(105,33,9,474,pink);
 txt("RACE AND CHASE 9",145,79,4,cream,-1,true);txt("V0.0.13",810,79,2,pink,1);
 txt("PEN CITY   /   1976",145,127,2,mint,-1);
 const string lines[][2]={{"WASD / ARROWS","WALK OR DRIVE"},{"SHIFT / SPACE","RUN / BRAKE"},{"E / F","CAR / INTERACT"},{"TAB","SWITCH RAY AND KIT"},{"P / M","BRICK PHONE / MAP"},{"F5 / F9","SAVE / LOAD"},{"F11 / V","FULLSCREEN / AUDIO "+string(g.muted?"OFF":"ON")},{"R","RETURN TO HOME ON FOOT"}};
 int y=158;for(auto &v:lines){txt(v[0],145,y,2,gold,-1);txt(v[1],413,y,2,cream,-1);y+=27;}
 txt("MOUSE  ATTACK / ALT    WHEEL OR Q  WEAPONS",145,392,2,mint,-1);
 txt("Z FOCUS J RAGE X YIELD L BOOT K CARS U HOME F12 GM",145,417,2,gold,-1);
 b(143,435,674,2,road);txt("ESC  RESUME",145,470,2,mint,-1);txt("N  NEW GAME",474,470,2,gold);txt("Q  SAVE AND QUIT",812,470,2,cream,1);
}
void bowling(Game &g){
 b(212,52,536,436,ink);banner("LAST FRAME",480,106,pink,4);
 txt("JO VS "+names[g.s.active],480,164,2,mint);
 for(int n=0;n<10;n++){int x=309+38*n;U c=n<g.pins?road:cream;disk(x,223,11,c);b(x-5,202,11,22,c);b(x-6,207,13,5,n<g.pins?road:red);}
 if(g.pins<0){
  txt("TIME THE THROW",480,282);b(272,319,416,24,road);b(436,319,88,24,0x2e947f);b(468,319,24,24,gold);b(477+int(201*sin(g.aim)),310,6,42,white);
  txt("SPACE  ROLL",480,391,3,cream);txt("ESC  LEAVE",480,447,2,ice);
 }else{
  txt(g.pins==10?"STRIKE!":to_string(g.pins)+" PINS",480,288,4,gold);
  txt(g.pins==8?"TIE GAME":g.pins>8?"YOU BEAT JO":"JO GOT 8",480,343,2,cream);
  auto n=g.me().outings;
  txt(n==3?"JO'S FREE CAB UNLOCKED":n==1?"JO: YOU OWE ME A REMATCH.":n==2?"JO: I DRIVE NIGHTS.":"JO: NEED A RIDE? CALL ME.",480,393,2,mint);
  txt("SPACE  BACK TO THE STREET",480,447,2,ice);
 }
}
#include "police_ui.hpp"
#include "tale_ui.hpp"
#include "builder_ui.hpp"
void restartPanel(){
 b(146,173,668,194,ink);txt("RESTART IN BAYFRONT?",480,218,3,pink);
 txt("THE NEXT SAVE WILL REPLACE THIS RUN.",480,270);
 txt("ENTER  STORY   S  SANDBOX   ESC  BACK",480,325,2,mint);
}
// A wiped map draws from a whitelist so no built-in content can show through.
void streetHelicopterArt(V p,double angle,double time,U color,bool flying){
 if(!visible(p,160))return;
 if(flying){disk(int(p.x)+20,int(p.y)+30,30,ink);}
 Stamp body(p,angle);
 body.r(-52,-3,38,6,ink);body.r(-48,-2,36,4,color);
 body.r(-18,-16,46,32,ink);body.r(-15,-13,40,26,color);body.r(10,-11,13,22,ice);
 body.r(-12,-23,42,3,cream);body.r(-12,20,42,3,cream);
 V rotor=dir(flying?time*24:angle)*64;
 line(p-rotor,p+rotor,4,ink);line(p-rotor.left(),p+rotor.left(),4,ink);
 disk(int(p.x),int(p.y),5,cream);
}
void blankScene(Game &g){
 auto &s=g.s;
 origin({W*.5-g.camera.x,H*.5-g.camera.y});
 fill(buf.begin(),buf.end(),oceanColor());
 if(terrainOnly&&!worldWiped){
  for(int y=0;y<H;y+=cell)for(int x=0;x<W;x+=cell){
   V p=g.camera+V{x+cell*.5,y+cell*.5}-center;
   U color;
   if(imageBackground(p,color))b(int(p.x)-cell/2,int(p.y)-cell/2,cell,cell,color);
   else if(visualLand(p))b(int(p.x)-cell/2,int(p.y)-cell/2,cell,cell,editorGround(p));
  }
 }
 paintedTerrain();
 if(referenceCanvas()&&!worldWiped){
  V corner=g.camera-center;
  for(int y=int(floor(corner.y/32))*32;y<corner.y+H;y+=32)
   for(int x=int(floor(corner.x/32))*32;x<corner.x+W;x+=32){
    V p{x+16.,y+16.};
    if(!inMap(p)||!storySwamp(p)||!referenceLand(p)||terrainImage.get(terrainKey(p))||editedRoad(p))continue;
    unsigned n=terrainNoise(x/32,y/32);
    if(n%7==0){
     disk(x+12,y+17,10,0x344f42);disk(x+14,y+16,7,0x466659);
     b(x+10,y+14,8,1,0x71877a);
    }
    if(n%5==0)for(int j=0;j<3;j++){
     int px=x+5+j*5;
     b(px,y+17-j%2*3,2,9,0x596c35);b(px+2,y+14-j%2*3,1,5,0x849054);
    }
   }
 }
 if(terrainOnly&&(g.view!=8||g.layerShown(RoadPaint))){
  drawNetworkRoads(g.camera,1.);
  drawNetworkMarkings(g.camera,1.);
  origin({W*.5-g.camera.x,H*.5-g.camera.y});
 }
 earthArt(s.earth,g.camera);
 auto &objects=g.view==8?g.draft:world.objects;
 if(g.view==8&&g.layerShown(Residential))for(auto &a:objects)if(zoneTool(a.type))planArt(a,s.time,true);
 for(auto &a:objects)
  if(a.type!=WorldWipe&&!zoneTool(a.type)&&!markingTool(a.type)&&(g.view!=8||g.layerShown(a.type))&&
     (!terrainOnly||g.view==8||!actorTool(a.type)))planArt(a,s.time,g.view==8);
 if(terrainOnly&&g.view==8){origin();return;}
 if(terrainOnly&&!g.ruts.empty())for(double y=floor((g.camera.y-H*.5)/32)*32+16;y<g.camera.y+H*.5+16;y+=32)
  for(double x=floor((g.camera.x-W*.5)/32)*32+16;x<g.camera.x+W*.5+16;x+=32){
   auto rut=g.ruts.find(terrainKey({x,y}));
   if(rut==g.ruts.end())continue;
   int wide=3+rut->second/48;
   box(int(x)-11,int(y)-wide/2,wide,wide+6,0x2c1c10);box(int(x)+8,int(y)-wide/2,wide,wide+6,0x2c1c10);
  }
 if(terrainOnly)for(const auto &p:g.driftSmoke)if(visible(p.p)){
  double age=clamp((g.s.time-p.born)/.8,0.,1.);
  disk(int(p.p.x),int(p.p.y),int(4+age*7),mix(0xd0d0cb,road,int(age*190)));
 }
 if(terrainOnly)for(size_t i=0;i<g.yards.size();i++){
  V at=g.yards[i];
  if(!visible(at,200))continue;
  int x=int(at.x),y=int(at.y);
  box(x-80,y-64,160,140,0x5b5470,0xff3fa4,3);
  for(int n=-70;n<=70;n+=20){b(x+n,y-64,3,10,white);b(x+n,y+66,3,10,white);}
  box(x-52,y-58,104,22,ink,0x45e6ff,2);txt("TOWING",x,y-47,2,0x45e6ff);
  // Cars waiting to be claimed stand in the lot.
  int slot=0;
  for(auto &t:g.towed)if(t.yard==int(i)&&slot<3)
   vehicle({at+V{-44.+44*slot++,-4},-PI/2,0,t.color,t.color==Game::camaroBlue?ClassicCamaro:t.model?100+int(t.model):0},false,false);
 }
 for(auto &r:g.riders)drawRider(r.type,r.p,r.heading*PI/2,r.travel);
 for(V at:g.medicalCenters)if(visible(at,100)){
  box(at.x-48,at.y-40,96,80,cream,ink,2);txt("HOSPITAL",at.x,at.y-12,1,blue);txt("MORGUE",at.x,at.y+12,1,0x59416d);
 }
 // Fishing boats tied up beside the Mangrove Cove piers.
 if(referenceCanvas())for(size_t i=0;i<fishingPiers.size();i++)for(int side:{-1,1}){
  V at=fishingPiers[i]+V{side*150.,side<0?420.:690.};
  if(!visible(at)||referenceLand(at))continue;
  int x=int(at.x),y=int(at.y);
  box(x-26,y-58,52,116,cream,ink,3);box(x-16,y-20,32,36,i%2?0x2f8f9a:0xc8503c,ink,2);
  disk(x,y-58,22,cream);b(x-2,y+18,4,34,0x8a6a45);
 }
 if(g.spikesDown&&g.chapter==Game::Roadblock&&visible(g.spikeAt))
  for(int y=-96;y<96;y+=12){
   box(int(g.spikeAt.x)-5,int(g.spikeAt.y)+y,11,10,ink);box(int(g.spikeAt.x)-2,int(g.spikeAt.y)+y+3,5,4,cream);
  }
 for(size_t i=0;i<g.parking.size();i++){
  auto &v=g.parking[i];
  if(v.type==Helipad||v.type==ParkedHelicopter){streetHelicopterArt(v.p,v.angle,g.s.time,v.color,int(i)==g.mounted);continue;}
  if(v.type==ParkedPlane){streetPlaneArt(v.p,v.angle,v.color);continue;}
  if(v.cab){
   vehicle({v.p,v.angle,0,gold,0},false,false);
   Stamp sign(v.p,v.angle);sign.r(-5,-9,10,18,ink);sign.r(-3,-7,6,14,cream);
  }else if(v.police)vehicle({v.p,v.angle,0,v.color,2},false,false);
  else if(v.type==ParkedCar&&v.color==Game::camaroBlue)vehicle({v.p,v.angle,0,v.color,ClassicCamaro},false,false);
  else if(v.model&&(v.type==ParkedCar||(v.model>cityModelOffset&&(v.type==ParkedPickup||v.type==ParkedVan))))
   vehicle({v.p,v.angle,0,v.color,100+int(v.model)},false,false);
  else parkedArt(v.type,v.p,v.angle,v.travel,int(i)==g.mounted,v.color);
  if(v.police&&v.hp>0){Stamp lights(v.p,v.angle);lights.r(-3,-9,6,9,int(g.s.time*3)%2?red:blue);lights.r(-3,0,6,9,int(g.s.time*3)%2?blue:red);}
  if(v.hp<=2&&visible(v.p)){
   Stamp hood(v.p,v.angle);int puff=int(g.s.time*3)%3;
   hood.r(10+puff,-7,12,12,0x6d6a72);
   if(v.hp<=0){hood.r(20+puff*3,-2,11,11,0x928f96);hood.r(28+puff*4,-9,9,9,0xb4b0ba);}
  }
 }
 if(g.race.track>=0){
  if(g.race.track!=dragTrack){
   V ahead;g.coursePoint((g.race.gate%g.lapGates+1)*g.race.along.back()/g.lapGates,&ahead);
   Stamp gate(g.raceGate(),atan2(ahead.y,ahead.x));
   for(int i=-6;i<6;i++)gate.r(-5,i*16,10,8,i%2?ink:gold);
  }
  for(auto &r:g.race.rivals)vehicle({r.p,r.angle,0,r.color,0},false,false);
 }
 if(terrainOnly&&g.tow.active){
  auto &t=g.tow;
  if(t.hooked){
   V behind=t.p-dir(t.angle)*46.;
   vehicle({behind,t.angle,0,t.car.color,t.car.color==Game::camaroBlue?ClassicCamaro:t.car.model?100+int(t.car.model):0},false,false);
  }
  Stamp truck(t.p,t.angle);
  truck.r(-26,-15,54,30,ink);truck.r(-23,-12,48,24,0xffd23f);truck.r(8,-10,12,20,0x45e6ff);
  truck.r(-24,-2,22,4,ink);truck.r(-30,-4,8,8,ink);
  if(int(g.s.time*4)%2)truck.r(0,-6,5,12,0xff7b1c);
 }
 if(terrainOnly){
  if(g.kitWith){
   if(g.mounted<0){
    if(g.s.time<g.kitDownUntil){
     if(visible(g.kitAt)){Stamp body(g.kitAt,g.kitAngle);body.r(-20,-6,42,12,ink);body.r(-18,-4,15,8,0x343448);body.r(-2,-5,17,10,pink);body.r(15,-4,7,8,0xd69c78);}
    }else person(g.kitAt,pink,g.kitAngle,g.kitSteps,1);
   }
   else if(visible(g.me().p)&&openTopped(g.parking[g.mounted].type)){
    Stamp seats(g.me().p,g.me().a);
    for(int side:{-8,3}){seats.r(-8,side,7,6,ink);seats.r(-7,side+1,5,4,side<0?0x513449:pink);}
   }
  }
  for(auto &car:g.traffic)vehicle({car.p,car.angle,0,car.color,car.model?100+int(car.model):0},false,false);
  for(auto &w:g.people){
   if(w.hp<=0)continue;
   U shirt=w.kind==Game::CallGirl?pink:w.kind==Game::Fisher?gold:w.kind==Game::Wealthy?mint:cream;
   // Just dragged out of a car: sprawled on the road before getting up.
   if(g.s.time<w.down){if(visible(w.p)){Stamp sprawl(w.p,w.angle);sprawl.r(-13,-7,20,14,shirt);sprawl.r(7,-5,9,10,0xe0a878);}continue;}
   person(w.p,shirt,w.angle,w.steps,w.id);
   if(any_of(g.reports.begin(),g.reports.end(),[&](const Game::Report &r){return r.witness==w.id;}))
    txt(w.mobile?"CELL CALL":"PAYPHONE",w.p.x,w.p.y-28,1,ice);
  }
  for(auto &h:g.hunters){
   person(h.p,h.boss?gold:0x5b3f8c,h.angle,h.steps,h.boss?2:1,true);
   if(h.chasing&&visible(h.p))txt(h.boss?"BOSS":"!",h.p.x,h.p.y-32,2,red);
  }
  for(auto &c:g.cops){
   if(c.foot){
    if(c.hp>0)person(c.p,blue,c.angle,c.steps,1,true);
    continue;
   }
   vehicle({c.p,c.angle,0,c.hp>0?0x24293du:0x161318u,0},false,false);
   if(visible(c.p)&&c.hp<=0){Stamp smoke(c.p,c.angle);smoke.r(10,-8,14,14,0x6d6a72);smoke.r(20,-2,11,11,0x928f96);}
   else if(visible(c.p)){Stamp bar(c.p,c.angle);bool flash=int(g.s.time*6)%2;
    bar.r(-5,-11,8,11,flash?red:blue);bar.r(-5,0,8,11,flash?blue:red);}
  }
  for(auto &body:g.casualties)if(visible(body.p)){
   Stamp t(body.p,body.angle);
   if(!body.alive)t.r(-7,-5,14,10,0x792f3a);
   t.r(-20,-6,42,12,ink);t.r(-18,-4,15,8,0x343448);
   t.r(-2,-5,17,10,body.police?blue:cream);t.r(15,-4,7,8,0xd69c78);
   t.r(-4,-10,5,6,body.police?blue:cream);t.r(7,5,5,7,body.police?blue:cream);
  }
  for(auto &cash:g.cashDrops)if(visible(cash.p)){
   box(int(cash.p.x)-9,int(cash.p.y)-6,18,12,0x4f9d5a,ink,1);txt("$",cash.p.x,cash.p.y,1,cream);
  }
  if(g.medical.active){
   auto &unit=g.medical;
   parkedArt(ParkedVan,unit.p,unit.angle,0,true,unit.subject.alive?cream:0x433b58);
   if(unit.subject.alive&&visible(unit.p)){
    Stamp lights(unit.p,unit.angle);lights.r(0,-10,6,10,int(g.s.time*3)%2?red:blue);
   }
   if(unit.phase==1||unit.phase==2)person(unit.medic,ice,unit.angle,g.s.time,1);
  }
  if(g.job.kind&&visible(g.job.p)){
   V q=g.job.p;
   if(g.job.kind==Game::VigilanteJob)vehicle({q,g.job.angle,0,0x792f3au,0},false,false);
   else if(g.job.kind==Game::FireJob)
    for(int i=0;i<9;i++){
     int flick=int(g.s.time*12+i*5)%9;
     box(int(q.x)-30+i%3*22,int(q.y)-30+i/3*20-flick,14+flick,14+flick,flick%2?gold:red);
    }
   else if(!g.job.stage)person(q,gold,0,g.s.time,1);
   box(int(q.x)-4,int(q.y)-44,9,9,gold,ink,2);
  }
  if(g.chapter>=Game::Swamp&&g.chapter<=Game::HeadHome&&visible(g.storyGoal())){
   V q=g.storyGoal();box(int(q.x)-18,int(q.y)-18,36,36,mint,ink,3);
  }
  if(g.hasDestination&&visible(g.gpsGoal))box(int(g.gpsGoal.x)-10,int(g.gpsGoal.y)-10,20,20,gold,ink,3);
  for(auto &shot:g.shots){
   int n=int((shot.b-shot.a).len()/8)+1;
   for(int i=2;i<=n;i++){V q=shot.a+(shot.b-shot.a)*(double(i)/n);b(int(q.x)-2,int(q.y)-2,4,4,gold);}
  }
 }
 if(terrainOnly){
  int inside=g.roofAt(g.me().p);
  V corner=g.camera-center;
  for(int y=int(floor(corner.y/32))*32;y<corner.y+H;y+=32)
   for(int x=int(floor(corner.x/32))*32;x<corner.x+W;x+=32){
    V p{x+16.,y+16.};int id=g.roofAt(p);
    if(!id||id==inside)continue;
    b(x,y,32,32,0x995642);
    for(int i=0;i<32;i+=8){b(x,y+i,32,2,0x643e3d);b(x,y+i+2,32,1,0xc57956);}
    if(g.roofAt(p-V{32,0})!=id)b(x,y,3,32,ink);
    if(g.roofAt(p+V{32,0})!=id)b(x+29,y,3,32,ink);
    if(g.roofAt(p-V{0,32})!=id)b(x,y,32,3,ink);
    if(g.roofAt(p+V{0,32})!=id)b(x,y+29,32,3,ink);
   }
 }
 if(g.afloat()){Stamp k(g.boat().p,g.boat().a);k.r(-40,-16,82,32,ink);k.r(-36,-13,72,26,cream);}
 for(int i=0;i<s.count;i++)if(g.occupied(i)||s.cars[i].owner>=0){vehicle(s.cars[i],false,false);trimArt(g,i);}
 for(int i:{1-s.active,s.active}){
  if(terrainOnly&&i!=s.active)continue;
  auto &h=s.h[i];
  if(g.mounted<0&&s.coast.trip[i].boat<0&&(h.car<0||bike(s.cars[h.car].type))){
   U shirt=i&&!s.county.kit[i].coat?pink:cloth[s.county.kit[i].coat];
   if(terrainOnly&&s.time<g.rayDownUntil){
    if(visible(h.p)){Stamp body(h.p,h.a);body.r(-20,-6,42,12,ink);body.r(-18,-4,15,8,0x343448);body.r(-2,-5,17,10,shirt);body.r(15,-4,7,8,0xd69c78);}
   }else person(h.p,shirt,h.a,h.car>=0?0:h.steps,i);
  }
  V a=h.p-V{0,h.car>=0?44.:27.};
  if(s.active==i)for(int j=0;j<7;j++)b(a.x-7+j,a.y+j,15-2*j,2,colors[i]);
  else if(visible(a,0))txt(names[i],a.x,a.y,2,colors[i]);
 }
 for(auto &home:g.properties)if(visible(home.p,140)){
  V p=home.p;
  box(int(p.x)-48,int(p.y)-110,96,64,home.garage?0x617a88:0x9b655b,ink,3);
  box(int(p.x)-50,int(p.y)-114,100,10,home.garage?cream:0x633c51,ink,2);
  box(int(p.x)-14,int(p.y)-77,28,31,ink);
  txt(home.garage?"GARAGE":home.owned?"HOME":"FOR SALE",p.x,p.y-130,1,home.owned?mint:gold);
  box(int(p.x)-9,int(p.y)-9,18,18,home.owned?mint:gold,ink,2);
 }
 for(int i=0;i<int(g.taxiDepots.size());i++)if(visible(g.taxiDepots[i],140)){
  V p=g.taxiDepots[i];box(p.x-56,p.y-92,112,56,gold,ink,3);
  txt("TAXI COMPANY",p.x,p.y-68,1,ink);txt("E / ASSOCIATES",p.x,p.y-18,1,gold);
 }
 if(referenceCanvas()){
  for(int i=0;i<Game::FriendCount;i++){
   V p=g.friendAt[i];if(g.friendStage[i]==Game::Betrayed||!visible(p,80))continue;
   box(p.x-9,p.y-6,18,22,Game::friendShirts[i],ink,2);disk(p.x,p.y-13,8,0xe0a878);
   txt(Game::friendNames[i],p.x,p.y-31,1,g.friendStage[i]==Game::Friend?mint:cream);
  }
  if(V p=g.exchangeAt;visible(p,140)){
   box(p.x-64,p.y-104,128,64,0xd8d2c0,ink,3);
   for(int i=0;i<5;i++)box(p.x-52+i*23,p.y-82,11,40,0x8d8778);
   txt("EXCHANGE",p.x,p.y-94,1,ink);
   box(int(p.x)-9,int(p.y)-9,18,18,gold,ink,2);
  }
 }
 for(auto &heli:g.policeHelicopters)if(heli.hp>0){
  if(g.helicopterSees(heli))line(heli.p,g.me().p,6,0x8c9b85);
  streetHelicopterArt(heli.p,heli.angle,g.s.time,0x24293d,true);
 }
 origin();
}
// Draws the world, turned to the street camera. Extra map around the screen is
// rendered first so the corners are filled without ever zooming in.
void rotatedStreet(Game &g,void (*scene)(Game&)){
 if(abs(remainder(g.streetCameraAngle,2*PI))<1e-6){scene(g);return;}
 double c=cos(g.streetCameraAngle),s=sin(g.streetCameraAngle);
 int nx=int(ceil((W*abs(c)+H*abs(s)+2)/W-.01)),ny=int(ceil((W*abs(s)+H*abs(c)+2)/H-.01));
 int sw=nx*W,sh=ny*H;
 static vector<U> source;source.resize(size_t(sw)*sh);
 V camera=g.camera;
 for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
  g.camera=camera+V{(i-(nx-1)*.5)*W,(j-(ny-1)*.5)*H};
  scene(g);
  for(int y=0;y<H;y++)copy_n(buf.begin()+y*W,W,source.begin()+size_t(j*H+y)*sw+i*W);
 }
 g.camera=camera;
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  double dx=x+.5-center.x,dy=y+.5-center.y;
  int sx=clamp(int(floor(sw*.5+dx*c-dy*s)),0,sw-1);
  int sy=clamp(int(floor(sh*.5+dx*s+dy*c)),0,sh-1);
  buf[y*W+x]=source[size_t(sy)*sw+sx];
 }
 origin();
}
// Terrain is sampled once per 64px tile and zoom level; panning only copies tiles.
void routeTerrain(Game &g,V corner,double scale){
 static unordered_map<uint64_t,array<U,1024>> tiles;
 static int stamp=-1;static double cached=0;
 if(stamp!=g.mapStamp||cached!=scale||tiles.size()>600){tiles.clear();stamp=g.mapStamp;cached=scale;}
 int ox=int(llround(corner.x*scale)),oy=int(llround(corner.y*scale));
 auto tileAt=[](int v){return v>=0?v/64:-((63-v)/64);};
 for(int ty=tileAt(oy+40);ty<=tileAt(oy+H-1);ty++)for(int tx=tileAt(ox);tx<=tileAt(ox+679);tx++){
  auto [it,fresh]=tiles.try_emplace(uint64_t(uint32_t(tx))<<32|uint32_t(ty));
  if(fresh)for(int y=0;y<32;y++)for(int x=0;x<32;x++){
   V p=V{tx*64+x*2+1.,ty*64+y*2+1.}*(1/scale);U color=oceanColor();
   if(!imageBackground(p,color)&&visualLand(p))color=editorGround(p);
   it->second[y*32+x]=dim(color,190);
  }
  int left=tx*64-ox,top=ty*64-oy;
  for(int y=max(40,top);y<min(H,top+64);y++)for(int x=max(0,left);x<min(680,left+64);x++)
   buf[y*W+x]=it->second[(y-top)/2*32+(x-left)/2];
 }
}
void routeMap(Game &g){
 V corner;double scale;g.mapBounds(corner,scale);
 fill(buf.begin(),buf.end(),0x10253a);
 auto at=[&](V p){return (p-corner)*scale;};
 auto dot=[&](V p,int r,U c){V q=at(p);b(int(q.x)-r,int(q.y)-r,r*2+1,r*2+1,c);};
 // Use the same terrain source as the editor and minimap, not a roads-only sketch.
 routeTerrain(g,corner,scale);
 for(auto &road:g.lines)for(size_t i=1;i<road.p.size();i++){
  V a=at(road.p[i-1]),z=at(road.p[i]);int wide=max(1,int(roadWidth(road.kind)*scale));
  if(max(a.x,z.x)<-wide||min(a.x,z.x)>680+wide||max(a.y,z.y)<-wide||min(a.y,z.y)>H+wide)continue;
  line(a,z,wide,road.kind?0xb7b2c1:0x8d7355);
 }
 if(referenceCanvas()){
  const V towns[]={{222,232},{725,302},{481,711}};
  for(int i=0;i<3;i++){V p=at(g.imageSpot(towns[i].x,towns[i].y));txt(Game::townNames[i],p.x,p.y-25,1,cream);}
 }
 for(size_t i=g.gpsStep;g.hasDestination&&i<g.gpsLine.size();i++)dot(g.gpsLine[i],1,gold);
 if(g.hasDestination)dot(g.gpsGoal,6,gold);
 dot(g.me().p,5,pink);
 auto icons=g.filteredMapIcons();
 vector<V> drawnIcons;
 for(int i=0;i<int(icons.size());i++){
  V q=at(icons[i].p);U color=icons[i].category==Game::MapHomes?mint:gold;
  if(i!=g.mapSelection&&!g.mapShows(icons[i]))continue;
  if(q.x<0||q.x>=680||q.y<0||q.y>=H)continue;
  if(i!=g.mapSelection&&any_of(drawnIcons.begin(),drawnIcons.end(),[&](V p){return (p-q).len()<14;}))continue;
  drawnIcons.push_back(q);
  box(int(q.x)-5,int(q.y)-5,11,11,color,ink,2);
  if(i==g.mapSelection){box(q.x-9,q.y-9,19,19,0,color,2);txt(icons[i].name.substr(0,36),q.x,q.y+16,1,color);}
 }
 box(680,0,280,H,ink,blue,2);
 txt(g.mapTyping?"TYPE SEARCH / ENTER DONE":"CLICK SEARCH OR PRESS /",820,14,1,ice);
 txt(g.mapSearch.empty()?"SEARCH ALL ICONS":g.mapSearch.substr(0,34),820,33,1,gold);
 txt(string("TAB / ")+Game::mapCategories[g.mapCategory],820,57,1,mint);
 for(int i=g.mapScroll;i<int(icons.size())&&i<g.mapScroll+14;i++){
  int y=82+(i-g.mapScroll)*29;
  if(i==g.mapSelection)box(686,y,268,26,0x283f58);
  txt(icons[i].name.substr(0,34),820,y+12,1,i==g.mapSelection?gold:cream);
 }
 if(icons.empty())txt("NO MATCHING ICONS",820,105,1,gold);
 txt("WHEEL +/- ZOOM / DRAG OR WASD",820,483,1,ice);
 txt("UP/DOWN SELECT / ENTER GPS / 0 RESET",820,503,1,ice);
 txt("C CLEAR / M OR ESC CLOSE",820,523,1,ice);
 meter("CLICK ICON FOR GPS / CLICK ROAD TO DRIVE",20,8,630,cream);
}
// A big blinking screen-space arrow that bobs the way it points.
void storyArrow(Game &g){
 double age=g.s.time-g.arrowFrom;
 if(age<0||age>=3.6||fmod(age,.6)>=.4)return;
 V way{0,1};
 if(!g.arrowDown){
  V d=g.storyGoal()-g.me().p;double a=g.streetCameraAngle,c=cos(a),s=sin(a);
  V screen{d.x*c+d.y*s,d.y*c-d.x*s};
  way=abs(screen.x)>abs(screen.y)?V{screen.x<0?-1.:1.,0}:V{0,screen.y<0?-1.:1.};
 }
 V at=center+way*(g.arrowDown?105.:170.)+way*(fmod(age,.6)*30),side{-way.y,way.x};
 auto bar=[&](double along,int half,U color,int grow){
  for(int n=-half-grow;n<=half+grow;n++){V q=at+way*along+side*double(n);b(int(q.x)-2,int(q.y)-2,5,5,color);}
 };
 for(int pass=0;pass<2;pass++){
  U color=pass?gold:ink;int grow=pass?0:5;
  for(int i=-45-grow;i<=0;i+=2)bar(i,14,color,grow);
  for(int i=0;i<=40+grow;i+=2)bar(i,max(0,40-i),color,grow);
 }
}
// The round red sight from an old arcade cabinet.
void crosshair(V at){
 auto ring=[&](int inner,int outer,U color){
  for(int y=-outer;y<=outer;y++)for(int x=-outer;x<=outer;x++){
   int d=x*x+y*y;
   if(d>=inner*inner&&d<=outer*outer)b(int(at.x)+x,int(at.y)+y,1,1,color);
  }
 };
 ring(10,17,ink);ring(12,15,0xff2038);
 for(V way:{V{1,0},V{-1,0},V{0,1},V{0,-1}}){
  V from=at+way*8.,to=at+way*22.;
  line(from,to,5,ink);line(from,to,3,0xff2038);
 }
 disk(int(at.x),int(at.y),3,ink);disk(int(at.x),int(at.y),2,0xff2038);
}
// Neon colours by day, a pink-orange sunset, and purple nights.
void eightiesSky(Game &g){
 double hour=g.gameHour(),night=g.darkness();
 double glow=max(max(0.,1-abs(hour-18)/1.5),max(0.,1-abs(hour-6)/1.5));
 double c=cos(g.streetCameraAngle),s=sin(g.streetCameraAngle);
 auto turned=[&](V v){return V{v.x*c+v.y*s,v.y*c-v.x*s};};
 V me=center+turned(g.me().p-g.camera);
 V ahead=g.mounted>=0?turned(dir(g.parking[g.mounted].angle)):V{};
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  U &f=buf[y*W+x];
  int r=f>>16&255,gr=f>>8&255,bl=f&255,l=(r*77+gr*150+bl*29)>>8;
  r=clamp(l+(r-l)*5/4,0,255);gr=clamp(l+(gr-l)*5/4,0,255);bl=clamp(l+(bl-l)*5/4,0,255);
  f=U(r<<16|gr<<8|bl);
  if(glow>0)f=mix(f,0xff4f8b,int(glow*55));
  if(night<=0)continue;
  double dx=x-me.x,dy=y-me.y,d2=dx*dx+dy*dy,lit=max(0.,1-d2/(110.*110));
  if(ahead.x||ahead.y){
   double along=dx*ahead.x+dy*ahead.y,side=abs(dx*ahead.y-dy*ahead.x);
   if(along>0&&along<300&&side<18+along*.35)lit=max(lit,1-along/300);
  }
  f=mix(f,0x14063a,int(night*175*(1-lit*.85)));
 }
}
void pauseMenu(Game &g){
 shade(150);
 box(190,70,580,400,0x1a0b33,0xff3fa4,4);
 txt(g.menuPage==1?"SAVE GAME":g.menuPage==2?"LOAD GAME":"PAUSED",480,112,4,0x45e6ff);
 auto rows=g.menuRows();
 for(int i=0;i<int(rows.size());i++){
  Rect r=Game::menuButton(i);bool on=i==g.menuRow;
  box(r.x,r.y,r.w,r.h,on?0xff3fa4:0x2d1656,on?0xffd23f:0x45e6ff,2);
  txt(rows[i],r.x+r.w/2,r.y+r.h/2,2,on?ink:cream);
 }
 txt("W/S  ENTER  ESC BACK   Q QUIT   F12 BUILDER",480,448,2,0xffd23f);
}
Rect streetGpsBox(){return {12,320,200,192};}
void streetGps(Game &g){
 Rect outer=streetGpsBox(),map{20,344,184,128};double scale=128./2400;
 V middle{map.x+map.w*.5,map.y+map.h*.5};
 auto point=[&](V p){return middle+(p-g.me().p)*scale;};
 auto dot=[&](V p,int radius,U color){
  for(int y=max(map.y,int(p.y)-radius);y<min(map.y+map.h,int(p.y)+radius+1);y++)
   for(int x=max(map.x,int(p.x)-radius);x<min(map.x+map.w,int(p.x)+radius+1);x++)b(x,y,1,1,color);
 };
 auto path=[&](V a,V z,int radius,U color){
  if(max(a.x,z.x)<map.x||min(a.x,z.x)>=map.x+map.w||max(a.y,z.y)<map.y||min(a.y,z.y)>=map.y+map.h)return;
  int steps=max(1,int(ceil(max(abs(z.x-a.x),abs(z.y-a.y)))));
  for(int i=0;i<=steps;i++)dot(a+(z-a)*(i/double(steps)),radius,color);
 };
 box(outer.x,outer.y,outer.w,outer.h,ink,mint,2);txt("GPS / NORTH UP",112,332,1,mint);
 for(int y=map.y;y<map.y+map.h;y+=3)for(int x=map.x;x<map.x+map.w;x+=3){
  V p=g.me().p+(V{x+1.5,y+1.5}-middle)*(1./scale);U color=0x3d6147;
  imageBackground(p,color);b(x,y,min(3,map.x+map.w-x),min(3,map.y+map.h-y),dim(color,180));
 }
 for(int n:g.nodesNear(g.me().p,2700))for(int m:g.nodes[n].links)if(m>n&&g.nodes[m].road==g.nodes[n].road){
  int kind=g.lines[g.nodes[n].road].kind;
  path(point(g.nodes[n].p),point(g.nodes[m].p),max(1,int(roadWidth(kind)*scale*.5)),kind?U(0xb4b6ab):U(0x977758));
 }
 if(g.hasDestination)for(size_t i=max<size_t>(1,g.gpsStep);i<g.gpsLine.size();i++)
  path(point(g.gpsLine[i-1]),point(g.gpsLine[i]),1,gold);
 if(g.gpsActive()){
  V goal=point(g.gpsTarget());
  goal={clamp(goal.x,double(map.x+6),double(map.x+map.w-7)),clamp(goal.y,double(map.y+6),double(map.y+map.h-7))};
  if(!g.hasDestination)path(middle,goal,0,gold);
  dot(goal,4,gold);
 }
 for(auto &cop:g.cops)if(cop.hp>0)dot(point(cop.p),2,int(g.s.time*3)%2?red:blue);
 for(auto &car:g.parking)if(car.police)dot(point(car.p),2,blue);
 dot(point(g.coveAt),3,mint);
 V nose=middle+dir(g.me().a)*7,side=dir(g.me().a).left()*4;
 path(nose,middle+side,1,white);path(nose,middle-side,1,white);path(middle+side,middle-side,1,white);
 txt(g.gpsTask(),112,484,1,gold);txt(g.gpsBearing(),112,502,1,cream);
}
void streetWorld(Game &g){
 blankScene(g);
 if(terrainOnly&&g.view!=8){
  for(auto &drop:g.groundWeapons){
   int x=int(drop.p.x+center.x-g.camera.x),y=int(drop.p.y+center.y-g.camera.y);
   U finish=array<U,4>{gold,blue,cream,mint}[drop.finish];
   b(x-10,y-3,20,5,finish);b(x-1,y+2,5,7,ink);
   if((drop.p-g.me().p).len()<110)txt(gunName(drop.weapon,drop.finish,drop.part),x,y-15,1,gold);
  }
  origin(center-g.camera);
  for(auto &grenade:g.grenades){
   V at=grenade.from+(grenade.target-grenade.from)*clamp((g.s.time-grenade.born)/.7,0.,1.);
   disk(at.x,at.y,4,mint);
  }
  for(auto &blast:g.grenadeBlasts){double age=.6-(blast.until-g.s.time);
   disk(blast.a.x,blast.a.y,int(10+age*100),gold);glow(blast.a,70,gold,int(100*(1-age/.6)));}
  playerLights(g);origin();
 }
}
void blankDraw(Game &g){
 if(terrainOnly&&g.view==17){
  origin();fill(buf.begin(),buf.end(),0x594638);
  box(60,40,840,360,0x80634d,ink,4);
  box(90,65,780,45,0x5d493f);txt("MANGROVE COVE / SAFE HOUSE",480,87,2,cream);
  box(100,135,150,110,0x345368,ink,4);box(710,135,150,110,0x345368,ink,4);
  box(380,140,200,75,0x574b3e,ink,4);box(400,155,160,40,0x946f48,ink,2);
  person({310,285},cloth[0],0,0,0);
  person({480,275},pink,0,0,1);
  person({650,285},gold,PI,0,2);
  txt("RAY",310,325,1,cream);txt("KIT",480,315,1,pink);txt("OLD FRIEND",650,325,1,gold);
  box(40,405,880,115,ink,ice,3);
  const char *lines[]={
   "OLD FRIEND: RAY! COME INSIDE. YOU TWO ARE SAFE HERE.",
   "RAY: WE NEED SOMEWHERE TO LIE LOW WHILE WE FIGURE THIS OUT.",
   "OLD FRIEND: STAY HERE AS LONG AS YOU NEED. THIS PLACE IS YOURS.",
   "OLD FRIEND: I'LL REPAINT THE BUGGY AND GET YOU NEW PLATES.",
   "OLD FRIEND: STEAL CARS FOR MY CHOP SHOP?  RAY: COUNT ME IN."
  };
  txt(lines[clamp(g.homeConversation,0,4)],480,445,2,cream);
  txt("ENTER / CONTINUE",480,495,1,gold);
  return;
 }
 if(terrainOnly&&g.view==3){routeMap(g);crosshair(g.mouse.at);return;}
 if(g.view==8||!terrainOnly){blankScene(g);if(g.view==8)return;}
 if(terrainOnly){
  rotatedStreet(g,streetWorld);
  if(g.cityLive)eightiesSky(g);
  string hint=g.mounted<0?"E USE / F PICKUP-RIDE / J DROP":"WASD DRIVE / CLICK SHOOT / F EXIT / R RADIO";
  meter(hint+" / F12 EDIT",220,488,728,cream);
  if(g.cityLive&&!g.view){
   string task=g.claimable()>=0?"E  CLAIM YOUR CAR / $"+to_string(Game::impoundFee):"";
   int weapon=g.nearestWeapon();
   if(weapon>=0){auto &drop=g.groundWeapons[weapon];task="F PICK UP / "+gunName(drop.weapon,drop.finish,drop.part);}
   else if(referenceCanvas()&&(g.me().p-g.coveAt).len()<120)task="E SAFE HOUSE / Y CHOP SHOP";
   int property=g.nearbyProperty();
   if(property>=0){auto &home=g.properties[property];task="E "+home.name+(home.owned?" / USE":" / BUY $"+to_string(home.price));}
   if(g.nearExchange()&&g.mounted<0)task="E STOCK EXCHANGE";
   if(int pal=g.nearbyFriend();pal>=0)task=string("E TALK TO ")+Game::friendNames[pal];
   if(g.chapter==Game::HeadHome&&(g.me().p-g.coveAt).len()<160)
    task=g.mounted>=0?"F GET OUT / SAFE HOUSE":"F ENTER THE SAFE HOUSE";
   if(!task.empty())meter(task,110,84,740,mint);
   if(g.streetStars){
    box(754,148,194,36,ink,pink,1);
    for(int star=0;star<6;star++)badgeStar({776.+28*star,166},star<g.streetStars?pink:road);
    if(g.streetSurrenderAsked)meter(g.file().yielded?"HANDS UP / MOVE TO RESIST":"POLICE / STOP / F SURRENDER",220,180,728,ice);
    else if(g.streetStars>=4)meter(Game::lethalResponse(g.streetStars,g.belt().weapon,g.file().yielded)?
      "SWAT / ARMED":"SWAT / ARREST",754,196,194,ice);
   }
   meter("TAB / MIDDLE WEAPONS  J DROP  M MAP",8,50,434,ice);
   meter("DAY "+to_string(g.gameDay())+"  "+Game::clockName(g.gameHour()),444,50,232,gold);
   meter("HEALTH "+to_string(int(g.health))+"  "+g.money(g.me().money)+(g.autopilot?"  AUTO":""),682,50,270,g.health<40?pink:cream);
   if(string racing=g.raceStatus();!racing.empty())meter(racing,220,412,728,ice);
   if(g.job.kind)meter(g.jobTask()+(g.job.kind==Game::ChopJob?" / Y QUIT":
    " / "+to_string(max(0,int(g.job.until-g.s.time)))+" SECONDS / Y QUIT"),220,380,728,gold);
   if(g.radioOn&&g.mounted>=0&&g.radioBannerShowing())meter("RADIO / "+g.radioName()+" / "+to_string(g.radioVolume)+"%",220,116,728,gold);
  }
  if(!g.view&&g.phoneOpen){
   box(148,176,664,174,ink,ice,3);txt("PEN CITY  /  OPERATOR",480,204,2,ice);
   txt("1 CALL A CAB   2 INFORMANT   3 COURIER JOB",480,251,2,cream);
   txt("E OR ESC TO HANG UP",480,313,2,gold);
  }
  if(g.deliveryTo>=0)meter("MESSAGE / E AT PHONE "+g.streetBearing(g.deliveryTo),110,18,740,gold);
  else if(g.ringing>=0)meter("RING RING / E TO ANSWER / "+g.streetBearing(g.ringing),110,18,740,ice);
  if(g.ttl>0)meter(g.info,220,444,728,gold);
  if(g.cityLive)streetGps(g);
  if(g.cityLive&&!g.view){
   storyArrow(g);
   if(g.s.time<g.rewindUntil)meter("<<  DEJA VU  /  TRY AGAIN  <<",270,140,420,pink);
  }
  if(g.view==1)pauseMenu(g);
  if(g.view==15&&g.propertyOffer>=0&&g.propertyOffer<int(g.properties.size())){
   auto &home=g.properties[g.propertyOffer];shade(170);box(140,160,680,220,ink,mint,3);
   txt(home.name,480,200,2,mint);
   txt("PURCHASE DEED / $"+to_string(home.price),480,244,2,gold);
   txt(home.garage?"TWO PROTECTED VEHICLE SPACES":"REST / SAVE / WEAPON LOCKER",480,286,1,cream);
   txt("ENTER OR Y BUY / ESC OR N CANCEL",480,335,1,ice);
  }
  if(g.view==16){
   shade(170);box(120,60,720,420,ink,mint,3);
   txt("PENINSULA STOCK EXCHANGE",480,88,2,mint);
   txt("CASH "+g.money(g.me().money),480,122,2,gold);
   txt("COMPANY",170,156,1,ice,-1);txt("PRICE",480,156,1,ice,1);txt("MOVE",580,156,1,ice,1);
   txt("OWNED",680,156,1,ice,1);txt("WORTH",800,156,1,ice,1);
   for(int i=0;i<Game::stockCount;i++){
    int y=188+i*34,move=g.stockPrice[i]-g.stockLast[i];
    if(i==g.stockRow)box(140,y-14,680,28,0x283f58);
    txt(Game::stockNames[i],170,y,2,i==g.stockRow?gold:cream,-1);
    txt("$"+to_string(g.stockPrice[i]),480,y,2,cream,1);
    txt((move>0?"+":"")+to_string(move),580,y,2,move<0?pink:mint,1);
    txt(to_string(g.shares[i]),680,y,2,cream,1);
    txt(g.money(g.shares[i]*g.stockPrice[i]),800,y,2,cream,1);
   }
   txt("UP/DOWN PICK / B BUY 10 / V SELL 10 / ESC CLOSE",480,412,1,ice);
   txt(g.nearExchange()?"O BUY A PHONE / $"+to_string(Game::phonePrice):"CALLING THE EXCHANGE",480,442,1,gold);
   if(g.ttl>0)meter(g.info,220,488,728,gold);
  }
  if(g.view==6){
   shade(170);g.selectWheel();
   disk(center.x,center.y,180,0x241c3c);disk(center.x,center.y,75,ink);
   auto weapons=g.carriedWeapons();
   for(size_t slot=0;slot<weapons.size();slot++){
    int weapon=weapons[slot];
    double angle=slot*2*PI/int(weapons.size())-PI/2;
    V at=center+dir(angle)*125.;
    box(at.x-60,at.y-19,120,38,ink,g.hover==weapon?gold:0x6c548b,2);
    txt(gunName(weapon,g.gunFinish[weapon],g.gunPart[weapon]),at.x,at.y,1,g.hover==weapon?gold:cream);
   }
   if(g.hover>=0)txt(gunName(g.hover,g.gunFinish[g.hover],g.gunPart[g.hover]),center.x,center.y,1,gold);
   txt("2 FIREARMS / 1 MELEE / FISTS",center.x,430,1,mint);
   txt(g.wheelToggle?"POINT / SCROLL / CLICK TO EQUIP / ESC CANCEL":"POINT / SCROLL / RELEASE TAB TO EQUIP",center.x,465,2,cream);
  }
  if(g.view==7){
   shade(170);box(140,64,680,400,ink,ice,3);
   const char *title=g.storageMode==1?"VEHICLE CARGO":g.storageMode==2?"SAFE HOUSE LOCKER":g.storageMode==3?"GUN STORE / LOCKER":"GUNSMITH / LOCKER";
   txt(title,480,90,2,ice);txt(g.money(g.me().money),760,115,1,gold,1);
   auto rows=g.storageRows();int offset=g.storageOffset(),count=min(9,int(rows.size())-offset);
   for(int i=0;i<count;i++){
    Rect r=Game::storageButton(i);bool selected=offset+i==g.storageRow;
    box(r.x,r.y,r.w,r.h,selected?pink:0x2d1656,selected?gold:ice,1);
    txt(rows[offset+i],r.x+r.w/2,r.y+r.h/2,1,selected?ink:cream);
   }
   txt("CLICK / W S / ENTER / ESC BACK",480,442,1,cream);
   if(g.ttl>0)meter(g.info,110,18,740,gold);
  }
  if(g.s.time<g.arrestedUntil){
   U police=int(g.s.time*3)%2?0xe63454:0x285ee8;
   for(auto &pixel:buf)pixel=mix(pixel,police,96);
   txt("BUSTED",center.x,center.y-24,6,white);txt("ESCAPE THE COPS",center.x,center.y+32,2,cream);
  }
  if(g.cityLive)crosshair(g.mouse.at);
  return;
 }
 b(0,0,W,40,ink);txt("BLANK WORLD   /   "+names[g.s.active],18,20,2,mint,-1);
 txt(g.money(g.me().money),940,20,2,cream,1);
 if(g.ttl>0)meter(g.info,468-width(g.info)/2,395,width(g.info)+24,gold);
 bool stranded=!g.afloat()&&!land(g.me().p);
 meter(stranded?"OPEN WATER   /   F12, PAINT LAND, T TO MOVE THERE":"F12 BUILDER   E CAR   F PUMP/AID   TAB SWAP",145,488,665,stranded?pink:cream);
 if(g.view==1){shade(150);help(g);}
 if(g.view==5){shade(150);restartPanel();}
}
void draw(Game &g){
 if(g.view==8&&g.editZoom){editorScene(g);builderPanel(g);return;}
 if(builderWorld()){blankDraw(g);if(g.view==8)builderPanel(g);return;}
 auto &s=g.s;auto &p=g.me();double t=s.time;
 double night=clamp((sin((t*1.5+1110)/1440*PI*2+PI/2)+.08)*1.8,0.,1.);
 scenery(g.camera,t,night);
 earthArt(s.earth,g.camera);
 regionalArt(g,night);
 countyArt(g,night);cityLayer(g,t);
 streets(g);
 for(int n=0;n<s.count;n++){vehicle(s.cars[n],false,n==p.car?g.headlightsOn:night>.5);trimArt(g,n);damageArt(g,n);}
 if(s.tow){
  V q=g.towPos();vehicle({q-V{86,0},0,0,red},false,night>.5);vehicle({q,0,0,gold,3},int(t*5)%2,night>.5);}
 if(s.tow==1||s.tow==3){
  V q=g.runner();person(q,blue,0,t*10,2);
  if(s.tow==3)person(q-V{40,0},gold,PI,0,1);}
 person({1238,873},pink,PI/2,0,1);
 taleArt(g);
 if(s.fare>=0&&s.guest==-1)person(targets[s.fare],gold,PI/2,t*4,2);
 for(int i:{1-s.active,s.active}){
  auto &h=s.h[i];
  if((i==s.active&&g.flight.kind)||(i==1&&g.partnerWithRay()&&s.tale.riding))continue;
  auto &loadout=s.fight.heroes[i];
  bool armed=loadout.weapon!=Fists&&loadout.dead<=0&&(i==s.active||h.car<0);
  if((h.car<0&&s.coast.trip[i].boat<0)||(h.car>=0&&bike(s.cars[h.car].type)))
   person(h.p,i&&!s.county.kit[i].coat?pink:cloth[s.county.kit[i].coat],h.a,h.car>=0?0:h.steps,i,armed);
  carried(g,i);
 }
 effects(g);
 if(night>.01){
  shade(int(night*86));for(int x:cols)for(int y:rows)if(junction(x,y)&&visible({x*1.,y*1.},185))for(int k:{-1,1})lamp(x+k*86,y-k*85,night);
 }
 playerLights(g);
 if(g.film&&g.view!=8)filmGrade(night,t);
 for(int i=0;i<2;i++){auto &h=s.h[i];if(i==1&&g.partnerWithRay()&&s.tale.riding)continue;V a=h.p-V{0,h.car>=0?44.:27.};int x=a.x,y=a.y;
  if(s.active==i){for(int j=0;j<7;j++)b(x-7+j,y+j,15-2*j,2,colors[i]);}
  else if(visible(a,0)){b(x-22,y-10,44,20,ink);txt(names[i],x,y,2,colors[i]);}}
 auto booth=g.booth();
 box(booth.x-12,booth.y-14,24,27,red);box(booth.x-9,booth.y-6,18,14,ice);b(booth.x-7,booth.y-11,14,3,white);
 if(s.mystery==0&&s.time>s.ringAt&&visible(booth,0))label("RING... RING...",booth);
 else if(s.tow==1&&visible(g.runner(),0))label(g.elapsed()<4?"MY BROTHER'S IN THERE!":"GIVE ME A LIFT?",g.runner()+V{0,97});
 else if(s.tow==3&&visible(g.runner(),0)&&g.elapsed()<34)label("I WAS ON LANE SIX!",g.runner()+V{0,97});
 else if(s.fare>=0&&s.guest==-1&&visible(targets[s.fare],0))label("TAXI!",targets[s.fare]);
 if(g.flight.kind){
  aircraft(g);origin();meter("W S SPEED   A D TURN   SPACE BRAKE   M MAP   E LAND",145,488,665,mint);
  meter(g.flight.kind==3?"TWIN PROP   /   LAND NEAR PAD":"ROTOR   /   LAND ON CLEAR GROUND",255,24,455,gold);
  if(g.view==3)mapScreen(g);
  return;
 }
 origin();if(g.view==8){builderPanel(g);return;}
 if(g.mouse.zoom)zoomView();
 climate(g);
 b(18,18,215,60,ink);b(18,18,6,60,colors[s.active]);txt(names[s.active],37,37,3,colors[s.active],-1,true);txt(region(p.p),37,63,2,cream,-1);
 for(int j=0;j<3;j++)b(185-6*j,29+8*j,31,5,j==0?pink:j==1?gold:mint);
 b(754,18,188,60,ink);txt(clockstr(t),766,36,2,white,-1);txt(g.money(p.money),928,36,2,mint,1);
 txt(g.afloat()?to_string(int(abs(g.boat().v)*.28))+" KTS":p.car<0?"ON FOOT":to_string(int(abs(g.car().v)*.32))+" MPH",928,62,2,cream,1);
 txt("1976",766,62,2,gold,-1);
 journeyHud(g);
 combatHud(g);
 if(g.ttl>0)meter(g.info,468-width(g.info)/2,395,width(g.info)+24,gold);
 auto hint=activityText(g);meter(hint,18,492,width(hint)+24,colors[s.active]);meter("Q ARMS   TAB SWAP   P PHONE   M MAP   ESC",418,492,524,cream);
 policeHud(g);roadHud(g);
 if(g.view==13){shade(190);nextMovePanel(g);return;}
 if(g.view==14){shade(190);dailyPanel(g);return;}
 if(g.view==12){shade();paperPanel(g);return;}
 if(g.view==11){shade();apartment(g);return;}
 if(g.view==9){shade();motorPanel(g);return;}
 if(g.view==10){shade();box(130,155,700,230,ink,deep);
  txt(g.club()?"THE BLUE ROOM":"PALM COURT   /   EVENING COMPANY",480,205,3,mint);
  txt(g.club()?"MEET LEN   /   COVER AND A DRINK   $15":"MEET VERA   /   PRIVATE VISIT   $40",480,259,2,cream);
  txt("1  PAY AND VISIT    ESC  LEAVE",480,326,2,gold);return;}
 if(g.visit>0){shade(235);txt(g.visitName,480,255,3,pink);txt("LATER THAT NIGHT",480,298,2,cream);return;}
 if(!g.view&&g.belt().dead<=0&&g.file().busted<=0)cursor(g);
 if(g.view){shade(150);if(g.view==6)arsenalPanel(g);if(g.view==7)storePanel(g);if(g.view==1)help(g);if(g.view==2)phone(g);if(g.view==3)mapScreen(g);if(g.view==4)bowling(g);
  if(g.view==5)restartPanel();}
}
