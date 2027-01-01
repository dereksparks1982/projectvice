// Included inside Game. Street life for the playtest: traffic, autopilot,
// witnesses and the crew that answers for an attacked worker.
struct RoadLine{vector<V> p;vector<double> at;int kind=1;bool track=false;
 double length()const{return at.empty()?0:at.back();}
 V point(double s,V *heading=nullptr)const{
  size_t i=std::lower_bound(at.begin(),at.end(),s)-at.begin();
  i=clamp<size_t>(i,1,p.size()-1);
  double span=at[i]-at[i-1];
  if(heading)*heading=(p[i]-p[i-1]).unit();
  return p[i-1]+(p[i]-p[i-1])*(span>0?clamp((s-at[i-1])/span,0.,1.):0.);
 }
};
struct RoadNode{V p;int road;double s;vector<int> links;};
struct RoadCross{V p;int a,b;double sa,sb;};
struct TrafficAuto{int road,way;double s,v=0,want=190,angle=0;V p;U color;int hp=6;bool roadblockQueue=false;double stuck=0;unsigned model=0;int type=ParkedCar;};
// A look is all a witness can give: clothes, and the vehicle if there was one.
struct Look{int coat=0,vehicle=-1;U paint=0;};
struct Person{int id,kind;V p,goal;int hp=1;double angle=0,steps=0,sawAt=-1e9;V sawFrom;Look saw;int caseSeen=0;bool hired=false;int weapon=Fists;bool mobile=false;double down=0;};
struct Report{int witness;double due;Look look;V scene;bool mobile=true,crew=true;V caller{},phone{};vector<V> path{};size_t step=0;};
struct Hunter{V p,goal;int hp=2;bool boss=false,chasing=false;double seen=-1e9,hit=0,angle=0,steps=0;};
enum PersonKind{Passerby,CallGirl,Fisher,Wealthy};
static constexpr double sightRange=280,reportDelay=25,huntDelay=45;

static constexpr U camaroBlue=0x2f6396;

bool kitWith=false,arrowDown=false;
struct Shot{V a,b;double until;};
vector<Shot> shots;
double shotReady=0,kitReady=0,rewindUntil=0,arrowFrom=-1e9,autoStuck=0;
int kitShots=0;
V kitAt;
double kitAngle=0,kitSteps=0;
double kitDownUntil=0,rayDownUntil=0;
int rayHospitalPending=0;
vector<RoadLine> lines;
vector<RoadNode> nodes;
vector<RoadCross> roadCrosses;
unordered_map<long long,vector<int>> nodeCells;
vector<TrafficAuto> traffic;
vector<Person> people;
vector<Report> reports;
vector<Hunter> hunters;
vector<int> knownCoats;
vector<pair<int,U>> knownCars;
vector<V> gpsLine;
size_t gpsStep=0;
V gpsGoal,scene,lastKnown;
bool cityLive=false,hasDestination=false,autopilot=false,feud=false,feudOver=false,bossOut=false;
double autoSpeed=0,health=100,huntAt=-1,sceneTime=-1e9,nextWave=0,populateAt=0;
int nextPerson=1,caseId=0,crewDown=0;
unsigned cityRng=1983;

