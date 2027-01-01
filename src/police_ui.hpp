#pragma once
void countyArt(Game &g,double night){
 auto &district=g.s.county;
 shopArt(g.camera,district.shut,district.restock>g.s.time||district.kit[0].diamonds||district.kit[1].diamonds,district.medication<=g.s.time);
 if(g.bag().diamonds){
  if(visible(fence,15))label("FENCE",fence,gold);
  if(visible(precinct,15))label("EVIDENCE",precinct,ice);
 }
 for(int i=0;i<int(crossings().size())&&i<maxTrees;i++){
  V nut=g.coconut(i);
  if(!visible(nut,20)||!g.ripe(i)||!openAt(nut,3))continue;
  int drop=int(max(0.,1.-(fmod(g.s.time+i*11,52.)-17)*2)*32);
  disk(nut.x+3,nut.y+3,8,ink);disk(nut.x,nut.y-drop,7,0x875634);
  b(nut.x-4,nut.y-4-drop,5,3,cream);
 }
 for(auto &j:crossings()){
  V q=payphone(j.p);if(!visible(q,25))continue;
  box(q.x-9,q.y-12,18,24,blue);b(q.x-6,q.y-8,12,8,ice);
  b(q.x-5,q.y+3,10,3,cream);
 }
 for(int i=0;i<units;i++){
  auto &u=g.s.county.unit[i];if(u.absent>0)continue;
  bool light=u.who>=0&&int(g.s.time*6)%2;
  vehicle({u.car,u.angle,0,white,beats[i].motor?PoliceBike:2},light,night>.5);
  if(light&&visible(u.car))glow(u.car,49,int(g.s.time*3)%2?red:blue,100);
  if(u.walking){
   V d=(u.who>=0?g.s.county.file[u.who].last:u.car)-u.feet;
   person(u.feet,blue,atan2(d.y,d.x),g.s.time*9);
   b(u.feet.x-6,u.feet.y-6,12,10,ink);b(u.feet.x-4,u.feet.y-5,8,3,gold);
  }else if(beats[i].motor)person(u.car,blue,u.angle,0,2);
 }
 auto &call=g.file().pending;
 if(call.witness>=0){
  V q=g.s.fight.people[call.witness].p;
  if(visible(q,10)){box(q.x-18,q.y-36,36,17,ink,gold);txt("CALL",q.x,q.y-28,1,gold);}
 }
}
void badgeStar(V p,U c){
 for(int j=0;j<5;j++)line(p,p+dir(j*2*PI/5-PI/2)*7,4,c);
 disk(p.x,p.y,5,c);
}
void policeHud(Game &g){
 auto &d=g.file();auto &k=g.bag();
 int y=g.me().car<0?100:126;
 if(k.adrenaline<100||g.power){
  b(18,y,215,25,ink);
  txt(g.power==1?(g.me().car>=0?"ROAD":"FOCUS"):g.power==2?"RAGE":"BOOST",29,y+12,2,gold,-1);
  b(106,y+9,110,7,road);b(106,y+9,int(1.1*k.adrenaline),7,gold);
 }
 if(k.diamonds){b(18,y+28,156,24,ink);txt("JEWEL BAG",31,y+40,2,gold,-1);}
 if(d.stars){
  b(754,81,188,54,ink);
  for(int i=0;i<6;i++)badgeStar({776.+28*i,96},i<d.stars?d.visible?pink:gold:road);
  string phase=d.delay>0?"DISPATCH "+to_string(int(ceil(d.delay)))+"S":
   d.visible?(d.stars>3?Game::lethalResponse(d.stars,g.belt().weapon,d.yielded)?"SWAT / ARMED":"SWAT / ARREST":"F SURRENDER"):d.unseen<3?"RESPONDING":"SEARCH";
  if(d.visible&&d.stars<=3&&!g.canYield())phase="PULL OVER";
  if(d.yielded)phase="HANDS UP";
  txt(phase,848,119,2,d.visible?cream:gold);
  if(d.cuffs>0)b(754,134,int(188*d.cuffs/(d.yielded?1.85:d.stars==1?10.:3.4)),5,pink);
 }else if(d.pending.witness>=0){
  b(754,81,188,30,ink);txt(d.pending.dial>0?"CALLING POLICE":"WITNESS",848,96,2,gold);
 }
 if(d.contact>=0&&d.stars<=1&&!d.yielded){
  b(242,133,476,81,ink);b(242,133,5,81,gold);
  txt(string(d.stars?"STOP":"TRAFFIC")+"   /   "+traits[g.s.county.unit[d.contact].trait],480,151,2,gold);
  txt(string("1 COOPERATE   ")+(d.talked?"":"2 TALK   ")+"3 BRIBE $50",480,176);
  txt("5 INSULT",480,198,2,ice);
 }
 auto &line=g.speech;
 if(line.left>0&&!g.view&&g.belt().dead<=0&&(line.radio||samePlace(g.me().p,line.from,365))){
  string words=dialogue[line.id];
  if(g.ttl<=0||words!=g.info){
   int w=width(words)+20;
   meter(words,(W-w)/2,351,w,line.radio?ice:cream);
  }
 }
 if(d.busted>0){shade(170);banner("BUSTED",480,250,pink,5);txt("BOOKED AND RELEASED   /   PROPERTY RETURNED",480,310);}
}
