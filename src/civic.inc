// Included inside Game: street life, public phones and recoverable equipment.
struct GroundWeapon{V p;int weapon;int rounds=-1,reserve=0,finish=0,part=0;};
vector<GroundWeapon> groundWeapons;
bool sceneCrew=false;
bool radioOn=false;
string radioStation;
string hotrodStation;
bool hotrodRadioOn=false;
int radioEntry=0;
int radioVolume=70;
// The station banner only flashes up after tuning or changing the volume.
static constexpr double radioBannerTime=4;
double radioBannerUntil=0;
void showRadioBanner(){radioBannerUntil=s.time+radioBannerTime;}
bool radioBannerShowing()const{double left=radioBannerUntil-s.time;return left>0&&left<=radioBannerTime;}
string radioName()const{return std::filesystem::path(radioStation).filename().string();}
bool headlightsOn=true,flashlightOn=false,streetSurrenderAsked=false;
int streetStars=0;
double policeUnseen=0;
struct StreetGrenade{V from,target;double born;};
vector<StreetGrenade> grenades;
vector<Shot> grenadeBlasts;
bool inVehicle(){return mounted>=0||me().car>=0;}
void toggleLights(){
 if(inVehicle()){headlightsOn=!headlightsOn;note(headlightsOn?"HEADLIGHTS ON":"HEADLIGHTS OFF");}
 else{flashlightOn=!flashlightOn;note(flashlightOn?"FLASHLIGHT ON":"FLASHLIGHT OFF");}
}
static bool lethalResponse(int stars,int weapon,bool yielded){
 return stars>3&&!yielded&&gear[weapon].group>=Blades&&gear[weapon].group<=Charges;
}
bool surrenderStreet(){
 if(!streetSurrenderAsked||streetStars<1||streetStars>3)return false;
 if(!canYield()){
  // F while still moving bails out instead.
  if(mounted>=0&&abs(parking[mounted].speed)>12)return false;
  note("STOP TO SURRENDER / F");return true;
 }
 mouse.cancel();autopilot=false;file().yielded=true;belt().weapon=Fists;
 if(mounted>=0)parking[mounted].speed=0;
 note("HANDS UP / MOVE TO RESIST");return true;
}
void throwGrenade(V aim){
 if(view||s.time<arrestedUntil||file().yielded)return;
 if(inVehicle()||afloat()){note("GET OUT TO THROW A GRENADE");return;}
 if(!(bag().carried&bit(Grenade))){note("NO GRENADES / BUY OR PICK ONE UP");return;}
 if(belt().rounds[Grenade]<=0){
  int load=min(belt().reserve[Grenade],gear[Grenade].mag);
  belt().reserve[Grenade]-=load;belt().rounds[Grenade]=load;
 }
 if(belt().rounds[Grenade]<=0){note("OUT OF GRENADES");return;}
 if(terrainOnly){
  if(!simulationSpeed||s.time<shotReady){note("WAIT BEFORE THROWING");return;}
  V delta=aim-me().p;double reach=min(delta.len(),double(gear[Grenade].range));V target=me().p;
  for(double distance=8;distance<=reach;distance+=8){
   V next=me().p+delta.unit()*distance;if(editedBuilding(next))break;target=next;
  }
  grenades.push_back({me().p,target,s.time});belt().rounds[Grenade]--;shotReady=s.time+gear[Grenade].delay;
  scene=me().p;sceneTime=s.time;sceneCrew=false;caseId++;
  if(copsSee())streetStars=max(streetStars,3);
 }else{
  if(belt().cooldown>0){note("WAIT BEFORE THROWING");return;}
  int weapon=belt().weapon;belt().weapon=Grenade;strike(false);belt().weapon=weapon;
 }
 note("GRENADE THROWN");
}
void grenadeTick(){
 for(size_t i=0;i<grenades.size();){
  auto grenade=grenades[i];
  if(s.time<grenade.born+2.5){i++;continue;}
  grenades.erase(grenades.begin()+i);V p=grenade.target;grenadeBlasts.push_back({p,p,s.time+.6});tone=4;
  auto hit=[&](V at){return (at-p).len()<140&&sightLine(p,at);};
  for(auto &person:people)if(person.hp>0&&hit(person.p))killPerson(person);
  if(referenceCanvas())for(int i=0;i<FriendCount;i++)if(hit(friendAt[i]))betray(i);
  for(auto &cop:cops)if(cop.hp>0&&hit(cop.p))while(cop.hp>0)hurtCop(cop);
  for(size_t n=hunters.size();n-->0;)if(n<hunters.size()&&hit(hunters[n].p)){hunters[n].hp=1;hurtHunter(hunters[n]);}
  for(auto &car:parking)if(car.hp>0&&hit(car.p))while(car.hp>0)damageVehicle(car);
  for(size_t n=traffic.size();n-->0;)if(hit(traffic[n].p)){
   auto &car=traffic[n];StreetVehicle wreck{car.type,car.p,car.angle};wreck.color=car.color;wreck.model=car.model;wreck.hp=0;
   parking.push_back(wreck);traffic.erase(traffic.begin()+n);
  }
  if(hit(me().p)){health-=gear[Grenade].damage*(1-(me().p-p).len()/140);if(health<=0)downed();}
 }
 grenadeBlasts.erase(remove_if(grenadeBlasts.begin(),grenadeBlasts.end(),[&](const Shot &blast){return s.time>=blast.until;}),grenadeBlasts.end());
}
bool gpsActive(){return job.kind||hasDestination||(chapter>=Chase&&chapter<=HeadHome);}
V gpsTarget(){return job.kind?job.p:hasDestination?gpsGoal:storyGoal();}
string gpsTask(){
 if(job.kind)return jobTask();
 if(kitDriving)return "SHOOT IF YOU WANT";
 if(hasDestination)return autopilot?"AUTOPILOT":"DESTINATION";
 if(chapter==Chase)return "ESCAPE THE COPS";
 if(chapter==Roadblock)return "ROADBLOCK / F TO BAIL";
 if(chapter==Swamp)return "HIDE IN THE SWAMP";
 if(chapter==HeadHome)return "RAY'S SAFE HOUSE";
 if(chapter==Impound)return "PEN CITY IMPOUND";
 return "M / FULL MAP";
}
string gpsBearing(){
 if(!gpsActive())return "NORTH UP";
 V d=gpsTarget()-me().p;
 string way=abs(d.y)>abs(d.x)*.4?(d.y<0?"N":"S"):"";
 if(abs(d.x)>abs(d.y)*.4)way+=d.x<0?"W":"E";
 return way+" / "+to_string(int(d.len()/32))+" U";
}
bool wheelTab=false,wheelToggle=false;
V wheelPointer{-9999,-9999};
vector<int> carriedWeapons(){
 vector<int> weapons;
 for(int i=0;i<Arms;i++)if(bag().carried&bit(i))weapons.push_back(i);
 return weapons;
}
void selectWheel(){
 if((mouse.at-wheelPointer).len()<1)return;
 wheelPointer=mouse.at;
 V d=mouse.at-center;
 if(d.len()<36){hover=Fists;return;}
 auto weapons=carriedWeapons();
 if(weapons.empty())return;
 double angle=atan2(d.y,d.x)+PI/2+PI/int(weapons.size());
 if(angle<0)angle+=2*PI;
 hover=weapons[int(angle/(2*PI/int(weapons.size())))%weapons.size()];
}
void holdWheel(bool down){
 if(down&&view!=0&&view!=6)return;
 wheelTab=down;
 if(down){
  view=6;mouse.held=false;hover=belt().weapon;wheelPointer={-9999,-9999};
 }else if(view==6&&!wheelTab&&!wheelToggle){
  selectWheel();view=0;
  if(hover>=0&&hover<Arms&&(bag().carried&bit(hover)))equip(hover);
 }
}
void clickWheel(bool equipSelection=true){
 if(view==6){
  selectWheel();view=0;wheelTab=wheelToggle=false;
  if(equipSelection&&hover>=0&&hover<Arms&&(bag().carried&bit(hover)))equip(hover);
 }else if(!view){
  holdWheel(true);wheelTab=false;wheelToggle=true;
 }
}
void scrollWheel(int direction){
 auto weapons=carriedWeapons();
 if(weapons.empty())return;
 auto i=find(weapons.begin(),weapons.end(),hover);
 int index=i==weapons.end()?0:int(i-weapons.begin());
 hover=weapons[(index+(direction<0?-1:1)+int(weapons.size()))%weapons.size()];
 wheelPointer=mouse.at;
}
void cycleVehicleWeapon(){
 int current=belt().weapon;
 for(int i=1;i<=Arms;i++){
  int weapon=(current+i)%Arms;
  if((weapon==Fists||gear[weapon].group==Pistols||gear[weapon].group==Autos)&&(bag().carried&bit(weapon))){
   belt().weapon=weapon;note(gear[weapon].name,1);return;
  }
 }
}

