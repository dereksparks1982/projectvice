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
int brush=0,operatorId=0,price=5,editMode=EditPaint,editLayer=0,selected=-1;
unsigned editVisible=15;
bool typing=false,editAnchorSet=false,editPlay=false;
string filter;
V editAnchor;
vector<int> palette(){
 vector<int> list;
 for(int i=0;i<ToolsCount;i++)if(string(brushes[i]).find(filter)!=string::npos)list.push_back(i);
 return list;
}
int propLayer(int type){return type<=Paving?0:type<=Flower?1:type<=Lamp?2:3;}
bool layerShown(int type){return editVisible&(1u<<propLayer(type));}
bool editCanvas(){return mouse.at.x>=184&&mouse.at.x<744&&mouse.at.y>=40&&mouse.at.y<458;}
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
vector<Prop> draft,editOriginal;
vector<vector<Prop>> history,future;
string editStatus;
Flight flight;
double rotor=0;
void editCheckpoint(){
 if(history.size()>=64)history.erase(history.begin());
 history.push_back(draft);future.clear();
}
void startEdit(){
 mouse.cancel();view=8;filter.clear();typing=false;editAnchorSet=false;
 if(editPlay){editPlay=false;editStatus="BACK FROM PLAYTEST";return;}
 draft=world.objects;editOriginal=world.objects;history.clear();future.clear();selected=-1;editStatus="DRAFT";
}
V spot(){
 V q=camera+mouse.at-center;
 return {floor(q.x/32)*32+16,floor(q.y/32)*32+16};
}
int propAt(V q){
 for(int i=int(draft.size())-1;i>=0;i--)if(layerShown(draft[i].type)&&samePlace(draft[i].p,q,3))return i;
 return -1;
}
bool editOne(V q,bool erase){
 if(q.x<0||q.y<0||q.x>=MX||q.y>=MY)return false;
 int hit=propAt(q);
 if(erase){if(hit<0)return false;draft.erase(draft.begin()+hit);selected=-1;return true;}
 if(brush>=Dealer&&!openAt(q)){editStatus="NEED OPEN LAND";return false;}
 if(draft.size()>=20000&&hit<0){editStatus="LAYER FULL";return false;}
 if(hit>=0)draft.erase(draft.begin()+hit);
 draft.push_back({brush,q,operatorId,price});selected=int(draft.size())-1;editLayer=propLayer(brush);editVisible|=1u<<editLayer;return true;
}
void editCells(vector<V> cells,bool erase=false){
 if(cells.empty())return;
 editCheckpoint();bool changed=false;
 for(auto q:cells)changed=editOne(q,erase)||changed;
 if(!changed){draft=move(history.back());history.pop_back();return;}
 editStatus=erase?"ERASED":"UNSAVED";
}
vector<V> editStroke(V a,V z,bool boxFill){
 int ax=(int(a.x)-16)/32,ay=(int(a.y)-16)/32,bx=(int(z.x)-16)/32,by=(int(z.y)-16)/32;
 vector<V> out;
 if(boxFill){
  int cells=(abs(bx-ax)+1)*(abs(by-ay)+1);
  if(cells>4096){editStatus="BOX TOO LARGE";return out;}
  for(int y=min(ay,by);y<=max(ay,by);y++)for(int x=min(ax,bx);x<=max(ax,bx);x++)out.push_back({x*32.+16,y*32.+16});
 }else{
  int x=ax,y=ay,dx=abs(bx-ax),sx=ax<bx?1:-1,dy=-abs(by-ay),sy=ay<by?1:-1,error=dx+dy;
  for(;;){out.push_back({x*32.+16,y*32.+16});if(x==bx&&y==by)break;int e=2*error;if(e>=dy){error+=dy;x+=sx;}if(e<=dx){error+=dx;y+=sy;}}
 }
 return out;
}
string editorExport(){
 const char *home=getenv("HOME");
 return string(home&&*home?home:".")+"/Documents/ProjectVice/Peninsula-City.pvmap";
}
bool saveDraft(bool leave){
 if(!world.write(draft)){editStatus="WRITE FAILED";return false;}
 world.objects=draft;editOriginal=draft;history.clear();future.clear();editStatus="SAVED";
 if(leave){view=0;camera=focus();note("WORLD SAVED");}
 return true;
}
void playDraft(){
 world.objects=draft;editPlay=true;view=0;camera=focus();note("BUILDER PLAYTEST   /   F12 TO RETURN",5);
}
void discardDraft(){
 world.objects=editOriginal;editPlay=false;view=0;camera=focus();note("DRAFT DISCARDED",2);
}
void paint(bool erase){
 if(mouse.at.x<184&&mouse.at.y>=69&&mouse.at.y<69+23*ToolsCount){auto choices=palette();int idx=int(mouse.at.y-69)/23;
  if(idx<int(choices.size())){brush=choices[idx];editLayer=propLayer(brush);editVisible|=1u<<editLayer;editMode=EditPaint;}
  return;}
 if(mouse.at.x>=744){
  if(mouse.at.y>=69&&mouse.at.y<69+28*EditModes){editMode=clamp(int(mouse.at.y-69)/28,0,EditModes-1);editAnchorSet=false;return;}
  if(mouse.at.y>=219&&mouse.at.y<219+28*4){editLayer=clamp(int(mouse.at.y-219)/28,0,3);editVisible^=1u<<editLayer;return;}
 }
 if(!editCanvas())return;
 V q=spot();
 if(erase){editCells({q},true);return;}
 if(editMode==EditSelect){selected=propAt(q);editStatus=selected>=0?"SELECTED":"EMPTY CELL";return;}
 if(editMode==EditLine||editMode==EditBox){
  if(!editAnchorSet){editAnchor=q;editAnchorSet=true;editStatus="CHOOSE END";return;}
  editCells(editStroke(editAnchor,q,editMode==EditBox));editAnchorSet=false;return;
 }
 editCells({q});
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
 if(key>='1'&&key<='4'){editMode=key-'1';editAnchorSet=false;editStatus=editModes[editMode];return;}
 if(key=='o'){
  if(selected>=0&&selected<int(draft.size())){editCheckpoint();draft[selected].owner=(draft[selected].owner+1)%4;operatorId=draft[selected].owner;editStatus="UNSAVED";}
  else operatorId=(operatorId+1)%4;
 }
 if(key=='-'||key=='='){
  int delta=key=='-'?-1:1;
  if(selected>=0&&selected<int(draft.size())){editCheckpoint();draft[selected].price=clamp(draft[selected].price+delta,1,9);price=draft[selected].price;editStatus="UNSAVED";}
  else price=clamp(price+delta,1,9);
 }
 if(key=='p'){
  int i=propAt(spot());if(i>=0){auto &a=draft[i];brush=a.type;operatorId=a.owner;price=a.price;editLayer=propLayer(brush);filter.clear();editStatus="SAMPLED";return;}
  editStatus="EMPTY CELL";
 }
 if(key==27){discardDraft();return;}
 if(key==13){saveDraft(true);return;}
 if(key=='s'){saveDraft(false);return;}
 if(key=='e'){editStatus=world.write(draft,editorExport())?"EXPORTED TO DOCUMENTS":"EXPORT FAILED";return;}
 if(key=='v'||key==1073741893){playDraft();return;}
 if(key=='l'){editLayer=(editLayer+1)%4;editStatus=editLayers[editLayer];return;}
 if(key=='h'){editVisible^=1u<<editLayer;editStatus=(editVisible&(1u<<editLayer))?"LAYER SHOWN":"LAYER HIDDEN";return;}
 if(key=='a'){editVisible=15;editStatus="ALL LAYERS SHOWN";return;}
 if(key=='x'&&selected>=0&&selected<int(draft.size())){editCheckpoint();draft.erase(draft.begin()+selected);selected=-1;editStatus="UNSAVED";return;}
 if(key=='d'&&selected>=0&&selected<int(draft.size())){
  Prop copy=draft[selected];V q=spot();if(samePlace(copy.p,q,2))q.x+=32;
  if(q.x>=0&&q.x<MX&&q.y>=0&&q.y<MY){editCheckpoint();copy.p=q;draft.push_back(copy);selected=int(draft.size())-1;editStatus="DUPLICATED";}return;
 }
 if(selected>=0&&selected<int(draft.size())&&(key==1073741904||key==1073741903||key==1073741906||key==1073741905)){
  V delta{double((key==1073741903)-(key==1073741904))*32,double((key==1073741905)-(key==1073741906))*32};
  V q=draft[selected].p+delta;if(q.x>=0&&q.x<MX&&q.y>=0&&q.y<MY){editCheckpoint();draft[selected].p=q;editStatus="UNSAVED";}return;
 }
 if(key=='u'||key=='r'){
  auto &from=key=='u'?history:future;auto &to=key=='u'?future:history;
  if(!from.empty()){to.push_back(move(draft));draft=move(from.back());from.pop_back();selected=-1;editAnchorSet=false;editStatus="UNSAVED";}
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
