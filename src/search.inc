void investigateCase(int id,double dt){
 auto &d=s.county.file[id];auto &h=s.h[id];
 d.grace=max(0.,d.grace-dt);
 if(d.busted>0){
  d.busted-=dt;
  if(d.busted<=0){
   h.p=precinct;
   for(int j=0;j<12;j++){V q=precinct+V{double(j*12),0};if(walk(q)){h.p=q;break;}}
   s.fight.heroes[id].evade=1.5;
   if(id==s.active){camera=focus();note("RELEASED   /   PROPERTY RETURNED");}
  }
  return;
 }
 if(s.fight.heroes[id].dead>0)return;
 handleCall(id,dt);spotHotCar(id);
 if(!d.stars){obstruction(id,dt);return;}
 bool was=d.visible;d.visible=false;
 if(d.delay>0){
  d.delay=max(0.,d.delay-dt);
  // A passing patrol can find a reported suspect ahead of dispatch.
  for(int i=0;i<units;i++){
   auto &u=s.county.unit[i];
   if(u.absent<=0&&u.who<0&&recognised(id,u.pos(),245)&&samePlace(h.p,d.last,370)){
    report(id,d.stars,h.p,i);break;
   }
  }
  if(d.delay>0)return;
 }
 assign(id);
 // Observe first, then move. Losing sight freezes the last confirmed point.
 for(auto &u:s.county.unit)if(u.who==id&&recognised(id,u.pos(),wet()?225:340)){
  identify(id,h.car);d.visible=d.met=true;d.last=h.p;d.unseen=0;break;
 }
 if(!d.visible){
  d.unseen+=dt;d.yielded=false;
  if(was)air(id,Lost);
  if(d.unseen>=responseTime[d.stars]){
   closed(id);air(id,ClearAir);
   if(id==s.active)note("DISPATCH   /   SEARCH CALLED OFF");
   return;
  }
 }
 int contact=-1;bool restrain=false;double closest=1e8;
 bool rolling=h.car>=0&&abs(s.cars[h.car].v)>8;
 for(int i=0;i<units;i++){
  auto &u=s.county.unit[i];if(u.who!=id)continue;
  bool sees=recognised(id,u.pos(),wet()?225:340);
  V aim=d.last;double range=(u.pos()-aim).len();
  if(range<closest){h.patrol=u.pos();closest=range;}
  bool store=goldsmith.covers(d.last);
  if(store&&!u.walking){
   V entrance{640,932};
   if(samePlace(u.car,entrance,80))stepOut(u);
   else{towards(u,entrance,218,dt);continue;}
  }
  if(!d.visible&&d.unseen>3&&range<320){
   if(u.nextSweep<=s.time){
    u.sweep=d.last;u.nextSweep=s.time+4+roll(4);
    for(int k=0;k<10;k++){
     V q=d.last+dir(roll(360)*PI/180)*(65+roll(90)+min(155.,d.unseen*2));
     if(openAt(q,15)&&(!store||goldsmith.covers(q,-18))&&(!s.county.shut||!washroom.covers(q))){u.sweep=q;break;}
    }
   }
   aim=u.sweep;
   if(store&&u.feet.y>816)aim={640,775};
  }else u.nextSweep=0;
  if(!u.walking&&range<(sees?170:105)&&(!sees||!rolling))stepOut(u);
  if(u.walking&&range>520){
   towards(u,u.car,140,dt);
   if(samePlace(u.feet,u.car,36)){u.walking=false;u.route=0;}
   continue;
  }
  bool lethal=lethalResponse(d.stars,s.fight.heroes[id].weapon,d.yielded);
  double halt=!sees?12:!u.walking?85:lethal?115:h.car>=0?42:23;
  if((aim-u.pos()).len()>halt)towards(u,aim,u.walking?(d.stars==1?92:129):210+d.stars*20,dt);
  if(!sees||!u.walking)continue;
  double distance=(u.feet-h.p).len();
  if(!lethal){
   if(!rolling&&s.coast.trip[id].boat<0&&distance<88){
    if(d.stars<=3)contact=i;
    if(distance<(h.car>=0?53:33)&&!rolling)restrain=true;
   }
  }else{
   u.gun-=dt;
   if(u.gun<=0&&distance<275&&clear(u.feet,h.p)&&!cover(u.feet,h.p,h.car)){
    u.gun=max(.6,1.62-.14*d.stars)*(unpredictable()?1.5:1.);
    V hit=h.p+(h.p-u.feet).unit().left()*(jitter()*(8+distance*.048));
    fxAt(u.feet,hit,.12,-6,id);
    if(id==s.active)tone=5;
    if(samePlace(hit,h.p,h.car>=0?19:12))hurt(id,h.car>=0?5:10);
    if(s.fight.heroes[id].dead>0)return;
   }
  }
 }
 if(contact>=0&&d.contact<0&&id==s.active)say(ShowHands,s.county.unit[contact].feet);
 d.contact=contact;
 if(restrain){
  d.cuffs+=dt;
  if(d.cuffs>=(d.yielded?1.85:d.stars==1?10.:3.4))arrest(id);
 }else d.cuffs=0;
}
void policeTick(double dt){
 for(int i=0;i<units;i++)onBeat(i,dt);
 for(int id:{0,1})investigateCase(id,dt);
}