bool pedestrianArea(V p)const{
 if(!referenceCanvas())return nearestNode(p,160)>=0;
 V q=(p-imageMapOrigin())*(1./imageScale);
 return (q.x>=112&&q.x<291&&q.y>=162&&q.y<302)||
  (q.x>=605&&q.x<788&&q.y>=5&&q.y<560)||
  (q.x>=385&&q.x<557&&q.y>=678&&q.y<742);
}
double mobileChance(V p)const{
 if(!referenceCanvas())return .02;
 V q=(p-imageMapOrigin())*(1./imageScale);
 return q.x<300?0:q.y>635?.025:.06;
}
bool mobileOwner(V p){return cityRoll()<mobileChance(p);}
int pedestrianNode(V p,double radius)const{
 int best=-1;
 for(int n:nodesNear(p,radius))if(lines[nodes[n].road].kind!=2&&pedestrianArea(nodes[n].p)){
  double distance=(nodes[n].p-p).len();
  if(distance<radius){radius=distance;best=n;}
 }
 return best;
}
vector<V> footRoute(V from,V to){
 int a=pedestrianNode(from,900),b=pedestrianNode(to,900);
 if(a<0||b<0)return {};
 vector<double> cost(nodes.size(),1e18);vector<int> previous(nodes.size(),-1);
 priority_queue<pair<double,int>> pending;cost[a]=0;pending.push({0,a});
 while(!pending.empty()){
  auto [score,n]=pending.top();pending.pop();
  if(-score>cost[n])continue;
  if(n==b)break;
  for(int m:nodes[n].links){
   if(lines[nodes[m].road].kind==2||!pedestrianArea(nodes[m].p))continue;
   double next=cost[n]+(nodes[m].p-nodes[n].p).len();
   if(next>=cost[m])continue;
   cost[m]=next;previous[m]=n;pending.push({-next,m});
  }
 }
 if(cost[b]>=1e18)return {};
 vector<V> path;
 for(int n=b;n>=0;n=previous[n])path.push_back(nodes[n].p);
 reverse(path.begin(),path.end());path.push_back(to);return path;
}
void queueReport(Person &w,Look look,bool crew){
 Report report{w.id,s.time+reportDelay,look,scene};
 report.mobile=w.mobile;report.crew=crew;report.caller=w.p;report.phone=w.p;
 if(!report.mobile){
  vector<pair<double,int>> candidates;
  for(int key:booths){
   double distance=(cellCenter(key)-w.p).len();
   if(distance<2400)candidates.push_back({distance,key});
  }
  sort(candidates.begin(),candidates.end());
  for(auto [distance,key]:candidates){
   (void)distance;
   V phone=cellCenter(key);
   auto path=footRoute(w.p,phone);
   if(path.empty())continue;
   report.phone=phone;report.path=move(path);report.due=-1;
   reports.push_back(move(report));return;
  }
  note("WITNESS LOOKING FOR A PUBLIC PHONE",2);return;
 }
 reports.push_back(move(report));
}
void reportTick(double dt){
 for(size_t i=0;i<reports.size();){
  auto &r=reports[i];
  Person *w=nullptr;
  for(auto &person:people)if(person.id==r.witness){w=&person;break;}
  if(w&&w->hp<=0){reports.erase(reports.begin()+i);continue;}
  if(!r.mobile&&r.due<0){
   V goal=r.step<r.path.size()?r.path[r.step]:r.phone;
   double angle=0,steps=0;
   stepToward(r.caller,goal,65,dt,angle,steps);
   if(w){w->p=r.caller;w->angle=angle;w->steps+=steps;}
   if((r.caller-goal).len()<12){
    if(r.step<r.path.size())r.step++;
    if(r.step>=r.path.size()&&(r.caller-r.phone).len()<20)r.due=s.time+reportDelay;
   }
  }
  if(r.due>=0&&s.time>=r.due){
   Report done=r;reports.erase(reports.begin()+i);
   if(done.crew&&!feudOver)crewLearns(done);
   if(!done.crew){
    if(chapter==HeadHome)continue;
    streetStars=max(streetStars,1);
    note("POLICE HAVE A WITNESS DESCRIPTION",4);lastKnown=done.scene;
    if(chapter==NoStory||chapter>=HeadHome){
     int n=nearestNode(done.scene,900);
     if(n>=0&&cops.size()<4)cops.push_back({nodes[n].p,0,0,true,3});
    }
   }
  }else i++;
 }
}
int nearestWeapon(){
 if(mounted>=0)return -1;
 int best=-1;double distance=48;
 for(size_t i=0;i<groundWeapons.size();i++){
  double d=(groundWeapons[i].p-me().p).len();
  if(d<distance&&sightLine(me().p,groundWeapons[i].p)){distance=d;best=int(i);}
 }
 return best;
}
bool pickWeapon(){
 int i=nearestWeapon();if(i<0)return false;
 int weapon=groundWeapons[i].weapon;
 auto &drop=groundWeapons[i];
 if(!acceptWeapon({weapon,drop.rounds<0?gear[weapon].mag:drop.rounds,drop.reserve,drop.finish,drop.part}))return true;
 string name=gunName(weapon,drop.finish,drop.part);
 groundWeapons.erase(groundWeapons.begin()+i);
 note("PICKED UP / "+name);return true;
}
void dropWeapon(){
 int weapon=belt().weapon;
 if(weapon==Fists){note("NOTHING TO DROP");return;}
 groundWeapons.push_back({me().p,weapon,belt().rounds[weapon],belt().reserve[weapon],gunFinish[weapon],gunPart[weapon]});
 string name=gunName(weapon,gunFinish[weapon],gunPart[weapon]);removeCarriedWeapon(weapon);
 note("DROPPED / "+name);
}
bool safeHouse(){
 if(!referenceCanvas()||(me().p-coveAt).len()>120)return false;
 if(chapter!=NoStory&&chapter<HeadHome){note("LOSE THE COPS FIRST");return true;}
 if(chapter==HeadHome){note(mounted>=0?"F TO GET OUT":"F TO ENTER THE SAFE HOUSE",3);return true;}
 if(!cops.empty()||feud){note("NOT SAFE WHILE YOU ARE BEING HUNTED");return true;}
 if(mounted>=0){note("F TO PARK AND GET OUT");return true;}
 health=100;view=1;menuPage=menuRow=0;
 note("RAY'S SAFE HOUSE / SAVE AND REST",5);autosave();return true;
}
bool rideGround(V p,int type,double radius=14)const{
 if(type==Helipad||type==ParkedHelicopter||type==ParkedPlane)return inMap(p);
 if(serviceSolid(p,radius))return false;
 if(type!=Airboat)return openAt(p,radius);
 return inMap(p)&&!editedBuilding(p);
}
void placeEscapeVehicles(){
 if(!referenceCanvas())return;
 V buggy=dryGround(swampAt+V{-96,80});
 parking.push_back({SwampBuggy,buggy,PI});
 bool found=false;
 for(int r=0;r<=30&&!found;r++)for(int y=320-r;y<=320+r&&!found;y++)for(int x=475-r;x<=475+r&&!found;x++){
  if(x<1||y<1||x+1>=imageMap.width||y+1>=imageMap.height||!referenceWater[y*imageMap.width+x])continue;
  for(V side:directions){
   int nx=x+int(side.x),ny=y+int(side.y);
   if(referenceWater[ny*imageMap.width+nx])continue;
   V p=imageSpot(x+.5,y+.5)+side*(imageScale*.5-16);
   if(!editedBuilding(p)&&walk(p+side*32)){
    parking.push_back({Airboat,p,atan2(side.y,side.x)});found=true;break;
   }
  }
 }
}
void civicTick(double dt){
 bool requested=streetStars>=1&&streetStars<=3&&any_of(cops.begin(),cops.end(),[&](const Cop &cop){
  return cop.hp>0&&(cop.p-me().p).len()<250&&sightLine(cop.p,me().p);
 });
 if(requested&&!streetSurrenderAsked)note("POLICE / STOP AND PRESS F TO SURRENDER",4);
 streetSurrenderAsked=requested;
 if(chapter!=NoStory&&chapter<=HeadHome)return;
 bool caught=false,visible=false;
 for(auto &cop:cops)if(cop.hp>0){
  bool seen=(cop.p-me().p).len()<sightRange&&sightLine(cop.p,me().p);
  visible|=seen;cop.swat=streetStars>=4;
  V goal=seen?me().p:lastKnown;
  stepToward(cop.p,goal,75,dt,cop.angle,cop.steps);
  if(seen&&lethalResponse(streetStars,belt().weapon,file().yielded)&&(cop.p-me().p).len()<275&&s.time>=cop.fireAt){
   cop.fireAt=s.time+1.2;shots.push_back({cop.p,me().p,s.time+.12});health-=10;
   if(health<=0){downed();cops.clear();break;}
  }
  caught|=seen&&(cop.p-me().p).len()<28;
 }
 pinned=caught?pinned+dt:0;
 if(pinned>(file().yielded?1.2:3))busted();
 policeUnseen=visible?0:policeUnseen+dt;
 if(policeUnseen>45){cops.clear();streetStars=0;file().yielded=false;}
}
