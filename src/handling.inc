// Wheels, motor and ground feel for city vehicles, included inside class Game.
enum Footing {OnPavement,OnGravel,OnDirt,OnGrass,OnMud};
unordered_set<int> looseRoads;
unordered_map<int,unsigned char> ruts;
double bog=0;
struct DriftSmoke{V p;double born;};
vector<DriftSmoke> driftSmoke;
double lastDriftSmoke=-1e9;

Footing footing(V p){
 int ink=terrainOverride(p);
 if(ink==MudInk||ink==BogInk||ink==SwampInk||ink==MarshInk)return OnMud;
 if(referenceCanvas()){
  V q=(p-imageMapOrigin())*(1./imageScale);
  if(trackGap(q,trackCourse(mudTrack))<1.3)return OnMud;
  if(trackGap(q,trackCourse(0))<1.1)return OnDirt;
 }
 if(editedRoad(p))return looseRoads.count(terrainKey(p))?OnGravel:OnPavement;
 if(ink==DirtInk)return OnDirt;
 if(ink==SandInk||ink==RockInk)return OnGravel;
 if(ink==ConcreteInk)return OnPavement;
 if(referenceCanvas()){
  V q=(p-imageMapOrigin())*(1./imageScale);
  if(q.x>230&&q.x<610&&q.y>275&&q.y<610)return OnMud;
 }
 return OnGrass;
}
struct Surface{double grip,top,power;};
static Surface surfaceFeel(Footing f,int type){
 constexpr Surface feel[]={{1,1,1},{.55,.82,.8},{.65,.85,.85},{.7,.72,.75},{.3,.42,.55}};
 Surface s=feel[f];
 // Big tyres and four-wheel drive cope with the rough.
 double help=type==SwampBuggy?.65:type==ParkedPickup?.3:0;
 if(f!=OnPavement){s.grip+=(1-s.grip)*help;s.top+=(1-s.top)*help;s.power+=(1-s.power)*help;}
 return s;
}
// Applies motor, brakes and tyres for one frame and returns the intended new position.
V rollVehicle(StreetVehicle &v,Controls c,double dt,double top){
 Footing ground=footing(v.p);
 Surface feel=surfaceFeel(ground,v.type);
 auto rut=ruts.find(terrainKey(v.p));
 double deep=ground==OnMud&&rut!=ruts.end()?rut->second/255.:0;
 top*=feel.top*(1-.25*deep);
 double throttle=-c.y,speed=v.speed;
 if(throttle&&speed*throttle<0){
  speed+=throttle*330*feel.grip*dt;
 }else if(throttle){
  // The motor pulls hardest low in each gear and lets go briefly on a change.
  double limit=throttle<0?top*.35:top,pace=clamp(abs(speed)/max(1.,limit),0.,1.);
  int gear=min(3,int(pace*4));
  if(gear>v.gear)v.shift=.16;
  v.gear=gear;v.shift=max(0.,v.shift-dt);
  double power=(240-38*gear)*(1-.25*(pace*4-gear))*feel.power*(1-.8*bog);
  if(v.shift>0)power*=.15;
  if(abs(speed)<limit)speed+=throttle*min(power*dt,limit-abs(speed));
 }else v.gear=0;
 if(!throttle||abs(speed)>top)speed*=pow(ground==OnMud?.12:ground==OnPavement?.6:.4,dt);
 if(c.fast&&v.type!=ParkedCycle)speed*=pow(.08,dt*feel.grip);
 if(abs(speed)<1&&!throttle)speed=0;
 // Turning the body leaves momentum behind; tyres pull it back as grip allows.
 double turn=c.x*dt*(v.type==ParkedCycle?3.6:2.8)*clamp(speed/38.,-1.,1.)/(1+abs(speed)/700.);
 double forward=speed*cos(turn)+v.lateral*sin(turn);
 double side=v.lateral*cos(turn)-speed*sin(turn);
 v.angle+=turn;
 bool drifting=c.drift&&v.type!=ParkedMotor;
 double hold=8.*feel.grip*(drifting?.12:c.fast?.25:1);
 side*=exp(-hold*dt);
 v.speed=forward;v.lateral=v.type==ParkedCycle?0:side;
 V right=dir(v.angle+PI/2);
 return v.p+dir(v.angle)*(v.speed*dt)+right*(v.lateral*dt);
}
void emitDriftSmoke(const StreetVehicle &v){
 if(s.time-lastDriftSmoke<.1)return;
 lastDriftSmoke=s.time;
 V rear=v.p-dir(v.angle)*23,side=dir(v.angle).left()*10;
 driftSmoke.push_back({rear+side,s.time});driftSmoke.push_back({rear-side,s.time});
}
void driftSmokeTick(){
 driftSmoke.erase(remove_if(driftSmoke.begin(),driftSmoke.end(),[&](const DriftSmoke &p){
  return s.time-p.born>=.8;
 }),driftSmoke.end());
}
// Spinning wheels dig in; rocking between forward and reverse works the car free.
void churnMud(StreetVehicle &v,Controls c,double dt,double moved){
 if(footing(v.p)!=OnMud){bog=max(0.,bog-2*dt);return;}
 double dig=v.type==SwampBuggy?.08:v.type==ParkedPickup?.18:.3;
 if(c.y&&abs(v.speed)<60)bog=min(1.,bog+dig*dt);
 else bog=max(0.,bog-.35*dt);
 if(c.y&&v.speed*-c.y<-15)bog=max(0.,bog-1.2*dt);
 if(moved>0){
  auto &depth=ruts[terrainKey(v.p)];
  depth=min(255,depth+(c.y?3:1));
 }
 if(bog>.6)note("BOGGED DOWN / ROCK IT BACK AND FORTH",.5);
}
