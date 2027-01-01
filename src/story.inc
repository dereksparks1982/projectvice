// Included inside Game. The opening: run for Mangrove Cove, ditch the Camaro at
// the roadblock, lose the cops in the swamp, then get the car out of impound.
enum Chapter{NoStory,Chase,Roadblock,Swamp,HeadHome,Impound,StoryDone};
struct Cop{V p;double angle=0,steps=0;bool foot=false;int hp=8;bool swat=false;double fireAt=0;double speed=0,avoidUntil=0;int avoidSide=0;};

int chapter=NoStory;
int homeConversation=0;
vector<Cop> cops;
V roadblockAt,swampAt,coveAt,impoundAt,copsLook;
double pinned=0,hidden=0,closest=0,backupAt=0;
double arrestedUntil=0;
bool queuedTraffic=false,kitDriving=false,spikesDown=false,lateEscape=false;
V spikeAt,spikePrevious;
int rayShots=0,prologueAmmo=0;
double swapAt=0;

// Ray cannot shoot straight, so Kit hands over the wheel and keeps the gun.
void takeTheWheel(){
 kitDriving=autopilot=hasDestination=false;gpsLine.clear();autoSpeed=0;
 note("KIT: YOU CAN'T SHOOT! TAKE THE WHEEL, I'VE GOT THE GUN.",6);
}
V imageSpot(double x,double y)const{return imageMapOrigin()+V{x*imageScale,y*imageScale};}
V dryGround(V around,double offRoad=0){
 for(int r=0;r<=960;r+=32)
  for(int i=0;i<16;i++){
   V p=around+dir(i*PI/8)*double(r);
   if(walk(p)&&openAt(p,14)&&!editedRoad(p)&&(!offRoad||nearestNode(p,offRoad)<0))return p;
  }
 return around;
}
void beginStory(){
 chapter=Chase;pinned=hidden=0;
 streetStars=3;
 int best=-1;V middle=imageSpot(470,198);
 for(int i=0;i<int(nodes.size());i++)
  if(lines[nodes[i].road].kind==2&&(best<0||(nodes[i].p-middle).len()<(nodes[best].p-middle).len()))best=i;
 roadblockAt=best<0?middle:nodes[best].p;
 swampAt=dryGround(imageSpot(470,211),420);
 coveAt=dryGround(imageSpot(215,232));
 impoundAt=dryGround(imageSpot(690,290));
 cops.clear();
 for(int lane:{-1,1})cops.push_back({me().p+V{640,lane*24.},PI});
 for(int side:{-64,0,64}){
  StreetVehicle car{ParkedCar,roadblockAt+V{0,double(side)},PI/2};
  car.police=car.barricade=true;car.color=0x24293d;parking.push_back(car);
 }
 closest=(me().p-roadblockAt).len();backupAt=0;
 arrowFrom=s.time;arrowDown=false;
 streetCameraTarget=0;alignStreetCamera();streetCameraAngle=streetCameraTarget;
 kitDriving=planRoute(roadblockAt);spikesDown=lateEscape=false;rayShots=0;
 prologueAmmo=gear[Pistol].mag;swapAt=s.time+9;
 policeHelicopters={{me().p+V{320,-240}}};
 lastKnown=me().p;
 note("KIT: COPS BEHIND US! I'LL DRIVE, SHOOT IF YOU CAN!",6);
}
void queueRoadblockTraffic(){
 int n=nearestNode(roadblockAt,120);
 if(n<0)return;
 int road=nodes[n].road;
 for(int side:{-1,1})for(int i=0;i<6;i++){
  TrafficAuto car{};car.road=road;car.way=-side;car.s=clamp(nodes[n].s+side*(160+i*110.),0.,lines[road].length());
  V heading;car.p=lanePoint(car,&heading);car.angle=atan2(heading.y,heading.x);
  const auto &design=cityVehicleDesigns[i%size(cityVehicleDesigns)];
  car.color=design.color;car.roadblockQueue=true;
  car.model=cityModelOffset+design.sprite;car.type=design.type;
  if(none_of(traffic.begin(),traffic.end(),[&](const TrafficAuto &other){return carsTouch(car.p,car.angle,other.p,other.angle);})&&
    none_of(parking.begin(),parking.end(),[&](const StreetVehicle &other){return carsTouch(car.p,car.angle,other.p,other.angle);}))
   traffic.push_back(car);
 }
 queuedTraffic=true;
}
V storyGoal(){
 // First find the buggy, then head home in it.
 if(chapter==HeadHome&&(me().p-coveAt).len()>=160&&(mounted<0||parking[mounted].type!=SwampBuggy))
  for(auto &v:parking)if(v.type==SwampBuggy)return v.p;
 return chapter==Chase||chapter==Roadblock?roadblockAt:chapter==Swamp?swampAt:chapter==Impound?impoundAt:coveAt;
}
string storyObjective(){
 string task;
 if(chapter==Chase)task=kitDriving?"CLICK TO SHOOT / AMMO "+to_string(prologueAmmo):"OUTRUN THE COPS / AMMO "+to_string(prologueAmmo);
 else if(chapter==Roadblock)task="ROADBLOCK AHEAD / F TO BAIL EARLY";
 else if(chapter==Swamp)task="RUN SOUTH / HIDE IN THE SWAMP";
 else if(chapter==HeadHome)task=(me().p-coveAt).len()<160?
  (mounted>=0?"F / GET OUT AT THE SAFE HOUSE":"F / ENTER THE SAFE HOUSE"):
  mounted>=0&&parking[mounted].type==SwampBuggy?
  "CUT THROUGH THE SWAMP TO MANGROVE COVE":"F / TAKE THE SWAMP BUGGY";
 else if(chapter==Impound){
  if((me().p-impoundAt).len()<80)return "E  BUY BACK THE CAMARO / $"+to_string(impoundFee);
  task="CAMARO IS IN PEN CITY IMPOUND";
 }else return "";
 V d=storyGoal()-me().p;
 string way=abs(d.y)>abs(d.x)*.4?(d.y<0?"N":"S"):"";
 if(abs(d.x)>abs(d.y)*.4)way+=d.x<0?"W":"E";
 return task+" / "+way+" "+to_string(int(d.len()/32));
}
bool copsSee(){
 return any_of(cops.begin(),cops.end(),[&](const Cop &c){return c.hp>0&&sightLine(c.p,me().p);})||
  any_of(policeHelicopters.begin(),policeHelicopters.end(),[&](const PoliceHelicopter &h){return helicopterSees(h);});
}
// Failing rewinds to the start of the chase to live it over.
void rewind(const char *why){
 beginRidePreview();camera=focus();rewindUntil=s.time+2.5;note(why,5);
}
void leaveCruisers(){
 for(auto &c:cops)if(!c.foot&&c.hp>0){
  StreetVehicle car{ParkedCar,c.p,c.angle};car.police=true;car.color=0x24293d;parking.push_back(car);
  c.foot=true;c.hp=3;
  V exit=c.p+dir(c.angle).left()*40;if(walk(exit))c.p=exit;
 }
}
void busted(){
 if(s.time<arrestedUntil)return;
 if(mounted>=0){
  auto &car=parking[mounted];car.speed=0;
  V exit=car.p+dir(car.angle).left()*40;
  if(walk(exit))me().p=exit;
  mounted=-1;
 }
 leaveCruisers();autopilot=false;arrestedUntil=s.time+2.5;note("BUSTED",3);
 if(!cops.empty())cops.front().p=me().p+V{28,0};
}
void chaseCruiser(Cop &c,V target,double dt){
 V delta=target-c.p;
 double desiredAngle=atan2(delta.y,delta.x);
 auto clearAhead=[&](double angle){
  V q=c.p+dir(angle)*65;
  return rideGround(q,ParkedCar)&&!carBlocks(c.p,q,angle,&c,false);
 };
 if(delta.len()<=200)c.avoidSide=0;
 else if(s.time>=c.avoidUntil){
  c.avoidSide=0;
  if(!clearAhead(desiredAngle)){
   for(int side:{-1,1})if(clearAhead(desiredAngle+side*.7)){
    c.avoidSide=side;c.avoidUntil=s.time+1;break;
   }
  }
 }
 double aim=desiredAngle+c.avoidSide*.7;
 double turn=clamp(remainder(aim-c.angle,2*PI),-1.6*dt,1.6*dt);
 c.angle+=turn;
 double desiredSpeed=clamp((delta.len()-110)*1.3,0.,300.);
 desiredSpeed*=clamp(1-abs(remainder(aim-c.angle,2*PI))/PI,.35,1.);
 c.speed+=clamp(desiredSpeed-c.speed,-400*dt,200*dt);
 V q=c.p+dir(c.angle)*(c.speed*dt);
 if(!rideGround(q,ParkedCar)||carBlocks(c.p,q,c.angle,&c)){c.speed=0;return;}
 c.p=q;
}
void storyTick(double dt){
 if(arrestedUntil){
  if(s.time<arrestedUntil)return;
  if(chapter==NoStory||chapter>HeadHome){
   arrestedUntil=0;streetStars=0;streetSurrenderAsked=false;file().yielded=false;cops.clear();pinned=0;
   me().p=camera=referenceCanvas()?impoundAt:dryGround(yards.empty()?me().p:yards.front()+V{96,0});
   note("RELEASED / PROPERTY RETURNED",5);return;
  }
  rewind("ESCAPE THE COPS / KIT: LET'S TRY THAT AGAIN");return;
 }
 if(chapter==NoStory||chapter>=HeadHome)return;
 V p=me().p;
 if(chapter<=Roadblock&&!queuedTraffic&&(p-roadblockAt).len()<1800)queueRoadblockTraffic();
 if(chapter<=Roadblock){
  double away=(p-roadblockAt).len();closest=min(closest,away);
  if(away>closest+900){rewind("WRONG WAY / DEJA VU... TRY AGAIN");return;}
 }
 if(kitDriving&&(mounted<0||prologueAmmo<=0||s.time>=swapAt))takeTheWheel();
 if(chapter==Chase&&p.x<roadblockAt.x+900){
  if(kitDriving)takeTheWheel();
  chapter=Roadblock;arrowFrom=s.time;arrowDown=true;
  spikeAt=roadblockAt+V{320,0};spikePrevious=p;spikesDown=true;
  note("KIT: ROADBLOCK AHEAD! BAIL EARLY AND RUN SOUTH!",5);
 }
 if(spikesDown&&chapter==Roadblock&&mounted>=0){
  auto &car=parking[mounted];
  V motion=p-spikePrevious;
  bool crossed=abs(motion.x)>.001&&(spikeAt.x-spikePrevious.x)/motion.x>=0&&
   (spikeAt.x-spikePrevious.x)/motion.x<=1&&
   abs(spikePrevious.y+motion.y*((spikeAt.x-spikePrevious.x)/motion.x)-spikeAt.y)<110;
  if(!car.flat&&((abs(p.x-spikeAt.x)<24&&abs(p.y-spikeAt.y)<110)||crossed)){
   car.flat=true;car.speed=car.lateral=0;autopilot=false;
   note("SPIKES! CAR STOPPED / F TO BAIL",5);
  }
  spikePrevious=p;
 }
 // Wrecked cruisers are replaced for as long as the car chase lasts.
 if(chapter==Chase&&none_of(cops.begin(),cops.end(),[](const Cop &c){return c.hp>0;})){
  if(!backupAt)backupAt=s.time+5;
  else if(s.time>=backupAt){
   backupAt=0;
   cops.push_back({p+(p-roadblockAt).unit()*600,PI});
   note("KIT: MORE OF THEM BEHIND US!",3);
  }
 }
 if(chapter<Swamp&&mounted<0){
  auto camaro=find_if(parking.begin(),parking.end(),[](const StreetVehicle &v){return v.color==camaroBlue;});
  lateEscape=(spikesDown&&abs(p.x-spikeAt.x)<160)||
   (camaro!=parking.end()&&(camaro->flat||camaro->hp<=0));
  chapter=Swamp;copsLook=p;
  leaveCruisers();
  for(int side:{-40,40})cops.push_back({roadblockAt+V{0,double(side)},0,0,true,3});
  note("RAY: FORGET THE MONEY! RUN SOUTH INTO THE SWAMP!",7);
 }
 bool seen=copsSee(),caught=false;
 if(seen)copsLook=p;
 for(auto &c:cops){
  if(c.hp<=0)continue;
  if(c.foot){
   V goal=seen?p:copsLook;
   stepToward(c.p,goal,lateEscape?110:85,dt,c.angle,c.steps);
   caught|=(c.p-p).len()<28;
  }else{
   caught|=(p-c.p).len()<=125;
   chaseCruiser(c,p,dt);
  }
 }
 // A car that stops beside them has a moment to pull away again.
 pinned=caught&&(mounted<0||abs(parking[mounted].speed)<40)?pinned+dt:0;
 if(pinned>(mounted<0?.3:2)){busted();return;}
 if(chapter!=Swamp)return;
 hidden=!seen&&mounted<0&&(p-swampAt).len()<110?hidden+dt:0;
 if(hidden>0&&hidden<=dt)note("KIT: STAY DOWN. DON'T MOVE.",5);
 if(hidden<6)return;
 chapter=HeadHome;cops.clear();streetStars=0;streetSurrenderAsked=false;
 reports.erase(remove_if(reports.begin(),reports.end(),[](const Report &r){return !r.crew;}),reports.end());
 vector<StoredWeapon> cargo;
 for(auto &car:parking)if(car.color==camaroBlue)cargo=car.cargo;
 parking.erase(remove_if(parking.begin(),parking.end(),[](const StreetVehicle &v){
  return v.color==camaroBlue;}),parking.end());
 if(yards.size()>1)towed.push_back({1,ParkedCar,camaroBlue,true,worldClock+crushAfter,move(cargo)});
 arrowFrom=s.time;arrowDown=false;
 note("KIT: SWAMP BUGGY HERE! FOLLOW THE ARROW, CUT THROUGH THE SWAMP.",7);autosave();
}
bool enterPrologueHome(){
 if(chapter!=HeadHome||mounted>=0||(me().p-coveAt).len()>120)return false;
 if(none_of(parking.begin(),parking.end(),[&](const StreetVehicle &v){
  return v.type==SwampBuggy&&v.mine&&(v.p-coveAt).len()<200;
 })){note("BRING THE SWAMP BUGGY TO THE SAFE HOUSE FIRST",4);return true;}
 homeConversation=0;view=17;mouse.held=false;
 return true;
}
void advanceHomeConversation(){
 if(++homeConversation<5)return;
 for(auto &car:parking)if(car.type==SwampBuggy&&car.mine&&(car.p-coveAt).len()<200){
  car.color=0x8e4249;car.plate=100000+unsigned(cityRoll()*900000);break;
 }
 bool waiting=any_of(towed.begin(),towed.end(),[](const Towed &t){return t.color==camaroBlue;});
 chapter=waiting?Impound:StoryDone;health=100;view=0;
 note("NEW PAINT AND PLATES / Y HERE FOR CHOP SHOP JOBS",6);autosave();
}
