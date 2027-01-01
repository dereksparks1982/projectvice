// Included inside Game. Simulation uses world coordinates. Only mouseWorld()
// converts a logical view coordinate into a position on the street.
Mouse mouse;
int hover=-1,category=0;
Belt& belt(){return s.fight.heroes[s.active];}
double zoom(){return mouse.zoom?1.65:1.;}
V mouseWorld(){
 V p=(mouse.at-center)*(1./zoom());
 if(terrainOnly&&view==0)p=streetCameraVector(p);
 return camera+p;
}
V facing(){return (mouseWorld()-me().p).unit();}
double jitter(){auto &n=s.fight.seed;n=n*1664525u+1013904223u;return ((n>>8)/8388608.)-1.;}
void equip(int id){
 if(!carrying(id))return;
 auto &a=belt();mouse.cancel();a.weapon=id;a.reload=0;a.kickback=0;a.swing=0;
 category=gear[id].group;hover=id;view=0;rack=0;tone=1;
}
void cycle(int n){
 int i=(view==6&&hover>=0)?hover:belt().weapon;
 int step=n<0?-1:1;
 for(int j=0;j<abs(n);j++){
  do{i=(i+step+Arms)%Arms;}while(!rack&&!carrying(i));
 }
 if(view==6){hover=i;category=gear[i].group;}else if(!view)equip(i);
}
void wheel(){
 if(view==6){if(!rack&&carrying(hover))equip(hover);else view=0;rack=0;return;}
 if(view)return;
 rack=0;mouse.cancel();hover=belt().weapon;category=gear[hover].group;view=6;
}
void reload(){
 auto &a=belt();int i=a.weapon;auto w=gear[i];
 if(view||a.dead>0||a.reload>0||w.mag==a.rounds[i])return;
 if(!a.reserve[i]){note("EMPTY   /   FIND A SUPPLY COUNTER",2);return;}
 a.reload=(w.group==Heavy?1.6:w.group==Thrown||w.group==Charges?.5:1.)*(perk(Psycho)?.7:1.);
 tone=2;
}
void fxAt(V p,V q,double life,int kind,int who=-1){
 auto &f=s.fight;
 // Do not discard a live charge or fire just to make room for a spark.
 for(int i=0;i<128;i++){
  int k=f.nextFx++%128;auto &e=f.effects[k];
  if(e.ttl<=0||e.kind<0){e={p,q,life,kind,who==-1?s.active:who};return;}
 }
}
void hurt(int id,int damage){
 auto &a=s.fight.heroes[id];if(a.dead>0||a.evade>0||s.county.file[id].busted>0)return;
 if(invincible&&id==s.active)return;
 if(id==s.active&&power==2)damage=(damage+2)/3;
 if(id==s.active&&mouse.block)damage=(damage+3)/4;
 int absorbed=min(a.armour,damage);a.armour-=absorbed;
 a.hp=max(0,a.hp-damage+absorbed);a.flinch=.24;
 if(!a.hp){
  auto &h=s.h[id];a.dead=2.6;closed(id);a.reload=0;
  auto &k=s.county.kit[id];k.diamonds=false;
  k.loss=id==s.active?min(h.money,20+int(roll(61))):0;h.money-=k.loss;
  if(h.car>=0)s.cars[h.car].v=0;
  if(s.coast.trip[id].boat>=0){
   s.coast.boats[s.coast.trip[id].boat].v=0;s.coast.trip[id].boat=-1;
  }
  s.coast.trip[id].rob=-1;s.coast.trip[id].race=0;
  h.car=-1;
  if(id==s.active){mouse.cancel();view=0;tone=4;}
 }
}
#include "locals.inc"
void witness(int i,int dmg,int who){
 auto &f=s.fight;auto &n=f.people[i];if(n.hp<=0)return;
 if(i==48||i==49){
  auto &d=s.motors.driver[who];
  d.contact[i-48]=false;
 }
 agitate(i,who,true);
 int before=n.hp;
 n.hp=max(0,n.hp-dmg);civilianHarmed(i,before,n.hp,who);n.stun=.2;
 if(n.hp<=0){
  n.down=35;
  int k=f.nextDrop++%32;
  auto &local=s.coast.local[i];
  f.drops[k]={n.p,45,local.gun};s.coast.wallet[k]=local.cash;
 }
 crime(who,n.hp<=0?3:2,315);
}
void motorHit(int i,V hit,int dmg,int who){
 auto &m=s.fight.body[i];if(m.hp<=0)return;
 auto &a=s.cars[i];V q=hit-a.p;
 double x=q.dot(dir(a.a)),y=q.dot(dir(a.a).left());
 if(abs(x)<19)m.glass=true;
 if(abs(x)>11&&(abs(y)>9||bike(a.type)))puncture(i,x,y);
 if(x>19)dmg+=dmg/2;
 streetMotorHit(i,x,y,dmg,who);
 m.hp=max(0,m.hp-dmg);
 if(!m.hp){m.burn=.65;a.v=0;a.traffic=0;}
 else if(m.hp<=32&&!m.burn)m.burn=3;
 if(a.owner!=who)crime(who,1,275);
}
// Find the first face crossed by the ray in an object's local coordinates.
static double rayBox(V p,V u,V half){
 double lo=0,hi=1e7;
 auto cut=[&](double x,double d,double h){
  if(abs(d)<1e-8)return abs(x)<=h;
  double a=(-h-x)/d,b=(h-x)/d;
  lo=max(lo,min(a,b));hi=min(hi,max(a,b));return lo<=hi;
 };
 return cut(p.x,u.x,half.x)&&cut(p.y,u.y,half.y)?lo:1e7;
}
double wall(V p,V u,double r){
 auto hitWall=[&](Rect a){
  V half{a.w*.5,a.h*.5};
  r=min(r,rayBox(p-V{a.x*1.,a.y*1.}-half,u,half));
 };
 if(!worldWiped){
  for(auto &site:sites)hitWall(site.r);
  for(auto item:shopWalls)hitWall(item);
  if(s.county.shut)hitWall(wcDoor);
 }
 V end=p+u*r;
 int x0=max(0,int(floor(min(p.x,end.x)/TerrainCell))),x1=min(MX/TerrainCell-1,int(floor(max(p.x,end.x)/TerrainCell)));
 int y0=max(0,int(floor(min(p.y,end.y)/TerrainCell))),y1=min(MY/TerrainCell-1,int(floor(max(p.y,end.y)/TerrainCell)));
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++)
  if(buildingEdits.count(y*(MX/TerrainCell)+x))hitWall({x*TerrainCell,y*TerrainCell,TerrainCell,TerrainCell});
 return r;
}
bool clear(V a,V q){
 V d=q-a;return wall(a,d.unit(),d.len())>=d.len()-.1;
}
void blast(V p,int power,int who){
 fxAt(p,{},.5,-2,who);tone=4;
 auto damage=[&](V q){double d=(q-p).len();return d<102&&clear(p,q)?int(power*(1-d/102)):0;};
 for(int j=0;j<2;j++){
  if(int n=damage(s.h[j].p))hurt(j,n);
 }
 for(int i=0;i<units;i++)hitUnit(i,damage(s.county.unit[i].pos()),who);
 for(int i=0;i<s.count;i++)if(int n=damage(s.cars[i].p))motorHit(i,p,n,who);
 for(int j=0;j<crowd;j++)if(int n=damage(s.fight.people[j].p))witness(j,n,who);
}
void ray(V p,V u,int power,double length,bool melee,int weapon){
 auto &f=s.fight;double dist=wall(p,u,length);int target=-1;
 double wide=melee?11.:0.;
 auto tryHit=[&](double t,int k){if(t<dist){dist=t;target=k;}};
 for(int i=0;i<s.count;i++){
  auto &a=s.cars[i];if(me().car==i)continue;
  V d=p-a.p,k=dir(a.a),l=k.left();
  tryHit(rayBox({d.dot(k),d.dot(l)},{u.dot(k),u.dot(l)},{34.+wide,16.+wide}),i);
 }
 for(int i=0;i<crowd;i++)if(f.people[i].hp>0)
  tryHit(rayBox(p-f.people[i].p,u,{11.+wide,11.+wide}),fleet+i);
 for(int i=0;i<units;i++){
  auto &cop=s.county.unit[i];if(cop.absent>0)continue;
  tryHit(rayBox(p-cop.pos(),u,cop.walking?V{11+wide,11+wide}:V{27,16}),fleet+crowd+i);
 }
 V q=p+u*max(0.,dist-.1);
 if(!melee&&weapon!=Flame&&weapon!=Extinguisher)fxAt(p+u*13,q,.088,-1);
 if(weapon==Extinguisher){
  for(auto &e:f.effects)if((e.kind==Bottle||e.kind==-10-Bottle)&&(e.a-q).len()<66)e.ttl=0;
  for(int i=0;i<s.count;i++)if((s.cars[i].p-q).len()<54&&f.body[i].hp>0)f.body[i].burn=0;
  fxAt(p,q,.25,-5);return;
 }
 if(weapon==Rocket||weapon==Launcher){blast(q,power,s.active);return;}
 if(weapon==Flame||weapon==Flare)fxAt(p,q,weapon==Flame?.23:3.,-4);
 if(target<0)return;
 belt().hit=.14;
 if(target>=fleet+crowd)hitUnit(target-fleet-crowd,power,s.active);
 else if(target>=fleet)witness(target-fleet,power,s.active);
 else motorHit(target,q,power,s.active);
}
void strike(bool alt){
 auto &a=belt();int i=a.weapon;auto w=gear[i];V p=me().p,u=facing();
 if(view||a.dead>0||file().yielded||file().busted>0||a.cooldown>0||u.len()<.5)return;
 if(alt&&w.alt==Trigger){
  for(auto &e:s.fight.effects)if(e.ttl>0&&e.kind==Remote&&e.who==s.active){
   V q=e.a;e.ttl=0;blast(q,w.damage,s.active);crime(s.active,2,365);}
  return;
 }
 bool melee=w.group<=Blades||(alt&&w.alt==Butt);
 if(me().car>=0&&(melee||w.group==Heavy||w.group==Charges||w.group==Thrown)){
  note("ON FOOT ONLY",1);return;
 }
 if(alt&&w.alt==Scope){mouse.zoom=!mouse.zoom;tone=1;return;}
 if(alt&&(w.alt==Focus||w.alt==Survey))return;
 if(i==Camera||i==Binocs){
  mouse.zoom=!mouse.zoom;tone=1;a.cooldown=.24;
  note(i==Camera?"VIEWFINDER":"FIELD GLASSES",1.2);return;
 }
 int cost=alt&&w.alt==Both?2:1;
 if(!melee){
  if(a.reload>0)return;
  if(a.rounds[i]<cost){reload();tone=2;a.cooldown=.2;return;}
  a.rounds[i]-=cost;a.shots+=cost;
 }
 a.heavy=alt;a.swing=melee?.23:.1;a.cooldown=w.delay;
 if(melee){
  a.cooldown=alt?.53:w.alt==Kick?.25:w.delay;
  int force=w.alt==Butt?24:alt?w.damage*2:w.damage;
  ray(p,u,power==2?force*2:force,w.alt==Butt?36:w.range+(alt?10:0),true,i);
  tone=6;return;
 }
 if(i!=Extinguisher){
  double noise=i==Quiet?74:i==Smoke?100:344;
  if(i!=Quiet&&i!=Remote)crime(s.active,1,noise);
  for(auto &n:s.fight.people)if(n.hp>0&&(n.p-p).len()<noise){
   agitate(int(&n-s.fight.people),s.active,false);
   if(i==Quiet&&(n.p-p).len()<55)crime(s.active,1,55);
  }
 }
 if(w.group==Thrown||w.group==Charges){
  double r=min(double(w.range),(mouseWorld()-p).len());
  if(alt)r*=.38;
  V q=p+u*max(0.,wall(p,u,r)-2.);
  fxAt(q,p,i==Remote?100000:i==Timer?3.:.75,i);tone=2;return;
 }
 int n=w.group==Shotguns?7*cost:1;
 double spread=w.spread*(mouse.right&&(w.alt==Focus||w.alt==Scope)?.24:1.)*(perk(Psycho)?.6:1.);
 for(int j=0;j<n;j++){
  double offset=(n==1?jitter():j*2./(n-1)-1)*spread*(1+a.kickback);
  ray(p,dir(atan2(u.y,u.x)+offset),w.damage,w.range,false,i);
 }
 a.kickback=min(.9,a.kickback+.2);
 fxAt(p,p+u*10,.25,-3);
 tone=(i==Quiet||i==Extinguisher)?6:w.group==Shotguns?7:usesPistolSound(i)?PistolTone:5;
}
void press(bool right,bool down){
 if(view||belt().dead>0||file().yielded||file().busted>0)return;
 if(!right){mouse.held=down;if(down&&!mouse.block)strike(false);return;}
 if(!down&&!mouse.right)return;
 mouse.right=down;
 if(belt().weapon==Fists){
  if(!down&&!mouse.block&&mouse.hold<.22)strike(true);
  mouse.block=false;mouse.hold=0;
 }else if(down){if(gear[belt().weapon].alt==Survey)mouse.zoom=true;else strike(true);}
 else if(gear[belt().weapon].alt==Survey)mouse.zoom=false;
}
int nearestPerson(){
 int id=-1;double best=58;
 for(int j=0;j<crowd;j++){auto &n=s.fight.people[j];double d=(me().p-n.p).len();
  if(n.hp>0&&d<best&&clear(me().p,n.p)){best=d;id=j;}}
 return id;
}
int nearbyLoot(){
 if(afloat()||me().car>=0||belt().dead>0||file().busted>0||trip().rob>=0)return -1;
 int closest=-1;double range=48;
 for(int j=0;j<32;j++){
  auto &d=s.fight.drops[j];
  if(d.duration<=0||!d.item||!samePlace(me().p,d.p,range)||!clear(me().p,d.p))continue;
  closest=j;range=(me().p-d.p).len();
 }
 return closest;
}
int vendor(){
 for(V p:storePos)if((me().p-p).len()<57)return 1;
 for(V p:hospital)if((me().p-p).len()<50)return 2;
 return 0;
}
bool scripted(){
 V q=me().p;
 return (q-lanes).len()<103||(s.mystery==0&&s.time>=s.ringAt&&(q-booth()).len()<107)
  ||(s.mystery==1&&(q-V{1458,1134}).len()<82)
  ||(s.fare>=0&&s.guest<0&&(q-targets[s.fare]).len()<112&&me().car>=0)
  ||(s.tow==1&&(q-runner()).len()<230&&me().car>=0);
}
void secondaryAction(){
 if(taleAction())return;
 if(int drop=nearbyLoot();drop>=0){collect(drop);return;}
 if(streetAction())return;
 if(shopAction()||regionalAction())return;
 if(int fruit=nearbyFruit();fruit>=0){eat(fruit);return;}
 if(scripted()){interact();return;}
 if(me().car>=0){interact();return;}
 if(vendor()){view=7;mouse.cancel();return;}
 if(!partnerWithRay()&&(me().p-other().p).len()<55){say(Partner,other().p);note(names[1-s.active]+": MEET YOU ON THE OTHER SIDE.",3);return;}
 if((me().p-V{1238,873}).len()<32){say(Bowl,{1238,873});note("JO: THREE GAMES AND YOU RIDE FREE.",3);return;}
 if((me().p-runner()).len()<39&&(s.tow==1||s.tow==3)){
  say(s.tow==1?LastFrame:Missed,runner());note(s.tow==1?"I NEED A LIFT. BRING A CAR!":"TURNS OUT HE WAS STILL BOWLING.",3);return;}
 int n=nearestPerson();
 if(n>=0){
  auto &cit=s.fight.people[n];
  int line=cit.scared>0?Leave:Cafe+(n+s.active)%8;
  say(line,cit.p);note(dialogue[line],3.6);cit.wait=3.6;return;
 }
 if((me().p-lanes).len()<103){interact();return;}
 if(s.fare>=0&&s.guest<0&&(me().p-targets[s.fare]).len()<58){say(Fare,me().p);note("CAN YOU GET A CAR? I NEED A RIDE.");return;}
 note("NO ONE IN REACH",1);
}
void purchase(int key){
 int n=vendor();
 if(n==1&&key=='4'){cabinet(2);return;}
 if(!n||key<'1'||key>'3')return;
 int price=discounted(key=='1'?15:key=='2'?40:75);
 if(me().money<price){note("NOT ENOUGH CASH");view=0;return;}
 auto &a=belt();
 if(n==2){
  if(key!='1')return;
  if(a.hp>=100){note("ALREADY HEALTHY");view=0;return;}
  a.hp=100;
 }else if(key=='1'){
  int i=a.weapon;if(!gear[i].mag){note("EQUIP A RANGED WEAPON FIRST");view=0;return;}
  a.reserve[i]+=gear[i].mag*3;
 }else if(key=='2'){
  if(a.armour==100){note("ARMOUR FULL");view=0;return;}a.armour=100;
 }else{for(int i=0;i<Arms;i++)a.reserve[i]+=gear[i].mag*2;}
 me().money-=price;view=0;note("PAID   /   "+money(price));
}
void combatTick(double dt){
 auto &f=s.fight;auto &a=belt();
 for(int id=0;id<2;id++){
  auto &h=s.h[id];auto &v=f.heroes[id];
  if(v.dead>0){
   v.dead-=dt;if(v.dead<=0){
    V clinic=hospital[0];
    for(auto q:hospital)if((q-h.p).len()<(clinic-h.p).len())clinic=q;
    h.p=clinic;h.heat=0;v.hp=100;v.armour=0;v.evade=1;
    if(s.guest==id){s.guest=s.fare=-1;s.next=s.time+12;}
    if(s.rider==id&&s.tow==2)s.tow=3;
    if(id==s.active){camera=focus();note("WASTED   /   LOST "+money(bag().loss)+"   /   GEAR KEPT");}
   }continue;
  }
  v.cooldown=max(0.,v.cooldown-dt);v.swing=max(0.,v.swing-dt);v.hit=max(0.,v.hit-dt);
  v.flinch=max(0.,v.flinch-dt);v.kickback=max(0.,v.kickback-dt*1.8);v.evade=max(-1.,v.evade-dt);
  if(v.reload>0){
   v.reload-=dt;
   if(v.reload<=0){int i=v.weapon,n=min(gear[i].mag-v.rounds[i],v.reserve[i]);v.reserve[i]-=n;v.rounds[i]+=n;}
  }
 }
 if(mouse.right&&a.weapon==Fists){mouse.hold+=dt;mouse.block=mouse.hold>=.22;}
 if(me().car<0&&!afloat()&&facing().len()>.5)me().a=atan2(facing().y,facing().x);
 if(mouse.held&&gear[a.weapon].repeat)strike(false);
 for(int i=0;i<crowd;i++)localTick(i,dt);
 for(auto &d:f.drops)d.duration=max(0.,d.duration-dt);
 for(int i=0;i<s.count;i++){
  auto &m=f.body[i];if(m.burn<=0)continue;m.burn-=dt;
  if(m.burn<=0){
   m.hp=0;s.cars[i].traffic=0;s.cars[i].v=0;
   for(auto &h:s.h)if(h.car==i){h.car=-1;
    for(int k=0;k<12;k++){V q=h.p+dir(k*PI/6)*50.;if(walk(q)){h.p=q;break;}}}
   blast(s.cars[i].p,125,s.active);
  }
 }
 for(auto &e:f.effects)if(e.ttl>0){
  double old=e.ttl;if(e.kind==Remote)continue;
  e.ttl-=dt;
  if(e.ttl<=0){
   if(e.kind==Grenade||e.kind==Timer)blast(e.a,gear[e.kind].damage,e.who);
   else if(e.kind==Smoke||e.kind==Gas||e.kind==Bottle){e.kind=-10-e.kind;e.ttl=5;}
  }else if(e.kind<-10&&int(old*4)!=int(e.ttl*4)){
   for(int n=0;n<crowd;n++)if((f.people[n].p-e.a).len()<62){
    if(e.kind==-10-Bottle)witness(n,9,e.who);else if(e.kind==-10-Gas)f.people[n].stun=.5;
   }
   for(int id=0;id<2;id++)if((s.h[id].p-e.a).len()<62){
    if(e.kind==-10-Bottle)hurt(id,6);else if(e.kind==-10-Gas)hurt(id,1);
   }
  }
 }
}
