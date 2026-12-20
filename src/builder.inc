double visit=0;
string visitName;
bool club(){return samePlace(me().p,routines[1][4].p,68);}
bool nightOut(){return me().car<0&&!afloat()&&!file().stars&&(club()||samePlace(me().p,routines[0][4].p,68));}
bool available(int who){
 auto &n=s.fight.people[48+who];
 return n.hp>0&&n.scared<=0&&samePlace(n.p,routines[who][4].p,85);
}
void spendNight(){
 view=0;if(!nightOut())return;
 int cost=club()?15:40;
 if(me().money<cost){note("NOT ENOUGH CASH");return;}
 int who=club();
 if(!available(who)){note("CONTACT UNAVAILABLE   /   TRY LATER");return;}
 driver().contact[who]=true;
 me().money-=cost;visit=2.2;visitName=club()?"THE BLUE ROOM":"PALM COURT";
 bag().adrenaline=100;
}
int brush=0,operatorId=0,price=5;
bool typing=false;
string filter;
vector<int> palette(){
 vector<int> list;
 for(int i=0;i<ToolsCount;i++)if(string(brushes[i]).find(filter)!=string::npos)list.push_back(i);
 return list;
}
const Prop* service(int kind){
 static const Prop publicPump{FuelPoint,{},0,5};
 if(kind==FuelPoint)for(auto p:fuelStops)if(samePlace(p,me().p,100))return &publicPump;
 for(auto &a:world.objects)if(a.type==kind&&samePlace(a.p,me().p,74)&&clear(me().p,a.p))return &a;
 return nullptr;
}
bool customService(){
 if(me().car>=0){
  auto *a=service(FuelPoint);if(!a)return false;
  if(abs(car().v)>8){note("STOP AT THE PUMP");return true;}
  auto &tank=s.coast.fuel[me().car];int cost=min(me().money,int(ceil((100-tank)/a->price)));
  tank=min(100.,tank+cost*a->price);me().money-=cost;
  note(string(operators[a->owner])+"   /   GAS -"+money(cost));return true;
 }
 if(!afloat()&&service(Clinic)){
  if(belt().hp==100||me().money<10){note("NEED $10 AND MISSING HEALTH");return true;}
  me().money-=10;belt().hp=100;note("FIRST AID   -$10");return true;
 }
 return false;
}
vector<Prop> draft;
vector<vector<Prop>> history,future;
string editStatus;
Flight flight;
double rotor=0;
void startEdit(){
 mouse.cancel();view=8;filter.clear();typing=false;draft=world.objects;history.clear();future.clear();editStatus="DRAFT";
}
V spot(){
 V q=camera+mouse.at-center;
 return {floor(q.x/32)*32+16,floor(q.y/32)*32+16};
}
void paint(bool erase){
 if(mouse.at.x<184&&mouse.at.y>=46&&mouse.at.y<46+26*ToolsCount){auto choices=palette();int idx=int(mouse.at.y-46)/26;
  if(idx<int(choices.size()))brush=choices[idx];
  return;}
 if(mouse.at.x<184||mouse.at.y<40||mouse.at.y>490)return;
 V q=spot();
 if(q.x<0||q.y<0||q.x>=MX||q.y>=MY)return;
 if(brush>=Dealer&&!erase&&!openAt(q)){editStatus="NEED OPEN LAND";return;}
 auto hit=find_if(draft.begin(),draft.end(),[&](Prop a){return samePlace(a.p,q,2);});
 if(erase&&hit==draft.end())return;
 if(!erase&&draft.size()>=20000&&hit==draft.end())return;
 if(history.size()>=64)history.erase(history.begin());
 history.push_back(draft);future.clear();
 if(hit!=draft.end())draft.erase(hit);
 if(!erase)draft.push_back({brush,q,operatorId,price});
 editStatus="UNSAVED";
}
void editKey(int key){
 if(typing){
  if(key==27||key==13){typing=false;if(key==27)filter.clear();return;}
  if(key==8&&!filter.empty())filter.pop_back();
  if(filter.size()<12&&(key==' '||(key>='a'&&key<='z')))filter+=char(toupper(key));
  auto choices=palette();if(!choices.empty())brush=choices.front();
  return;
 }
 if(key=='/'){filter.clear();typing=true;return;}
 if(key=='o')operatorId=(operatorId+1)%4;
 if(key=='-'||key=='=')price=clamp(price+(key=='-'?-1:1),1,9);
 if(key=='p'){
  for(auto &a:draft)if(samePlace(a.p,spot(),2)){
   brush=a.type;operatorId=a.owner;price=a.price;filter.clear();editStatus="SAMPLED";return;
  }
  editStatus="EMPTY CELL";
 }
 if(key==27||key==1073741893){view=0;camera=focus();return;}
 if(key==13){
  world.objects.swap(draft);
  if(!world.write()){world.objects.swap(draft);editStatus="WRITE FAILED";return;}
  view=0;camera=focus();note("WORLD LAYER SAVED");return;
 }
 if(key=='u'||key=='r'){
  auto &from=key=='u'?history:future;auto &to=key=='u'?future:history;
  if(!from.empty()){to.push_back(move(draft));draft=move(from.back());from.pop_back();editStatus="UNSAVED";}
 }
 if(key=='g')invincible=!invincible;
 if(key=='i')masterKeys=!masterKeys;
 if(key=='t'&&me().car<0&&!afloat()&&walk(spot())){me().p=spot();editStatus="TELEPORTED";}
}
void fly(Controls c,double dt){
 if(view)return;
 auto &f=flight;rotor+=dt*24;
 double top=f.kind==1?340:f.kind==2?475:605;
 f.angle+=dt*c.x*(f.kind==3?1.65:2.35);
 f.speed=clamp(f.speed-dt*c.y*240,0.,top);
 if(c.fast)f.speed=max(0.,f.speed-dt*380);
 if(f.kind==3)f.speed=max(110.,f.speed);
 V q=me().p+dir(f.angle)*(dt*f.speed);
 if(q.x<18||q.x>MX-18||q.y<18||q.y>MY-18){f.angle+=PI;return;}
 camera=me().p=q;
}
void landFlight(){
 if(view|| (flight.kind==3&&!nearService(Helipad)))return;
 if(flight.speed>125||!openAt(me().p,22)||!walk(me().p))return;
 flight={};camera=focus();note("TOUCHDOWN");
}
void endInvite(){
 auto &m=s.motors;m.inviting=-1;m.accepted=false;m.watch=0;m.nextInvite=s.time+105;
}
void invitation(int key){
 auto &m=s.motors;if(m.inviting<0)return;
 if(key=='n'){endInvite();note("ANOTHER TIME");}
 if(key=='y'&&!m.accepted){m.accepted=true;m.expires=s.time+240;note("MEET AT THE GOLD RING ON M");}
}
void inviteTick(){
 auto &m=s.motors;int id=1-s.active;
 if(m.inviting>=0){
  if(s.time>m.expires||file().stars||s.h[id].heat||s.fight.heroes[id].dead>0||belt().dead>0){endInvite();return;}
  if(m.accepted&&me().car<0&&!afloat()&&samePlace(me().p,m.meet,58)&&clear(me().p,m.meet)){
   m.watch+=1./60;
   if(m.watch<4)return;
   for(auto &h:s.h)h.money+=45;
   for(auto &d:m.driver)d.opinion=min(100,d.opinion+2);
   note("JOINT LOOKOUT   /   +$45 EACH   /   TRUST +2",4);endInvite();
  }else m.watch=0;
  return;
 }
 if(s.time<m.nextInvite||file().stars||file().busted>0||belt().dead>0||s.h[id].heat||
    s.h[id].breakTime<=0||s.h[id].car>=0||s.h[id].job>=0||s.fight.heroes[id].dead>0||
    s.coast.trip[id].boat>=0||s.guest==id||s.county.file[id].busted>0)return;
 m.inviting=id;m.meet=s.h[id].p;m.expires=s.time+18;
}