double cityRoll(){cityRng=cityRng*1664525u+1013904223u;return (cityRng>>8)/16777216.;}
static long long nodeCell(int x,int y){return (static_cast<long long>(x)<<32)^static_cast<unsigned>(y);}
vector<int> nodesNear(V p,double radius)const{
 vector<int> found;
 for(int y=int((p.y-radius)/256);y<=int((p.y+radius)/256);y++)
  for(int x=int((p.x-radius)/256);x<=int((p.x+radius)/256);x++){
   auto i=nodeCells.find(nodeCell(x,y));if(i==nodeCells.end())continue;
   for(int n:i->second)if((nodes[n].p-p).len()<=radius)found.push_back(n);
  }
 return found;
}
int nearestNode(V p,double radius)const{
 int best=-1;double distance=radius;
 for(int n:nodesNear(p,radius)){double d=(nodes[n].p-p).len();if(d<=distance){distance=d;best=n;}}
 return best;
}
void buildStreets(){
 lines.clear();nodes.clear();roadCrosses.clear();nodeCells.clear();
 for(auto &road:roadPaths){
  RoadLine line;line.kind=road.kind;
  for(V p:roadCurve(road)){
   if(line.p.empty())line.at.push_back(0);
   else line.at.push_back(line.at.back()+(p-line.p.back()).len());
   line.p.push_back(p);
  }
  if(line.p.size()<2||line.length()<64)continue;
  int id=int(lines.size()),count=int(ceil(line.length()/48));
  // Race tracks and their access lanes get no traffic or signals.
  line.track=referenceCanvas()&&(all_of(line.p.begin(),line.p.end(),[](V p){
   V q=(p-imageMapOrigin())*(1./imageScale);
   for(int t=0;t<trackCount;t++)if(trackGap(q,trackCourse(t))<3)return true;
   return false;
  })||any_of(raceTracks,raceTracks+trackCount,[&](const RaceTrack &t){
   return (line.p.front()-imageMapOrigin()-trackCourse(int(&t-raceTracks))[0]*imageScale).len()<16;
  }));
  if(!line.kind)for(double at=0;at<=line.length();at+=24){
   V p=line.point(at);
   for(int dx=-32;dx<=32;dx+=32)for(int dy=-32;dy<=32;dy+=32)looseRoads.insert(terrainKey(p+V{double(dx),double(dy)}));
  }
  lines.push_back(move(line));
  for(int i=0;i<=count;i++){
   double at=lines[id].length()*i/count;
   RoadNode node{lines[id].point(at),id,at,{}};
   int n=int(nodes.size());
   if(i){node.links.push_back(n-1);nodes[n-1].links.push_back(n);}
   nodeCells[nodeCell(int(node.p.x/256),int(node.p.y/256))].push_back(n);
   nodes.push_back(move(node));
  }
 }
 for(int n=0;n<int(nodes.size());n++)
  for(int m:nodesNear(nodes[n].p,40))if(m>n&&nodes[m].road!=nodes[n].road){
   nodes[n].links.push_back(m);nodes[m].links.push_back(n);
   if(lines[nodes[n].road].track||lines[nodes[m].road].track)continue;
   if(any_of(roadCrosses.begin(),roadCrosses.end(),[&](const RoadCross &c){
     return (c.p-nodes[n].p).len()<120;}))continue;
   roadCrosses.push_back({nodes[n].p,nodes[n].road,nodes[m].road,nodes[n].s,nodes[m].s});
  }
}
// Called whenever a playtest starts; roadless drafts stay quiet.
void beginCity(){
 traffic.clear();people.clear();reports.clear();hunters.clear();knownCoats.clear();knownCars.clear();gpsLine.clear();
 hasDestination=autopilot=feud=feudOver=bossOut=false;autoSpeed=0;health=100;huntAt=-1;sceneTime=-1e9;
 nextWave=populateAt=0;caseId=crewDown=0;nextPerson=1;cityRng=1983;kitWith=false;kitDownUntil=rayDownUntil=0;rayHospitalPending=homeConversation=radioEntry=0;chapter=NoStory;cops.clear();
 shots.clear();shotReady=kitReady=rewindUntil=autoStuck=0;kitShots=0;arrowFrom=-1e9;mouse.held=false;
 groundWeapons.clear();cashDrops.clear();race={};looseRoads.clear();ruts.clear();driftSmoke.clear();lastDriftSmoke=-1e9;bog=0;sceneCrew=false;wheelTab=wheelToggle=false;belt().weapon=Pistol;bag().carried|=bit(Pistol);
 arrestedUntil=0;queuedTraffic=kitDriving=spikesDown=lateEscape=false;prologueAmmo=0;job={};casualties.clear();medical={};nextCasualty=1;medicalCenters.clear();
 streetStars=0;streetSurrenderAsked=false;file().yielded=false;policeUnseen=0;grenades.clear();grenadeBlasts.clear();
 cityLive=terrainOnly&&!roadPaths.empty();
 towed.clear();tow={};yards.clear();worldClock=0;autosaveAt=s.time+autosaveEvery;menuPage=menuRow=0;confirmNew=false;
 if(!cityLive){lines.clear();nodes.clear();roadCrosses.clear();nodeCells.clear();return;}
 buildStreets();
 placeProperties();placeSocial();policeHelicopters.clear();helicopterBackupAt=0;
 placeYards();
 placeMedicalCenters();
 if(referenceCanvas()){
  swampAt=dryGround(imageSpot(470,211),420);
  coveAt=dryGround(imageSpot(215,232));impoundAt=dryGround(imageSpot(690,290));
 }
 me().money=max(me().money,200);
 if(referenceCanvas())startInCamaro();
 placeEscapeVehicles();
 placeJobCars();
 placeHelicopters();
 V p=me().p;
 int n=nearestNode(p,900);
 if(n<0&&!startSet&&!nodes.empty()){
  // No chosen start and no road in sight: begin beside the nearest one.
  for(int i=0;i<int(nodes.size());i++)if(n<0||(nodes[i].p-p).len()<(nodes[n].p-p).len())n=i;
 }
 if(n<0)return;
 V heading;lines[nodes[n].road].point(nodes[n].s,&heading);
 V curb=nodes[n].p+heading.left()*(roadWidth(lines[nodes[n].road].kind)*.5-16);
 if((nodes[n].p-p).len()>900){
  V beside=curb+heading.left()*40;
  me().p=camera=p=walk(beside)?beside:nodes[n].p;
 }
 if(mounted<0&&openAt(curb,14))parking.push_back({ParkedCar,curb,atan2(heading.y,heading.x)});
 for(int i=0;i<2;i++)spawnPerson(CallGirl,nodes[n].p,90,420);
}

