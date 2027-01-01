// Included inside Game. The opening: run for Mangrove Cove, ditch the Camaro at
// the roadblock, lose the cops in the swamp, then get the car out of impound.
enum Chapter{NoStory,Chase,Roadblock,Swamp,HeadHome,Impound,StoryDone};
struct Cop{V p;double angle=0,steps=0;bool foot=false;};
static constexpr int impoundFee=150;

int chapter=NoStory;
vector<Cop> cops;
V roadblockAt,swampAt,coveAt,impoundAt,copsLook;
double pinned=0,hidden=0;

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
 int best=-1;V middle=imageSpot(470,198);
 for(int i=0;i<int(nodes.size());i++)
  if(lines[nodes[i].road].kind==2&&(best<0||(nodes[i].p-middle).len()<(nodes[best].p-middle).len()))best=i;
 roadblockAt=best<0?middle:nodes[best].p;
 swampAt=dryGround(imageSpot(470,211),420);
 coveAt=dryGround(imageSpot(215,232));
 impoundAt=dryGround(imageSpot(690,290));
 cops.clear();
 for(int lane:{-1,1})cops.push_back({me().p+V{640,lane*24.},PI});
 note("KIT: COPS BEHIND US. GET TO MANGROVE COVE!",6);
}
V storyGoal(){
 return chapter==Swamp?swampAt:chapter==Impound?impoundAt:coveAt;
}
string storyObjective(){
 string task;
 if(chapter==Chase)task="OUTRUN THE COPS TO MANGROVE COVE";
 else if(chapter==Roadblock)task="ROADBLOCK / F TO DITCH THE CAMARO";
 else if(chapter==Swamp)task="HIDE IN THE SWAMP";
 else if(chapter==HeadHome)task="LIE LOW IN MANGROVE COVE";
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
 return any_of(cops.begin(),cops.end(),[&](const Cop &c){return sightLine(c.p,me().p);});
}
void busted(){
 beginRidePreview();camera=focus();note("BUSTED / KIT: LET'S RUN THAT BACK",5);
}
void storyTick(double dt){
 if(chapter==NoStory||chapter>=HeadHome){
  if(chapter==HeadHome&&(me().p-coveAt).len()<90){
   chapter=Impound;health=100;
   note("MANGROVE COVE / RAY: HOME. NOBODY HERE TALKS TO COPS.",8);
  }
  return;
 }
 V p=me().p;
 if(chapter==Chase&&p.x<imageSpot(500,0).x){
  chapter=Roadblock;note("KIT: ROADBLOCK AHEAD! BAIL OUT!",5);
 }
 if(chapter<Swamp&&mounted<0){
  chapter=Swamp;copsLook=p;
  for(auto &c:cops)c.foot=true;
  for(int side:{-40,40})cops.push_back({roadblockAt+V{0,double(side)},0,0,true});
  note("KIT: LEAVE IT! INTO THE SWAMP!",5);
 }
 if(chapter==Roadblock&&mounted>=0){
  auto &v=parking[mounted];
  if(v.p.x<roadblockAt.x+70){
   v.p.x=me().p.x=roadblockAt.x+70;v.speed=autoSpeed=0;autopilot=false;
  }
 }
 bool seen=copsSee(),caught=false;
 if(seen)copsLook=p;
 for(auto &c:cops){
  if(c.foot){
   V goal=seen?p:copsLook;
   stepToward(c.p,goal,85,dt,c.angle,c.steps);
   caught|=(c.p-p).len()<28;
  }else if((p-c.p).len()>110){
   V d=(p-c.p).unit();c.angle=atan2(d.y,d.x);c.p=c.p+d*(200*dt);
  }else caught=true;
 }
 // A car that stops beside them has a moment to pull away again.
 pinned=caught&&(mounted<0||abs(parking[mounted].speed)<40)?pinned+dt:0;
 if(pinned>(mounted<0?.3:2)){busted();return;}
 if(chapter!=Swamp)return;
 hidden=!seen&&mounted<0&&(p-swampAt).len()<110?hidden+dt:0;
 if(hidden>0&&hidden<=dt)note("KIT: STAY DOWN. DON'T MOVE.",5);
 if(hidden<6)return;
 chapter=HeadHome;cops.clear();
 parking.erase(remove_if(parking.begin(),parking.end(),[](const StreetVehicle &v){
  return v.color==camaroBlue;}),parking.end());
 note("THE COPS GAVE UP / THE CAMARO GOT TOWED",7);
}
bool claimCamaro(){
 if(chapter!=Impound||mounted>=0||(me().p-impoundAt).len()>=80)return false;
 if(me().money<impoundFee){note("IMPOUND FEE IS $"+to_string(impoundFee));return true;}
 me().money-=impoundFee;chapter=StoryDone;
 StreetVehicle camaro{ParkedCar,impoundAt,PI};camaro.color=camaroBlue;
 parking.push_back(camaro);
 note("THE CAMARO IS YOURS AGAIN / F TO DRIVE",6);return true;
}
