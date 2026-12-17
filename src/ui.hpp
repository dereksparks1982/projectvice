#pragma once
void vehicle(const Car&a,bool flash,bool night){
 if(!visible(a.p))return;
 Stamp t(a.p,a.a);U f=a.color;auto r=[&](int x,int y,int w,int h,U c){t.r(x,y,w,h,c);};
 r(-31,-11,71,33,0x272640);
 for(int j:{-24,15})r(j,-18,11,36,0x110f21);
 r(-35,-16,70,32,ink);r(-32,-13,64,26,f);r(-30,-13,56,3,mix(f,white,118));r(-28,10,58,3,dim(f,185));
 r(-21,-13,41,26,ink);r(-18,-10,35,20,0x34536e);r(12,-10,4,15,0x75acb4);r(-13,-12,24,24,ink);r(-11,-10,20,20,f);r(-11,-9,20,2,mix(f,white,110));
 for(int j:{-10,5}){r(31,j,4,6,cream);r(-35,j,4,6,red);}
 if(a.type==1){r(-8,-7,14,14,ink);r(-6,-5,10,10,white);r(-2,-5,3,10,ink);}
 if(a.type==2){r(-7,-11,12,22,white);r(-5,-10,8,9,flash?pink:red);r(-5,1,8,9,flash?blue:ice);}
 if(a.type==3){r(-39,-15,43,30,ink);r(-35,-9,36,18,road);r(-34,-10,34,3,gold);r(-34,7,34,3,gold);r(-56,-4,52,9,deep);r(-49,-2,47,4,0xb7b2c1);r(1,-16,10,32,0xee7432);r(2,-14,8,8,flash?white:gold);r(2,5,8,8,flash?gold:white);}
 if(night)for(int i:{-1,1})glow(a.p+dir(a.a)*57+dir(a.a).left()*(i*12),33,cream,42);
}
void person(V p,U col,double a,double step,int skin=0){
 if(!visible(p))return;
 Stamp t(p,a);int k=round(4*sin(step));U c=skin%2?0xbd6648:0xe7a576;
 b(p.x-6,p.y-6,19,22,0x3d364d);
 for(int i:{-1,1}){t.r(i*k-5,i*7-3,11,6,ink);t.r(i*k-2,i*7-2,7,4,white);t.r(-i*k-6,i*10-2,12,5,c);}
 t.r(-9,-10,17,20,ink);t.r(-7,-8,14,16,col);t.r(0,-5,8,10,c);t.r(-5,-6,10,12,skin==2?0x714630:ink);t.r(-3,-4,6,7,skin==2?0xbc7337:0x513449);
}
string clockstr(double t){
 int m=(1110+int(t*1.5))%1440;
 char a[20];snprintf(a,sizeof(a),"%02d:%02d",m/60,m%60);return a;
}
string activityText(Game &g){
 auto &p=g.me();auto &s=g.s;
 if(s.mystery==0&&s.time>=s.ringAt&&(p.p-g.booth()).len()<107)return "G  ANSWER";
 if(s.mystery==1&&(p.p-V{1458,1134}).len()<82)return "G  LOOK UNDER TABLE";
 if((p.p-lanes).len()<85&&p.car<0)return "G  BOWL WITH JO";
 if(s.tow==1&&(p.p-g.runner()).len()<230&&(p.car>=0||g.elapsed()>3))return p.car>=0?"G  OFFER A LIFT":"E  GET IN A CAR TO HELP";
 if(s.fare>=0&&s.guest==-1&&(p.p-targets[s.fare]).len()<112&&p.car>=0)return "G  PICK UP FARE";
 if((p.p-lanes).len()<103&&p.car<0)return "G  BOWL WITH JO";
 if(p.car<0&&g.nearest()>=0)return "E  ENTER CAR";
 if(p.car>=0)return "E  EXIT   SPACE  BRAKE";
 return "SHIFT  RUN";
}
void meter(string n,int x,int y,int w,U col){b(x,y,w,32,ink);txt(n,x+10,y+16,2,col,-1);}
void mapScreen(Game&g){
 const auto &s=g.s;
 b(34,52,892,436,ink);b(48,112,864,245,0x146980);
 int top=135;
 auto point=[&](V p){return V{65+p.x*.1,top+p.y*.1};};
 txt("PENINSULA CITY",63,83,3,pink,-1,true);txt("1976  /  ROAD MAP",897,84,2,cream,1);
 b(69,top+92,824,9,gold);
 for(auto a:regions){
 b(65+a.x/10,top+a.y/10,a.w/10,a.h/10,0x82bf86);
 for(int i:cols)if(i>a.x&&i<a.x+a.w)b(65+i/10-5,top+a.y/10,11,a.h/10,road);
 for(int j:rows)if(j>a.y&&j<a.y+a.h)b(65+a.x/10,top+j/10-5,a.w/10,11,road);}
 for(auto &v:sites)b(65+v.r.x/10,top+v.r.y/10,v.r.w/10,v.r.h/10,0x387c69);
 for(auto &v:targets){V a=point(v);box(a.x-4,a.y-4,9,9,cream);}
 for(int n:{0,1}){auto q=point(s.h[n].p);disk(q.x,q.y,10,ink);disk(q.x,q.y,7,colors[n]);txt(names[n],q.x,q.y-20,2,ink);}
 if(g.destination()>=0){auto q=point(s.tow==2&&s.rider==s.active?g.towPos():targets[g.destination()]);box(q.x-7,q.y-7,15,15,gold);}
 if(s.fare>=0&&s.guest<0){auto q=point(targets[s.fare]);box(q.x-6,q.y-6,12,12,white,red,3);}
 txt("PEARL KEY",481,172,2,cream);txt("BAYFRONT",190,342);txt("EAST QUAY",765,342);
 txt("RAY",64,384,2,mint,-1);txt("KIT",128,384,2,pink,-1);txt("GOLD / ACTIVE JOB",210,384,2,gold,-1);
 txt("M  BACK",895,384,2,cream,1);
 txt(s.mystery==1?"TIP   /   BLUE UMBRELLA AT BAIT & ICE":"BOWLING   /   NORTH CURB OF CENTRAL BAYFRONT",64,419,2,cream,-1);
 txt(s.fare>=0&&s.guest<0?"FARE WAITING   /   "+places[s.fare]:"NO FARES WAITING",64,451,2,ice,-1);
}
void phone(Game &g){
 auto &p=g.me();auto &a=g.s;
 b(310,10,17,130,ink);b(315,10,6,120,0xa59899);box(270,48,420,456,0xd2bda1,ink,6);
 box(284,62,392,431,0xf3ddba,0xab927f,4);
 for(int i=0;i<9;i++)b(356+i*28,78,18,9,deep);
 box(302,106,356,113,0x152c34,deep,5);
 txt("PEN MOBILE    "+clockstr(a.time),320,135,2,mint,-1);
 txt(names[a.active]+"   "+g.money(p.money),320,166,2,mint,-1);
 txt("JO  /  "+to_string(p.outings)+" GAMES",320,193,2,mint,-1);
 int y=245;auto item=[&](string key,string v){box(300,y-17,42,34,road);txt(key,321,y,2,white);txt(v,355,y,2,ink,-1);y+=46;};
 item("1",p.job>=0?"CANCEL DELIVERY":"DELIVERY   +$140");
 item("2",p.outings>=3?"JO'S FREE CAB":"CALL JO");
 item("3","CITY MAP");
 item("4","CHECK ON "+names[1-a.active]);
 item("P","HANG UP");
}
void help(Game&g){
 b(105,33,750,474,ink);b(105,33,9,474,pink);
 txt("PROJECT VICE",145,79,4,cream,-1,true);txt("V0.0.1",810,79,2,pink,1);
 txt("PEN CITY   /   1976",145,127,2,mint,-1);
 const string lines[][2]={{"WASD / ARROWS","WALK OR DRIVE"},{"SHIFT / SPACE","RUN / BRAKE"},{"E / G","CAR / INTERACT"},{"TAB","SWITCH RAY AND KIT"},{"P / M","BRICK PHONE / MAP"},{"F5 / F9","SAVE / LOAD"},{"F11 / V","FULLSCREEN / AUDIO "+string(g.muted?"OFF":"ON")},{"R","RETURN TO HOME ON FOOT"}};
 int y=173;for(auto &v:lines){txt(v[0],145,y,2,gold,-1);txt(v[1],413,y,2,cream,-1);y+=32;}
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
void draw(Game &g){
 auto &s=g.s;auto &p=g.me();double t=s.time;
 double night=clamp((sin((t*1.5+1110)/1440*PI*2+PI/2)+.08)*1.8,0.,1.);
 scenery(g.camera,t,night);
 for(int x:cols)for(int y:rows)if(x!=4160||y==960)for(int k:{1,-1}){
  V q{x+305.+109*sin(t*.45+x+y+k),y+k*93.};if(!land(q)||!g.walk(q))continue;
  person(q,k==1?gold:0xbc85e9,cos(t*.45+x+y+k)>0?0:PI,t*10,1);}
 for(int n=0;n<s.count;n++)vehicle(s.cars[n],false,night>.5);
 if(s.tow){
  V q=g.towPos();vehicle({q-V{86,0},0,0,red},false,night>.5);vehicle({q,0,0,gold,3},int(t*5)%2,night>.5);}
 if(s.tow==1||s.tow==3){
  V q=g.runner();person(q,blue,0,t*10,2);
  if(s.tow==3)person(q-V{40,0},gold,PI,0,1);}
 person({1238,873},pink,PI/2,0,1);
 if(s.fare>=0&&s.guest==-1)person(targets[s.fare],gold,PI/2,t*4,2);
 for(int i:{1-s.active,s.active}){
  auto &h=s.h[i];
  if(h.car<0)person(h.p,i?pink:white,h.a,h.steps,i);
  if(h.heat>0)vehicle({h.patrol,atan2(h.p.y-h.patrol.y,h.p.x-h.patrol.x),0,white,2},int(t*7)%2,night>.5);
 }
 if(night>.01){
  shade(int(night*86));for(int x:cols)for(int y:rows)if(x!=4160||y==960)for(int k:{-1,1})lamp(x+k*86,y-k*85,night);
  if(p.car>=0)glow(p.p+dir(p.a)*72,71,cream,60*night);
 }
 for(int i=0;i<2;i++){auto &h=s.h[i];V a=h.p-V{0,h.car>=0?44.:27.};int x=a.x,y=a.y;
  if(s.active==i){for(int j=0;j<7;j++)b(x-7+j,y+j,15-2*j,2,colors[i]);}
  else if(visible(a,0)){b(x-22,y-10,44,20,ink);txt(names[i],x,y,2,colors[i]);}}
 auto booth=g.booth();
 box(booth.x-12,booth.y-14,24,27,red);box(booth.x-9,booth.y-6,18,14,ice);b(booth.x-7,booth.y-11,14,3,white);
 if(s.mystery==0&&s.time>s.ringAt&&visible(booth,0))label("RING... RING...",booth);
 else if(s.tow==1&&visible(g.runner(),0))label(g.elapsed()<4?"MY BROTHER'S IN THERE!":"GIVE ME A LIFT?",g.runner()+V{0,97});
 else if(s.tow==3&&visible(g.runner(),0)&&g.elapsed()<34)label("I WAS ON LANE SIX!",g.runner()+V{0,97});
 else if(s.fare>=0&&s.guest==-1&&visible(targets[s.fare],0))label("TAXI!",targets[s.fare]);
 origin();
 b(18,18,215,60,ink);b(18,18,6,60,colors[s.active]);txt(names[s.active],37,37,3,colors[s.active],-1,true);txt(region(p.p),37,63,2,cream,-1);
 for(int j=0;j<3;j++)b(185-6*j,29+8*j,31,5,j==0?pink:j==1?gold:mint);
 b(754,18,188,60,ink);txt(clockstr(t),766,36,2,white,-1);txt(g.money(p.money),928,36,2,mint,1);
 txt(p.car<0?"ON FOOT":to_string(int(abs(g.car().v)*.32))+" MPH",928,62,2,cream,1);
 txt("1976",766,62,2,gold,-1);
 if(p.heat>0){b(754,81,188,24,ink);b(760,88,int(p.heat/24*176),10,int(t*5)%2?pink:ice);}
 int dest=g.destination();
 if(dest>=0){
 bool tow=s.tow==2&&s.rider==s.active;
 V v=(tow?g.towPos():targets[dest])-p.p;
 string s1=tow?"TOW TRUCK":places[dest];
 string nav=(v.x>80?"E":v.x< -80?"W":"")+string(v.y>80?"S":v.y< -80?"N":"");
 string msg=s1+"   "+nav+" "+to_string(int(v.len()/5))+"M";
 meter(msg,480-width(msg)/2-10,19,width(msg)+20,gold);
 if(!tow){auto pos=targets[dest];if(visible(pos-g.camera+V{480,270},0))label("DROP",pos-g.camera+V{480,270},gold);}
 }
 if(g.ttl>0)meter(g.info,468-width(g.info)/2,450,width(g.info)+24,gold);
 auto hint=activityText(g);meter(hint,18,492,width(hint)+24,colors[s.active]);meter("TAB SWITCH   P PHONE   M MAP   ESC MENU",452,492,490,cream);
 if(g.view){shade(150);if(g.view==1)help(g);if(g.view==2)phone(g);if(g.view==3)mapScreen(g);if(g.view==4)bowling(g);
  if(g.view==5){
    b(146,173,668,194,ink);txt("RESTART IN BAYFRONT?",480,218,3,pink);
    txt("THE NEXT SAVE WILL REPLACE THIS RUN.",480,270);
    txt("ENTER  RESTART     ESC  CANCEL",480,325,2,mint);
  }}
}