#include "story.inc"
// Ray and Kit open in the old Camaro: at the chosen start, otherwise on the
// highway out of Pen City, running west for Mangrove Cove.
void startInCamaro(){
 V at=playStart;double angle=0;
 if(!startSet){
  V middle=imageMapOrigin()+V{560,213}*imageScale;
  int best=-1;
  for(int i=0;i<int(nodes.size());i++)
   if(lines[nodes[i].road].kind==2&&(best<0||(nodes[i].p-middle).len()<(nodes[best].p-middle).len()))best=i;
  if(best<0)return;
  V heading;lines[nodes[best].road].point(nodes[best].s,&heading);
  if(heading.x>0)heading=heading*-1;
  at=nodes[best].p+V{-heading.y,heading.x}*24.;angle=atan2(heading.y,heading.x);
 }else{
  int n=nearestNode(at,120);
  if(n>=0){V heading;lines[nodes[n].road].point(nodes[n].s,&heading);angle=atan2(heading.y,heading.x);}
 }
 if(!openAt(at,14))return;
 StreetVehicle camaro{ParkedCar,at,angle};camaro.color=camaroBlue;camaro.mine=true;
 parking.push_back(camaro);mounted=int(parking.size())-1;
 radioEntry=2;
 me().p=camera=kitAt=at;me().a=angle;me().car=-1;kitWith=true;streetCameraPending=true;
 if(!startSet)beginStory();
}
void kitTick(double dt){
 if(!kitWith)return;
 if(s.time<kitDownUntil)return;
 V p=me().p;
 if(mounted>=0||(p-kitAt).len()>600){kitAt=p;return;}
 if((p-kitAt).len()>46)stepToward(kitAt,p,150,dt,kitAngle,kitSteps);
}
bool sightLine(V a,V b)const{
 V d=b-a;double length=d.len();
 if(length>sightRange)return false;
 for(double t=16;t<length;t+=16)if(editedBuilding(a+d*(t/length)))return false;
 return roofAt(a)==roofAt(b);
}
Look currentLook(){
 Look look;look.coat=bag().coat;
 if(mounted>=0){look.vehicle=parking[mounted].type;look.paint=parking[mounted].color;}
 return look;
}
bool spawnPerson(int kind,V around,double nearest,double furthest){
 auto found=nodesNear(around,furthest);
 for(int tries=0;tries<12&&!found.empty();tries++){
  const RoadNode &node=nodes[found[size_t(cityRoll()*found.size())%found.size()]];
   if(lines[node.road].kind==2||!pedestrianArea(node.p))continue;
  if((node.p-around).len()<nearest)continue;
  V heading;lines[node.road].point(node.s,&heading);
  V p=node.p+heading.left()*((cityRoll()<.5?1:-1)*(roadWidth(lines[node.road].kind)*.5+14));
  if(!openAt(p)||editedRoad(p))continue;
  Person person;person.id=nextPerson++;person.kind=kind;person.p=person.goal=p;
  // Most folks around Mangrove Cove fish for a living.
  if(kind==Passerby&&referenceCanvas()&&(p-imageSpot(170,220)).len()<80*imageScale&&cityRoll()<.8)person.kind=Fisher;
  person.mobile=person.kind==Passerby&&mobileOwner(p);
  if(person.mobile)person.kind=Wealthy;
  if(person.kind==Fisher&&cityRoll()<.35)person.weapon=Knife;
  else if(person.kind==Passerby&&cityRoll()<.08)person.weapon=Snub;
  people.push_back(person);return true;
 }
 return false;
}
void spawnTraffic(V around){
 auto found=nodesNear(around,1400);
 if(found.empty())return;
 const RoadNode &node=nodes[found[size_t(cityRoll()*found.size())%found.size()]];
 if(!lines[node.road].kind||lines[node.road].track||(node.p-around).len()<(traffic.size()<8?220:620))return;
 for(auto &car:traffic)if((car.p-node.p).len()<150)return;
 const auto &design=cityVehicleDesigns[size_t(cityRoll()*size(cityVehicleDesigns))%size(cityVehicleDesigns)];
 TrafficAuto car{node.road,cityRoll()<.5?1:-1,node.s,0,150+cityRoll()*80,0,node.p,design.color};
 car.model=cityModelOffset+design.sprite;car.type=design.type;
 V heading;car.p=lanePoint(car,&heading);car.angle=atan2(heading.y,heading.x);car.v=car.want*.6;
 if(any_of(parking.begin(),parking.end(),[&](const StreetVehicle &v){return carsTouch(car.p,car.angle,v.p,v.angle);})||
    any_of(cops.begin(),cops.end(),[&](const Cop &c){return !c.foot&&carsTouch(car.p,car.angle,c.p,c.angle);}))return;
 traffic.push_back(car);
}
V lanePoint(const TrafficAuto &car,V *heading)const{
 V d;V p=lines[car.road].point(car.s,&d);d=d*car.way;
 if(heading)*heading=d;
 return p+V{-d.y,d.x}*24.;
}
bool greenFor(V heading)const{
 double phase=fmod(s.time,12.);
 return abs(heading.x)>abs(heading.y)?phase<5:phase>=6&&phase<11;
}
// Distance to whatever is in the way ahead: a car, a person or a red light.
double roomAhead(V p,V heading,const TrafficAuto *self){
 double room=1e6;
 auto obstacle=[&](V q,double length){
  V d=q-p;double ahead=d.dot(heading),side=abs(d.dot(heading.left()));
  if(ahead>0&&ahead<260&&side<28)room=min(room,ahead-length);
 };
 // Crossing traffic is handled by collision checks, not a same-lane following
 // gap; otherwise perpendicular drivers can deadlock an intersection.
 for(auto &car:traffic)if(&car!=self&&dir(car.angle).dot(heading)>.85)obstacle(car.p,72);
 for(auto &v:parking)if(self||mounted<0||&v!=&parking[mounted])obstacle(v.p,72);
 if(self&&mounted>=0)obstacle(me().p,72);
 // Some drivers yield to pedestrians; others do not react in time.
 if(self&&(self->color&1)){
  if(mounted<0)obstacle(me().p,44);
  if(kitWith&&mounted<0&&s.time>=kitDownUntil)obstacle(kitAt,44);
  for(auto &person:people)if(person.hp>0)obstacle(person.p,44);
 }
 for(auto &c:roadCrosses){
  V d=c.p-p;if(abs(d.x)>320||abs(d.y)>320)continue;
  if(!lines[c.a].kind||!lines[c.b].kind)continue;
  double wide=max(roadWidth(lines[c.a].kind),roadWidth(lines[c.b].kind))*.5;
  double stop=d.dot(heading)-wide-34;
  // Only stop short of the line; a car already in the box keeps moving.
  if(stop>-8&&stop<220&&abs(d.dot(heading.left()))<wide&&!greenFor(heading))room=min(room,max(0.,stop));
 }
 return room;
}
// Intelligent Driver Model (Treiber et al.): ease off as the gap closes.
static double followSpeed(double v,double want,double gap,double dt){
 double desired=12+v*.7+v*v/(2*sqrt(170.*260.));
 double pull=170*(1-pow(v/want,4)-pow(desired/max(1.,gap),2));
 return clamp(v+max(pull,-700.)*dt,0.,want);
}
static bool carsTouch(V a,double aa,V b,double ba){
 for(double i:{-18.,18.})for(double j:{-18.,18.})
  if((a+dir(aa)*i-b-dir(ba)*j).len()<32)return true;
 return false;
}
// True if moving a car from one spot to the next would press into another car.
// Moving apart is always allowed, so overlapping cars can free themselves.
bool carBlocks(V from,V to,double angle,const void *self,bool affectTraffic=true){
 auto hit=[&](V p,double a){return carsTouch(to,angle,p,a)&&
  (!carsTouch(from,angle,p,a)||(to-p).len()<(from-p).len());};
 bool blocked=false;
 for(auto &car:traffic)if(&car!=self&&hit(car.p,car.angle)){if(affectTraffic)car.v=0;blocked=true;}
 for(auto &v:parking)if(&v!=self&&v.type!=ParkedCycle&&!(v.type==Helipad&&mounted>=0&&&v==&parking[mounted])&&hit(v.p,v.angle))blocked=true;
 for(auto &c:cops)if(!c.foot&&&c!=self&&hit(c.p,c.angle))blocked=true;
 for(auto &r:race.rivals)if(hit(r.p,r.angle))blocked=true;
 if(medical.active&&&medical!=self&&hit(medical.p,medical.angle))blocked=true;
 return blocked;
}
static bool vehicleHitsPerson(V from,V to,double angle,V person){
 V forward=dir(angle),side=forward.left(),offset=person-from,move=to-from;
 if(move.len()<.001)return false;
 double along=offset.dot(forward),across=offset.dot(side);
 double travel=move.dot(forward),drift=move.dot(side);
 return along>=min(0.,travel)-42&&along<=max(0.,travel)+42&&
        across>=min(0.,drift)-24&&across<=max(0.,drift)+24;
}
void hitKit(V from,V to,double angle,double speed){
 if(!kitWith||mounted>=0||s.time<kitDownUntil||!vehicleHitsPerson(from,to,angle,kitAt))return;
 kitDownUntil=s.time+2;
 kitAngle=angle;
 note(abs(speed)>65?"KIT: WATCH WHERE YOU'RE DRIVING!":"KIT: HEY! WATCH IT!",3);
}
bool hitRay(V from,V to,double angle,double speed){
 if(mounted>=0||me().car>=0||s.time<rayDownUntil||abs(speed)<5||
    !vehicleHitsPerson(from,to,angle,me().p))return false;
 rayDownUntil=s.time+1.5;
 double impact=abs(speed),previousHealth=health;
 health-=clamp(impact*.2,5.,50.);
 if(health<=0)rayHospitalPending=2;
 else if(impact>=65){
  double fatalChance=clamp((impact-65)/350+(100-previousHealth)/160,0.,.9);
  rayHospitalPending=cityRoll()<fatalChance?2:1;
 }
 V pushed=me().p+(to-from).unit()*30;
 if(walk(pushed)&&!serviceSolid(pushed))me().p=pushed;
 me().a=angle;
 note(rayHospitalPending==2?"WASTED":rayHospitalPending==1?"KNOCKED OUT":"HIT BY A CAR",2);
 return true;
}
void trafficTick(double dt){
 for(auto &car:traffic){
  // Cars never drive through each other; hopeless jams are cleared below instead.
  car.stuck=car.v<5&&!car.roadblockQueue?car.stuck+dt:0;
  TrafficAuto old=car;
  V heading;lanePoint(car,&heading);
  car.v=followSpeed(car.v,car.want,roomAhead(car.p,heading,&car),dt);
  double before=car.s;car.s+=car.way*car.v*dt;
  for(auto &c:roadCrosses)for(int side=0;side<2;side++){
   int road=side?c.b:c.a,other=side?c.a:c.b;
   double at=side?c.sb:c.sa;
   if(road!=car.road||(before-at)*(car.s-at)>0||before==car.s||!lines[other].kind||cityRoll()>.25)continue;
   TrafficAuto turn=car;turn.road=other;turn.s=side?c.sa:c.sb;turn.way=cityRoll()<.5?1:-1;
   V turnHeading,target=lanePoint(turn,&turnHeading);double angle=atan2(turnHeading.y,turnHeading.x);
   if(any_of(traffic.begin(),traffic.end(),[&](const TrafficAuto &v){return &v!=&car&&carsTouch(target,angle,v.p,v.angle);})||
    any_of(parking.begin(),parking.end(),[&](const StreetVehicle &v){return carsTouch(target,angle,v.p,v.angle);}))continue;
   car.road=turn.road;car.s=turn.s;car.way=turn.way;before=car.s;
  }
  if(car.s<=0||car.s>=lines[car.road].length()){car.s=clamp(car.s,0.,lines[car.road].length());car.way=-car.way;}
  V target=lanePoint(car,&heading);
  V step=target-car.p;double reach=max(car.v*1.6,40.)*dt;
  car.p=step.len()>reach?car.p+step.unit()*reach:target;
  car.angle+=remainder(atan2(heading.y,heading.x)-car.angle,2*PI)*min(1.,dt*8);
  if(carBlocks(old.p,car.p,car.angle,&car)){car=old;car.v=0;continue;}
  if(hitRay(old.p,car.p,car.angle,car.v))car.v*=.45;
  hitKit(old.p,car.p,car.angle,car.v);
  for(auto &person:people)if(person.hp>0&&car.v>65&&(person.p-car.p).len()<24)injurePerson(person);
  if(mounted>=0){
   auto &mine=parking[mounted];
   if((car.p-mine.p).len()<(old.p-mine.p).len()&&carsTouch(car.p,car.angle,mine.p,mine.angle)){car=old;car.v=0;}
  }
 }
 // A driver jammed longer than any red light gives up: at once out of sight, later if in view.
 traffic.erase(remove_if(traffic.begin(),traffic.end(),[&](const TrafficAuto &car){
  return car.stuck>25||(car.stuck>15&&(car.p-me().p).len()>560);}),traffic.end());
}

