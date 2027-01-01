// Street races on the three tracks, included inside class Game.
struct Rival{double at=0,speed=0,top=0,lane=0,side=0;bool done=false;V p;double angle=0;U color=0;};
struct StreetRace{
 int track=-1,gate=0;
 double go=0;
 vector<V> line;
 vector<double> along;
 vector<Rival> rivals;
 V grid;
} race;
int mudEvent=0;
// Best times per track, then one for each extra mud event.
double bestTime[trackCount+mudEventCount-1]{};
const RaceTrack &raceRules(int t)const{return t==mudTrack?mudEvents[mudEvent]:raceTracks[t];}
int entryFee(int t)const{return friendStage[Lou]==Friend?raceRules(t).fee/2:raceRules(t).fee;}
void nextMudEvent(){
 if(race.track>=0||mounted<0||trackNear(me().p)!=mudTrack)return;
 mudEvent=(mudEvent+1)%mudEventCount;tone=1;
}
static constexpr int lapGates=16;

static V trackStart(int t){return imageMapOrigin()+trackCourse(t)[0]*imageScale;}
// A draft that has lost its track road has no races there.
bool trackReady(int t){return referenceCanvas()&&editedRoad(trackStart(t));}
int trackNear(V p){
 for(int t=0;t<trackCount;t++)if((p-trackStart(t)).len()<700&&trackReady(t))return t;
 return -1;
}
V coursePoint(double at,V *heading=nullptr)const{
 double total=race.along.back();
 if(race.track!=dragTrack){at=fmod(at,total);if(at<0)at+=total;}
 size_t i=1;
 while(i+1<race.along.size()&&race.along[i]<at)i++;
 V d=(race.line[i]-race.line[i-1]).unit();
 if(heading)*heading=d;
 return race.line[i-1]+d*(at-race.along[i-1]);
}
double raceLength()const{
 return race.track==dragTrack?dragDistance:race.along.back()*raceRules(race.track).laps;
}
V raceGate()const{
 return coursePoint((race.gate%lapGates+1)*race.along.back()/lapGates);
}
int racePlace()const{
 double mine=race.track==dragTrack?(s.h[s.active].p-race.line[0]).dot((race.line[1]-race.line[0]).unit()):
  race.gate*race.along.back()/lapGates;
 int place=1;
 for(auto &r:race.rivals)place+=r.done||r.at>mine;
 return place;
}
void streetRaceAction(){
 if(race.track>=0){endRace("RACE FORFEIT");return;}
 int t=trackNear(me().p);
 if(t<0){note("RACE TRACKS ARE MARKED ON THE GPS MAP",4);return;}
 const RaceTrack &track=raceRules(t);
 if(chapter==Chase||chapter==Roadblock||chapter==Swamp||streetStars){note("LOSE THE COPS FIRST");return;}
 if(mounted<0||parking[mounted].hp<=0||
    (parking[mounted].type!=ParkedCar&&parking[mounted].type!=ParkedMotor&&parking[mounted].type!=ParkedPickup&&
     parking[mounted].type!=ParkedVan&&parking[mounted].type!=SwampBuggy)){note("BRING A CAR TO THE START LINE");return;}
 if(me().money<entryFee(t)){note("ENTRY IS "+money(entryFee(t)));return;}
 me().money-=entryFee(t);
 race={};race.track=t;
 for(V p:trackCourse(t))race.line.push_back(imageMapOrigin()+p*imageScale);
 race.along={0};
 for(size_t i=1;i<race.line.size();i++)race.along.push_back(race.along.back()+(race.line[i]-race.line[i-1]).len());
 V heading;V start=coursePoint(0,&heading),side=heading.left();
 race.grid=start+side*44;
 autopilot=false;hasDestination=false;gpsLine.clear();autoSpeed=0;
 auto &car=parking[mounted];
 car.p=me().p=race.grid;car.angle=me().a=atan2(heading.y,heading.x);car.speed=0;
 traffic.erase(remove_if(traffic.begin(),traffic.end(),[&](const TrafficAuto &c){return (c.p-start).len()<900;}),traffic.end());
 constexpr U paints[]={0x6496cc,0xffba54,0xbb81b5};
 constexpr double pace[]={232,218,245};
 for(int i=0;i<track.rivals;i++){
  Rival r;r.at=i?-90:0;r.lane=r.side=i==1?44:-44;r.color=paints[i];
  r.top=pace[i]+int(cityRoll()*18)+(t==mudTrack&&mudEvent==duelEvent?22:0);
  V d;r.p=coursePoint(r.at,&d)+d.left()*r.side;r.angle=atan2(d.y,d.x);
  race.rivals.push_back(r);
 }
 race.go=s.time+3;tone=3;
 note(string(track.name)+" / "+(t==dragTrack?"DO NOT JUMP THE LIGHTS":to_string(track.laps)+" LAPS"),4);
}
void endRace(const string &text){
 race={};note(text,6);tone=3;
}
void raceTick(double dt){
 int t=race.track;
 if(t<0)return;
 if(mounted<0||parking[mounted].hp<=0||s.time<arrestedUntil||streetStars||
    trackGap(me().p,race.line)>1500){endRace("RACE FORFEIT");return;}
 autopilot=false;
 if(s.time<race.go){
  if(t!=dragTrack){parking[mounted].p=me().p=race.grid;parking[mounted].speed=0;}
  else if((me().p-race.grid).len()>40){endRace("FALSE START / ENTRY LOST");}
  return;
 }
 double length=raceLength();
 int finished=0;
 for(size_t i=0;i<race.rivals.size();i++){
  Rival &r=race.rivals[i];
  Footing ground=footing(r.p);
  double top=(r.done?90.:r.top)*surfaceFeel(ground,ParkedPickup).top;
  r.speed=min(top,r.speed+150*surfaceFeel(ground,ParkedPickup).power*dt);
  // Rivals dig themselves in now and then too.
  if(ground==OnMud&&!r.done&&cityRoll()<dt*.25)r.speed*=.35;
  // The drag strip ends in a shutdown area, not a wall.
  if(t==dragTrack&&r.at>length+900)r.speed=0;
  double at=r.at+r.speed*dt;
  auto blocked=[&](V p,double angle){
   auto hit=[&](V q,double a){return carsTouch(p,angle,q,a)&&(p-q).len()<(r.p-q).len();};
   if(hit(me().p,parking[mounted].angle))return true;
   // Only give way to cars in front, so two rivals never wait on each other.
   for(auto &o:race.rivals)if(&o!=&r&&(o.at>r.at||(o.at==r.at&&&o<&r))&&hit(o.p,o.angle))return true;
   return false;
  };
  bool moved=false;
  for(double lane:{r.lane,-r.lane}){
   double shift=r.side+clamp(lane-r.side,-90*dt,90*dt);
   V d;V p=coursePoint(at,&d);p=p+d.left()*shift;
   double angle=atan2(d.y,d.x);
   if(blocked(p,angle))continue;
   r.lane=lane;r.side=shift;r.at=at;r.p=p;r.angle=angle;moved=true;break;
  }
  if(!moved)r.speed*=.5;
  if(r.at>=length)r.done=true;
  finished+=r.done;
 }
 bool won;
 if(t==dragTrack){
  V along=(race.line[1]-race.line[0]).unit(),d=me().p-race.line[0];
  won=d.dot(along)>=length&&abs(d.dot(along.left()))<160;
 }else{
  if((me().p-raceGate()).len()<260){
   if(++race.gate%lapGates==0&&race.gate<lapGates*raceRules(t).laps)
    note("LAP "+to_string(race.gate/lapGates+1)+" OF "+to_string(raceRules(t).laps),2);
  }
  won=race.gate>=lapGates*raceRules(t).laps;
 }
 if(won){
  int place=1+finished;
  double time=s.time-race.go;
  const RaceTrack &rules=raceRules(t);
  int pay=place==1?rules.prize:place==2&&rules.rivals>1?rules.fee:0;
  me().money+=pay;
  double &record=bestTime[t==mudTrack&&mudEvent?trackCount+mudEvent-1:t];
  bool best=!record||time<record;
  if(best)record=time;
  endRace((place==1?string("YOU WIN"):"FINISHED "+to_string(place))+" / "+raceSeconds(time)+
   (best?" BEST":"")+(pay?" / +"+money(pay):""));
  if(place==1&&t==mudTrack)mudWon();
 }else if(finished==int(race.rivals.size()))endRace("YOU LOST THE RACE");
}
static string raceSeconds(double t){
 int tenths=int(t*10);
 return to_string(tenths/10)+"."+to_string(tenths%10)+"S";
}
string raceStatus(){
 if(race.track<0){
  int t=mounted>=0?trackNear(me().p):-1;
  return t<0?"":"T  RACE "+string(raceRules(t).name)+" / "+money(entryFee(t))+" ENTRY"+(t==mudTrack?" / B NEXT EVENT":"");
 }
 if(s.time<race.go)return "GET READY  "+to_string(int(ceil(race.go-s.time)));
 string lap=race.track==dragTrack?"":"LAP "+to_string(min(raceRules(race.track).laps,race.gate/lapGates+1))+
  "/"+to_string(raceRules(race.track).laps)+"   ";
 return lap+"PLACE "+to_string(racePlace())+"   "+raceSeconds(s.time-race.go)+"   T QUITS";
}