// A* over the road graph, returned as the points to drive through.
vector<V> roadRoute(int from,int to)const{
 vector<V> route;
 vector<double> cost(nodes.size(),1e18);vector<int> previous(nodes.size(),-1);
 priority_queue<pair<double,int>> open;
 cost[from]=0;open.push({0,from});
 while(!open.empty()){
  auto [score,n]=open.top();open.pop();
  if(n==to)break;
  if(-score>cost[n]+(nodes[n].p-nodes[to].p).len()+1e-6)continue;
  for(int m:nodes[n].links){
   // Dirt back roads are a last resort.
   double next=cost[n]+(nodes[m].p-nodes[n].p).len()*(lines[nodes[m].road].kind?1:3);
   if(next>=cost[m])continue;
   cost[m]=next;previous[m]=n;open.push({-(next+(nodes[m].p-nodes[to].p).len()),m});
  }
 }
 if(cost[to]>=1e18)return route;
 for(int n=to;n>=0;n=previous[n])route.push_back(nodes[n].p);
 reverse(route.begin(),route.end());
 return route;
}
bool planRoute(V goal){
 gpsLine.clear();gpsStep=0;autopilot=false;hasDestination=false;autoStuck=0;
 // A spot out in the wilds still works: drive to the closest road to it.
 int from=nearestNode(me().p,900),to=nearestNode(goal,900);
 if(to<0)for(int i=0;i<int(nodes.size());i++)
  if(to<0||(nodes[i].p-goal).len()<(nodes[to].p-goal).len())to=i;
 if(from<0||to<0){note("NO ROAD NEAR THAT SPOT");return false;}
 gpsLine=roadRoute(from,to);
 if(gpsLine.empty()){note("NO ROAD GOES THERE");return false;}
 gpsGoal=nodes[to].p;hasDestination=autopilot=true;autoSpeed=0;
 note(mounted>=0?"AUTOPILOT ON / STEER TO TAKE OVER":"DESTINATION SET / GET IN A CAR",5);
 return true;
}
V routeTarget(size_t i)const{
 V d=gpsLine[min(i+1,gpsLine.size()-1)]-gpsLine[i?i-1:0];
 d=d.len()>0?d.unit():V{1,0};
 V lane=gpsLine[i]+V{-d.y,d.x}*24.;
 return openAt(lane,14)?lane:gpsLine[i];
}
void autoDrive(double dt){
 auto &v=parking[mounted];
 while(gpsStep+1<gpsLine.size()&&((routeTarget(gpsStep)-v.p).len()<56||
   (routeTarget(gpsStep+1)-v.p).len()<(routeTarget(gpsStep)-v.p).len()))gpsStep++;
 V to=routeTarget(gpsStep)-v.p;
 if(gpsStep+1>=gpsLine.size()&&to.len()<24){
  autopilot=hasDestination=false;v.speed=autoSpeed=0;note("YOU HAVE ARRIVED",4);return;
 }
 V heading=to.unit();
 double top=v.type==ParkedCycle?128:250,turn=0;
 for(size_t i=gpsStep;i+1<gpsLine.size()&&i<gpsStep+5;i++){
  V d=(gpsLine[i+1]-gpsLine[i]).unit();
  turn=max(turn,abs(remainder(atan2(d.y,d.x)-atan2(heading.y,heading.x),2*PI)));
 }
 if(turn>.6)top=min(top,90.);
 if(gpsStep+3>=gpsLine.size())top=min(top,70.);
 double gap=roomAhead(v.p,heading,nullptr);
 autoSpeed=followSpeed(autoSpeed,top,gap,dt);
 double step=min(to.len(),autoSpeed*dt);
 V q=v.p+heading*step;
 // Cut off by a wall: aim for the middle of the road again before giving up.
 if(!rideGround(q,v.type,8)){heading=(gpsLine[gpsStep]-v.p).unit();q=v.p+heading*step;}
 bool walled=!rideGround(q,v.type,8);
 if(walled&&autoStuck>10){autopilot=false;v.speed=0;note("AUTOPILOT OFF / ROAD BLOCKED",4);return;}
 if(walled||(autoSpeed<1&&gap<0)||carBlocks(v.p,q,atan2(heading.y,heading.x),&v)){
  // Wait in the queue rather than swerve off the road.
  autoStuck+=dt;v.speed=autoSpeed=0;return;
 }
 // Creeping in a queue still counts towards the jam.
 autoStuck=gap<48&&autoSpeed<20?autoStuck+dt:0;
 v.angle+=remainder(atan2(heading.y,heading.x)-v.angle,2*PI)*min(1.,dt*10);
 v.p=me().p=q;me().a=v.angle;v.speed=autoSpeed;v.travel+=step;
}
void driveTick(Controls c,double dt){
 if(kitDriving){autoDrive(dt);return;}
 if(chapter==Roadblock&&parking[mounted].color==camaroBlue&&parking[mounted].flat){
  parking[mounted].speed=parking[mounted].lateral=autoSpeed=0;autopilot=false;
  if(c.y)note("SPIKES STOPPED THE CAR / F TO BAIL",2);
  return;
 }
 if(autopilot&&(c.x||c.y||c.fast||c.drift)){autopilot=false;note("AUTOPILOT OFF / YOU HAVE THE WHEEL");}
 if(parking[mounted].hp<=0){
  parking[mounted].speed=autoSpeed=0;autopilot=false;
  if(c.y)note("ENGINE IS DEAD / F TO GET OUT",2);
  return;
 }
 if(autopilot){autoDrive(dt);return;}
 autoSpeed=abs(parking[mounted].speed);
 streetDrive(c,dt);
}

void observe(){
 Look look=currentLook();V p=me().p;
 for(auto &w:people){
  if(w.hp<=0||!sightLine(w.p,p))continue;
  w.sawAt=s.time;w.sawFrom=p;w.saw=look;
  // Noticed leaving the scene.
  if(w.caseSeen!=caseId&&s.time-sceneTime<20&&(p-scene).len()<420){
   w.caseSeen=caseId;queueReport(w,look,sceneCrew);
  }
 }
}
void workerKilled(const Person &victim){
 scene=victim.p;sceneTime=s.time;caseId++;sceneCrew=victim.kind==CallGirl;
 for(auto &w:people){
  if(w.hp<=0||w.id==victim.id)continue;
  bool sawIt=sightLine(w.p,victim.p)||sightLine(w.p,me().p);
  bool sawComing=s.time-w.sawAt<25&&(w.sawFrom-victim.p).len()<420;
  if(!sawIt&&!sawComing)continue;
  w.caseSeen=caseId;queueReport(w,sawIt?currentLook():w.saw,sceneCrew);
 }
}
void crewLearns(const Report &r){
 if(find(knownCoats.begin(),knownCoats.end(),r.look.coat)==knownCoats.end())knownCoats.push_back(r.look.coat);
 pair<int,U> car{r.look.vehicle,r.look.paint};
 if(car.first>=0&&find(knownCars.begin(),knownCars.end(),car)==knownCars.end())knownCars.push_back(car);
 lastKnown=r.scene;
 if(!feud){feud=true;huntAt=s.time+huntDelay;note("WORD IS GETTING AROUND",4);}
}
bool matches(){
 Look look=currentLook();
 if(find(knownCoats.begin(),knownCoats.end(),look.coat)!=knownCoats.end())return true;
 return find(knownCars.begin(),knownCars.end(),pair<int,U>{look.vehicle,look.paint})!=knownCars.end();
}
void endFeud(const char *text){
 feud=false;feudOver=true;hunters.clear();reports.clear();note(text,6);
}
void spawnHunters(){
 auto found=nodesNear(lastKnown,1100);
 bool boss=crewDown>=3&&!bossOut;
 int want=min(2+crewDown/2,3);
 for(int tries=0;tries<20&&int(hunters.size())<want&&!found.empty();tries++){
  V p=nodes[found[size_t(cityRoll()*found.size())%found.size()]].p;
  if((p-me().p).len()<560||!openAt(p))continue;
  Hunter h;h.p=h.goal=p;
  if(boss){h.boss=true;h.hp=5;bossOut=true;boss=false;note("THE BOSS CAME OUT HIMSELF",4);}
  hunters.push_back(h);
 }
}
void stepToward(V &p,V goal,double speed,double dt,double &angle,double &steps){
 V d=goal-p;if(d.len()<4)return;
 d=d.unit();angle=atan2(d.y,d.x);
 V n=p+V{d.x*speed*dt,0};if(openAt(n)&&!serviceSolid(n))p=n;
 n=p+V{0,d.y*speed*dt};if(openAt(n)&&!serviceSolid(n))p=n;
 steps+=dt*speed/10;
}
void downed(bool fatal=true){
 if(chapter>=Chase&&chapter<=HeadHome){
  rayDownUntil=0;rayHospitalPending=0;health=100;
  rewind("THE PROLOGUE ISN'T OVER / TRY AGAIN");
  return;
 }
 V hospital=me().p;
 if(!medicalCenters.empty()){
  hospital=medicalCenters.front();
  for(V center:medicalCenters)if((center-me().p).len()<(hospital-me().p).len())hospital=center;
  hospital=dryGround(hospital+V{0,70});
 }else{
  cerr<<"No hospital available for recovery; using nearby dry ground.\n";
  hospital=dryGround(hospital);
 }
 int fee=min(max(0,me().money),fatal?500:100);
 me().money=max(0,me().money-fee);
 health=100;rayDownUntil=0;rayHospitalPending=0;autopilot=false;mounted=-1;
 for(size_t i=0;i<parking.size();)if(parking[i].mine){
  StreetVehicle car=parking[i];removeVehicle(i);impound(car,nearestYard(car.p));
 }else i++;
 me().p=camera=kitAt=hospital;
 hunters.clear();nextWave=s.time+huntDelay;
 note(string(fatal?"WASTED":"KNOCKED OUT")+" / HOSPITAL / $"+to_string(fee),5);
}
void huntTick(double dt){
 if(!feud||s.time<huntAt)return;
 V p=me().p;
 // They only search where you were last placed; leave the area and it goes cold.
 hunters.erase(remove_if(hunters.begin(),hunters.end(),[&](const Hunter &h){
  return !h.chasing&&(h.p-p).len()>1800;}),hunters.end());
 if(s.time>=nextWave&&(p-lastKnown).len()<1600){nextWave=s.time+20;spawnHunters();}
 for(auto &h:hunters){
  bool recognised=matches()&&(sightLine(h.p,p)||(h.chasing&&(h.p-p).len()<sightRange));
  if(recognised){
   if(!h.chasing){h.chasing=true;note(h.boss?"THE BOSS SPOTTED YOU":"THE CREW SPOTTED YOU",3);}
   h.seen=s.time;lastKnown=p;h.goal=p;
  }else if(h.chasing&&s.time-h.seen>8)h.chasing=false;
  if(!h.chasing&&(h.goal-h.p).len()<24){
   auto found=nodesNear(lastKnown,700);
   if(!found.empty())h.goal=nodes[found[size_t(cityRoll()*found.size())%found.size()]].p;
  }
  double speed=h.chasing?(mounted>=0?230.:145.):55.;
  stepToward(h.p,h.goal,speed,dt,h.angle,h.steps);
  h.hit-=dt;
  if(h.chasing&&h.hit<=0&&(h.p-p).len()<(mounted>=0?60:36)){
   h.hit=.9;health-=h.boss?18:11;note("YOU ARE BEING ATTACKED",1);
   if(health<=0){downed();return;}
  }
 }
}
void cityTick(double dt){
 if(!cityLive)return;
 driftSmokeTick();
 if(rayHospitalPending&&s.time>=rayDownUntil)downed(rayHospitalPending==2);
 V p=me().p;
 if(s.time>=populateAt){
  populateAt=s.time+.25;
  traffic.erase(remove_if(traffic.begin(),traffic.end(),[&](const TrafficAuto &c){
   return (!c.roadblockQueue||chapter>=HeadHome)&&(c.p-p).len()>1700;}),traffic.end());
  people.erase(remove_if(people.begin(),people.end(),[&](const Person &w){
   return w.hp>0&&(w.p-p).len()>1500&&none_of(reports.begin(),reports.end(),[&](const Report &r){return r.witness==w.id;});
  }),people.end());
  for(int i=0;i<3&&traffic.size()<18;i++)spawnTraffic(p);
  int walkers=0,workers=0;
  for(auto &w:people)(w.kind==CallGirl?workers:walkers)++;
  if(walkers<10)spawnPerson(Passerby,p,walkers<5?160:560,900);
  if(workers<2&&s.time-sceneTime>60)spawnPerson(CallGirl,p,560,1200);
 }
 raceTick(dt);
 jobTick(dt);
 recoverTaxiCars();
 helicopterTick(dt);
 trafficTick(dt);
 kitTick(dt);
 gunTick(dt);
 for(auto &w:people){
  if(w.hp<=0||w.kind==CallGirl||s.time<w.down)continue;
  if(any_of(reports.begin(),reports.end(),[&](const Report &r){return r.witness==w.id;}))continue;
  if(w.down&&s.time<w.down+5){stepToward(w.p,w.goal,110,dt,w.angle,w.steps);continue;}
  if((w.goal-w.p).len()<8||cityRoll()<dt*.15){
   V q=w.p+dir(cityRoll()*2*PI)*120;
   w.goal=openAt(q)&&!editedRoad(q)&&pedestrianArea(q)?q:w.p;
  }
  stepToward(w.p,w.goal,40,dt,w.angle,w.steps);
 }
 observe();
 cashTick();
 reportTick(dt);
 civicTick(dt);
 grenadeTick();
 huntTick(dt);
 health=min(100.,health+dt*(any_of(hunters.begin(),hunters.end(),[](const Hunter &h){return h.chasing;})?0:2));
 worldClock+=dt;
 marketUpdate();phoneTick();
 towTick(dt);
 medicalTick(dt);
 storyTick(dt);
 if(s.time>=autosaveAt){autosaveAt=s.time+autosaveEvery;autosave();}
}

Person *workerInReach(){
 for(auto &w:people)if(w.kind==CallGirl&&w.hp>0&&(w.p-me().p).len()<48&&sightLine(w.p,me().p))return &w;
 return nullptr;
}
bool hireWorker(){
 if(!cityLive||mounted>=0)return false;
 auto *w=workerInReach();if(!w)return false;
 if(w->hired){note("SHE HAS SOMEWHERE TO BE");return true;}
 if(me().money<40){note("YOU NEED $40");return true;}
 me().money-=40;w->hired=true;health=100;
 note("SOME TIME PASSES / YOU FEEL BETTER / -$40",4);return true;
}
void attack(){
 if(!cityLive||file().yielded)return;
 if(mounted>=0){note("F TO GET OUT FIRST");return;}
 V p=me().p;double best=52;Person *person=nullptr;Hunter *hunter=nullptr;
 for(auto &w:people)if(w.hp>0&&(w.p-p).len()<best&&sightLine(p,w.p)){best=(w.p-p).len();person=&w;}
 for(auto &h:hunters)if((h.p-p).len()<best&&sightLine(p,h.p)){best=(h.p-p).len();hunter=&h;person=nullptr;}
 tone=6;
 if(!hunter&&!person){
  int pal=nearbyFriend();
  if(pal>=0&&(friendAt[pal]-p).len()<52){betray(pal);return;}
 }
 if(hunter)hurtHunter(*hunter);
 else if(person)killPerson(*person);
 else note("NOBODY IN REACH",1);
}
struct CashDrop{V p;int amount;};
vector<CashDrop> cashDrops;
// Anyone knocked down or killed spills their cash and whatever they were carrying.
void spill(Person &person){
 cashDrops.push_back({person.p+V{16,14},person.kind==Wealthy?60+int(cityRoll()*140):10+int(cityRoll()*50)});
 if(person.weapon!=Fists){groundWeapons.push_back({person.p,person.weapon});person.weapon=Fists;}
}
void cashTick(){
 V p=me().p;
 cashDrops.erase(remove_if(cashDrops.begin(),cashDrops.end(),[&](const CashDrop &cash){
  if((cash.p-p).len()>1500)return true;
  if(mounted>=0||(cash.p-p).len()>24)return false;
  me().money+=cash.amount;note("PICKED UP $"+to_string(cash.amount),2);return true;
 }),cashDrops.end());
}
void hurtHunter(Hunter &hunter){
 if(--hunter.hp>0){note("HIT",1);return;}
 bool boss=hunter.boss;
 addCasualty(hunter.p,hunter.angle,false,false);
 groundWeapons.push_back({hunter.p,boss?SMG:Snub});
 hunters.erase(hunters.begin()+(&hunter-hunters.data()));
 if(boss)endFeud("THE BOSS IS DEAD / THE CREW SCATTERS");
 else if(++crewDown>=6&&!hunters.size())endFeud("NOBODY IS LEFT TO COME AFTER YOU");
 else note("ONE LESS / THEY WILL SEND MORE",3);
}
void killPerson(Person &person){
 if(person.hp<=0)return;
 person.hp=0;
 addCasualty(person.p,person.angle,false,false,person.id);
 spill(person);
 int id=person.id;
 // A dead witness cannot pass anything on.
 reports.erase(remove_if(reports.begin(),reports.end(),[&](const Report &r){return r.witness==id;}),reports.end());
 if(person.kind==CallGirl)feudOver=false;
 workerKilled(person);
 note("THEY ARE DEAD",2);
}
void hurtCop(Cop &c){
 if(c.hp<=0)return;
 streetStars=max(streetStars,4);
 if(--c.hp==0){
  V body=c.foot?c.p:c.p+dir(c.angle).left()*40;
  groundWeapons.push_back({body,Pistol});addCasualty(body,c.angle,false,true);
  note(c.foot?"COP DOWN":"CRUISER WRECKED",2);
 }
}
// A bullet flies toward the chosen spot and stops at the first thing in its way.
void shoot(V aim){
 if(!cityLive||!simulationSpeed||s.time<shotReady||s.time<arrestedUntil||s.time<rayDownUntil||file().yielded)return;
 if(kitDriving){
  // Ray's shots go wide every time.
  V p=me().p,d=aim-p;if(d.len()<20)return;
  if(prologueAmmo<=0){shotReady=s.time+.5;note("NO AMMO LEFT",2);return;}
  --prologueAmmo;
  shotReady=s.time+.35;tone=PistolTone;
  shots.push_back({p,aim+d.unit().left()*(++rayShots%2?60.:-60.),s.time+.08});return;
 }
 if(kitWith&&chapter>=Chase&&chapter<=Swamp){note("KIT HAS THE ONLY GUN",2);return;}
 if(belt().weapon==Fists||!(bag().carried&bit(belt().weapon))){note("NO WEAPON / F TO PICK ONE UP");return;}
 if(belt().weapon==Grenade){throwGrenade(aim);return;}
 if(copsSee())streetStars=max(streetStars,2);
 if(gear[belt().weapon].group==Blades){if((aim-me().p).len()<70)attack();else note("OUT OF MELEE REACH");return;}
 if(!gear[belt().weapon].mag){note("THIS IS NOT A FIREARM");return;}
 V p=me().p,d=aim-p;
 if(d.len()<20)return;
 if(gear[belt().weapon].mag&&belt().rounds[belt().weapon]<=0){
  int &reserve=belt().reserve[belt().weapon];
  int load=min(reserve,gear[belt().weapon].mag);
  if(!load){note("OUT OF AMMO");return;}reserve-=load;belt().rounds[belt().weapon]=load;
 }
 if(gear[belt().weapon].mag)belt().rounds[belt().weapon]--;
 double tuning=gunPart[belt().weapon]==2?.85:gunPart[belt().weapon]==1?1.1:1.;
 shotReady=s.time+gear[belt().weapon].delay*tuning;tone=usesPistolSound(belt().weapon)?PistolTone:5;
 if(s.time-sceneTime>1){scene=p;sceneTime=s.time;sceneCrew=false;caseId++;}
 double reach=min(d.len()+24,gear[belt().weapon].range*(gunPart[belt().weapon]==1?1.2:1.));d=d.unit();
 for(double t=16;;t+=6){
  V q=p+d*min(t,reach);
  if(t>=reach||editedBuilding(q)){shots.push_back({p,q,s.time+.08});return;}
  auto near=[&](V at,double radius){return (at-q).len()<radius;};
  for(auto &heli:policeHelicopters)if(heli.hp>0&&near(heli.p,28)){
   shots.push_back({p,q,s.time+.08});--heli.hp;streetStars=max(streetStars,4);
   if(!heli.hp)note("POLICE HELICOPTER DOWN",3);
   return;
  }
  for(auto &c:cops)if(c.hp>0&&near(c.p,c.foot?14:24)){shots.push_back({p,q,s.time+.08});hurtCop(c);return;}
  for(auto &h:hunters)if(near(h.p,14)){shots.push_back({p,q,s.time+.08});hurtHunter(h);return;}
  for(auto &w:people)if(w.hp>0&&near(w.p,14)){shots.push_back({p,q,s.time+.08});killPerson(w);return;}
  if(referenceCanvas())for(int i=0;i<FriendCount;i++)
   if(friendStage[i]!=Betrayed&&near(friendAt[i],14)){shots.push_back({p,q,s.time+.08});betray(i);return;}
  for(size_t i=0;i<traffic.size();i++)if(near(traffic[i].p,24)){
   shots.push_back({p,q,s.time+.08});
   auto &car=traffic[i];car.v=0;
   if(--car.hp<=0){
    StreetVehicle wreck{car.type,car.p,car.angle};wreck.color=car.color;wreck.model=car.model;wreck.hp=0;
    parking.push_back(wreck);traffic.erase(traffic.begin()+i);note("CAR WRECKED",2);
   }
   return;
  }
  for(size_t i=0;i<parking.size();i++)if(int(i)!=mounted&&near(parking[i].p,20)){
   shots.push_back({p,q,s.time+.08});damageVehicle(parking[i]);return;
  }
 }
}
// Kit fires back at whichever cop is closest while they are on your tail.
void kitShoot(){
 if(!kitWith||kitDriving||chapter<Chase||chapter>Swamp||hidden>0||s.time<kitReady||s.time<arrestedUntil||file().yielded||prologueAmmo<=0)return;
 V from=mounted>=0?me().p:kitAt;
 Cop *target=nullptr;double best=480;
 for(auto &c:cops)if(c.hp>0&&(c.p-from).len()<best){best=(c.p-from).len();target=&c;}
 if(!target)return;
 for(double t=16;t<best;t+=16)if(editedBuilding(from+(target->p-from)*(t/best)))return;
 --prologueAmmo;kitReady=s.time+2.2+cityRoll()*1.8;tone=PistolTone;
 bool hit=++kitShots%2==0;
 V miss=hit?V{}:(target->p-from).unit().left()*(kitShots%4==1?34.:-34.);
 shots.push_back({from,target->p+miss,s.time+.08});
 if(hit)hurtCop(*target);
}
void gunTick(double dt){
 shots.erase(remove_if(shots.begin(),shots.end(),[&](const Shot &q){return q.until<s.time+dt*.5;}),shots.end());
 if(mouse.held)shoot(mouseWorld());
 kitShoot();
}
void changeClothes(){
 if(!cityLive)return;
 bool atVehicle=mounted<0&&any_of(parking.begin(),parking.end(),[&](const StreetVehicle &v){return (v.p-me().p).len()<70;});
 if(!atVehicle){note("STAND BY A PARKED CAR TO CHANGE");return;}
 bag().coat=(bag().coat+1)%4;note(string("NOW WEARING / ")+coats[bag().coat]);
}
// Someone from a carjacked car hits the road beside it, then gets up and runs.
void pullOut(const StreetVehicle &car,int side){
 V out=dir(car.angle).left()*side;
 Person w;w.id=nextPerson++;w.kind=Passerby;w.p=car.p+out*30;
 if(!openAt(w.p))w.p=car.p-out*30;
 if(!openAt(w.p))w.p=car.p;
 w.goal=w.p+(w.p-car.p).unit()*140-dir(car.angle)*160;
 w.angle=car.angle;w.down=s.time+1.2;
 people.push_back(w);
}
bool takeTrafficCar(){
 for(size_t i=0;i<traffic.size();i++)if((traffic[i].p-me().p).len()<64){
  auto &car=traffic[i];
  StreetVehicle v{car.type,car.p,car.angle};v.color=car.color;v.model=car.model;v.hp=car.hp;v.mine=true;
  if(taxiCompany>=0&&(v.type==ParkedCar||v.type==ParkedVan)){v.associate=true;v.company=taxiCompany;v.recovery=worldClock+30;}
  parking.push_back(v);mounted=int(parking.size())-1;me().p=v.p;me().a=v.angle;
  radioEntry=1;
  traffic.erase(traffic.begin()+i);streetCameraPending=true;streetCameraRoadAligned=true;
  pullOut(v,-1);
  if(cityRoll()<.35){pullOut(v,1);if(kitWith)note("KIT PULLS OUT THE PASSENGER",3);}
  if(!phoneKind&&cityRoll()<.1){givePhone(StolenPhone);note("PHONE IN THE GLOVEBOX / P CALLS THE EXCHANGE",6);}
  return true;
 }
 return false;
}

// Destination map: fits every road, plus the player, on screen, then zooms and pans.
void mapExtent(V &low,V &high)const{
 low=high=s.h[s.active].p;
 if(referenceCanvas()){
  low=imageMapOrigin();high=low+V{imageMap.width*imageScale,imageMap.height*imageScale};
 }
 for(auto &node:nodes){low.x=min(low.x,node.p.x);low.y=min(low.y,node.p.y);high.x=max(high.x,node.p.x);high.y=max(high.y,node.p.y);}
}
void mapBounds(V &corner,double &scale)const{
 V low,high;mapExtent(low,high);
 scale=min(620./max(1.,high.x-low.x),470./max(1.,high.y-low.y))*mapZooms[mapZoom];
 corner=(low+high)*.5+gpsPan-V{330,H*.5}*(1/scale);
}
void openRouteMap(){
 if(!cityLive){note("DRAW SOME ROADS FIRST");return;}
 if(kitDriving){note("KIT IS DRIVING / SHOOT IF YOU WANT");return;}
 phoneOpen=false;view=view==3?0:3;
 mapZoom=0;gpsPan={};gpsPressed=false;mapIconsDirty=true;mapStamp++;
}
void pickDestination(V screen){
 if(routeMapClick(screen))return;
 V corner;double scale;mapBounds(corner,scale);
 view=0;planRoute(corner+screen*(1/scale));
}
