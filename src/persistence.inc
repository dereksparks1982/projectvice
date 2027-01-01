// Included inside Game. What lasts: the world clock, wrecked and abandoned
// cars, the three tow yards, and saved games.

// Day is 06:00-18:00 and night the rest; each lasts six real hours of play.
static constexpr double gameHourSeconds=1800,startHour=16;
static constexpr double crushAfter=24*gameHourSeconds,wreckWait=20,abandonWait=120,autosaveEvery=60;
static constexpr int impoundFee=150,saveSlots=3;
static constexpr const char *yardNames[3]={"COVE TOWING","PEN CITY TOWING","CAYO TOWING"};

struct Towed{int yard,type;U color;bool mine;double due;vector<StoredWeapon> cargo{};unsigned plate=0,model=0;};
struct TowJob{bool active=false,hooked=false;V p,from;double angle=0;vector<V> path;size_t step=0;
 StreetVehicle car{ParkedCar,{},0};};

vector<V> yards;
vector<Towed> towed;
TowJob tow;
double worldClock=0,autosaveAt=0;
bool autosaveOn=true,confirmNew=false;
string saveDir;
int menuPage=0,menuRow=0;

double gameHour()const{return fmod(startHour+worldClock/gameHourSeconds,24.);}
int gameDay()const{return 1+int((startHour+worldClock/gameHourSeconds)/24);}
static string clockName(double hour){
 int minutes=int(hour*60)%1440,h=minutes/60%12,m=minutes%60;
 return to_string(h?h:12)+":"+(m<10?"0":"")+to_string(m)+(minutes<720?" AM":" PM");
}
// 0 in daylight, 1 in the dead of night, with a short dusk and dawn.
double darkness()const{
 double h=gameHour();
 return h<12?clamp(6.5-h,0.,1.):clamp(h-17.5,0.,1.);
}

void placeYards(){
 yards.clear();
 if(!referenceCanvas())return;
 for(V at:{V{232,250},V{690,290},V{481,711}})yards.push_back(dryGround(imageSpot(at.x,at.y)));
}
int nearestYard(V p)const{
 int best=0;
 for(int i=1;i<int(yards.size());i++)if((yards[i]-p).len()<(yards[best]-p).len())best=i;
 return best;
}
void removeVehicle(size_t i){
 parking.erase(parking.begin()+i);
 if(mounted>int(i))mounted--;
 else if(mounted==int(i))mounted=-1;
}
void impound(const StreetVehicle &v,int yard){
 // The police collect their own cruisers.
 if(!v.police)towed.push_back({yard,v.type,v.color,v.mine,worldClock+crushAfter,v.cargo,v.plate,v.model});
 if(v.mine)note(string("YOUR CAR WAS TOWED TO ")+yardNames[yard],6);
}
void damageVehicle(StreetVehicle &v,int amount=1){
 if(v.hp<=0)return;
 v.hp=max(0,v.hp-amount);
 if(!v.hp){v.speed=0;v.idle=0;note(v.mine?"ENGINE IS DEAD / A TOW TRUCK WILL COME":"CAR WRECKED",4);}
}
int claimable(){
 if(mounted>=0)return -1;
 for(size_t i=0;i<towed.size();i++)
  if(towed[i].mine&&(yards[towed[i].yard]-me().p).len()<90)return int(i);
 return -1;
}
bool claimTowed(){
 int i=claimable();
 if(i<0)return false;
 if(me().money<impoundFee){note("THE TOW YARD WANTS $"+to_string(impoundFee));return true;}
 me().money-=impoundFee;
 Towed record=towed[i];towed.erase(towed.begin()+i);
 StreetVehicle car{record.type,yards[record.yard]+V{0,48},PI};car.color=record.color;car.mine=true;
 car.plate=record.plate;car.model=record.model;
 car.cargo=move(record.cargo);
 parking.push_back(car);
 if(chapter==Impound&&car.color==camaroBlue)chapter=StoryDone;
 note("YOUR CAR IS READY / F TO DRIVE",6);autosave();return true;
}
void startTow(size_t i){
 StreetVehicle car=parking[i];
 if((car.p-me().p).len()>1800){removeVehicle(i);impound(car,nearestYard(car.p));return;}
 tow={};tow.car=car;tow.active=true;
 int to=nearestNode(car.p,900),from=-1;
 for(int n:nodesNear(car.p,1300))
  if((nodes[n].p-me().p).len()>620&&(from<0||(nodes[n].p-car.p).len()<(nodes[from].p-car.p).len()))from=n;
 if(from>=0&&to>=0)tow.path=roadRoute(from,to);
 tow.p=tow.from=tow.path.empty()?car.p+V{700,0}:tow.path[0];
}
void towTick(double dt){
 for(size_t i=0;i<cops.size();)if(!cops[i].foot&&cops[i].hp<=0){
  StreetVehicle wreck{ParkedCar,cops[i].p,cops[i].angle};
  wreck.hp=0;wreck.police=true;wreck.color=0x24293d;
  parking.push_back(wreck);cops.erase(cops.begin()+i);
 }else i++;
 for(size_t i=0;i<towed.size();)if(worldClock>=towed[i].due){
  Towed gone=towed[i];towed.erase(towed.begin()+i);
  if(gone.mine){
   note("UNCLAIMED / YOUR CAR WAS CRUSHED",6);
   if(chapter==Impound&&gone.color==camaroBlue)chapter=StoryDone;
  }
 }else i++;
 if(yards.empty())return;
 V player=me().p;
 for(size_t i=0;i<parking.size();i++){
  auto &v=parking[i];
  // Only wrecks and cars left sitting in the road are collected, never the
  // Camaro while the chase is still on.
  bool chased=(v.color==camaroBlue||(v.barricade&&v.hp>0))&&chapter>=Chase&&chapter<HeadHome;
  if(int(i)==mounted||v.cab||v.associate||v.type==Helipad||v.type==ParkedHelicopter||v.type==ParkedPlane||v.type==ParkedCycle||chased||(v.hp>0&&!editedRoad(v.p))){v.idle=0;continue;}
  v.idle+=dt;
  if(!tow.active&&(v.hp<=0?v.idle>wreckWait:v.idle>abandonWait&&(v.p-player).len()>500)){startTow(i);break;}
 }
 if(!tow.active)return;
 V goal;bool end=false;
 if(!tow.hooked){
  int found=-1;
  for(size_t i=0;i<parking.size();i++)
   if(int(i)!=mounted&&(parking[i].p-tow.car.p).len()<1){found=int(i);break;}
  if(found<0){tow.active=false;return;}  // Somebody drove it away first.
  goal=tow.step<tow.path.size()?tow.path[tow.step]:tow.car.p;
  if((goal-tow.p).len()<12){
   if(tow.step<tow.path.size())tow.step++;
   else{tow.car=parking[found];removeVehicle(found);tow.hooked=true;return;}
  }
 }else{
  goal=tow.step?tow.path[tow.step-1]:tow.from;
  if((goal-tow.p).len()<12){if(tow.step)tow.step--;else end=true;}
  if(end||(tow.p-player).len()>1400){tow.active=false;impound(tow.car,nearestYard(tow.p));return;}
 }
 V d=goal-tow.p;
 if(d.len()>0){tow.angle=atan2(d.y,d.x);tow.p=tow.p+d.unit()*min(d.len(),300*dt);}
}

string savePath(int slot)const{return saveDir+"/save-"+to_string(slot)+".rc9";}
bool canSave()const{return cityLive&&!saveDir.empty()&&!rayHospitalPending&&(chapter==NoStory||chapter>=HeadHome);}
static void writeStreetVehicle(ostream &out,const StreetVehicle &v){
 out<<v.type<<' '<<v.p.x<<' '<<v.p.y<<' '<<v.angle<<' '<<v.color<<' '
  <<v.cab<<' '<<v.hp<<' '<<v.mine<<' '<<v.police<<' '<<v.barricade<<' '
  <<v.flat<<' '<<v.associate<<' '<<v.recovery<<' '<<v.company<<' '<<v.plate<<' '<<v.model<<'\n';writeStored(out,v.cargo);
}
static bool readStreetVehicle(istream &in,StreetVehicle &v,int version){
 if(!(in>>v.type>>v.p.x>>v.p.y>>v.angle>>v.color>>v.cab>>v.hp>>v.mine>>v.police))return false;
 if(version>=4&&!(in>>v.barricade))return false;
 if(version>=7&&(!(in>>v.flat>>v.associate>>v.recovery>>v.company)||!isfinite(v.recovery)||
    v.recovery<0||v.company<-1||v.company>2))return false;
 if(version>=9&&(!(in>>v.plate>>v.model)||v.model>(version>=10?cityModelOffset+citySpriteCount:5)))return false;
 if(version>=3&&!readStored(in,v.cargo))return false;
 return v.type>=0&&v.type<ToolsCount&&isfinite(v.p.x)&&isfinite(v.p.y)&&isfinite(v.angle)&&inMap(v.p);
}
bool writeSave(int slot){
 if(!canSave())return false;
 error_code ec;std::filesystem::create_directories(saveDir,ec);
 string path=savePath(slot),temporary=path+".tmp";
 {
  std::ofstream out(temporary);out.precision(17);
  const Hero &hero=me();
  out<<"RC9SAVE 10 "<<int(countyBase)<<'\n'
   <<worldClock<<' '<<hero.money<<' '<<bag().coat<<' '<<health<<' '<<chapter<<'\n'
   <<hero.p.x<<' '<<hero.p.y<<' '<<hero.a<<' '<<mounted<<' '<<kitWith<<'\n';
  out<<parking.size()<<'\n';
  for(auto &v:parking)writeStreetVehicle(out,v);
  auto records=towed;
  if(tow.active&&tow.hooked&&!tow.car.police)
   records.push_back({nearestYard(tow.p),tow.car.type,tow.car.color,tow.car.mine,worldClock+crushAfter,tow.car.cargo,tow.car.plate,tow.car.model});
  out<<records.size()<<'\n';
  for(auto &t:records){out<<t.yard<<' '<<t.type<<' '<<t.color<<' '<<t.mine<<' '<<t.due<<' '<<t.plate<<' '<<t.model<<'\n';writeStored(out,t.cargo);}
  out<<feud<<' '<<feudOver<<' '<<bossOut<<' '<<crewDown<<' '<<(huntAt-s.time)<<' '
   <<lastKnown.x<<' '<<lastKnown.y<<'\n';
  out<<knownCoats.size();for(int coat:knownCoats)out<<' '<<coat;
  out<<'\n'<<knownCars.size();for(auto &car:knownCars)out<<' '<<car.first<<' '<<car.second;
  out<<'\n'<<reports.size()<<'\n';
  for(auto &r:reports){
   out<<(r.due<0?-1:r.due-s.time)<<' '<<r.look.coat<<' '<<r.look.vehicle<<' '<<r.look.paint<<' '
    <<r.scene.x<<' '<<r.scene.y<<' '<<r.mobile<<' '<<r.crew<<' '<<r.caller.x<<' '<<r.caller.y<<' '
    <<r.phone.x<<' '<<r.phone.y<<' '<<r.step<<' '<<r.path.size();
   for(V p:r.path)out<<' '<<p.x<<' '<<p.y;
   out<<'\n';
  }
  out<<bag().owned<<' '<<bag().carried<<' '<<belt().weapon<<'\n';
  for(int i=0;i<Arms;i++)out<<belt().rounds[i]<<' '<<belt().reserve[i]<<' '<<gunFinish[i]<<' '<<gunPart[i]<<'\n';
  out<<groundWeapons.size()<<'\n';
  for(auto &drop:groundWeapons)out<<drop.p.x<<' '<<drop.p.y<<' '<<drop.weapon<<' '<<drop.rounds<<' '<<drop.reserve<<' '<<drop.finish<<' '<<drop.part<<'\n';
  out<<weaponLockers.size()<<'\n';
  for(auto &[key,items]:weaponLockers){out<<key<<'\n';writeStored(out,items);}
  out<<nextCasualty<<' '<<casualties.size()<<'\n';
  for(auto &body:casualties)writeCasualty(out,body);
  out<<medical.active<<'\n';
  if(medical.active){
   writeCasualty(out,medical.subject);
   out<<medical.phase<<' '<<medical.p.x<<' '<<medical.p.y<<' '<<medical.medic.x<<' '<<medical.medic.y<<' '
    <<medical.destination.x<<' '<<medical.destination.y<<' '
    <<medical.angle<<' '<<medical.step<<' '<<medical.path.size()<<'\n';
   for(V p:medical.path)out<<p.x<<' '<<p.y<<'\n';
  }
  out<<radioOn<<' '<<radioVolume<<' '<<quoted(radioStation)<<'\n';
  out<<streetStars<<' '<<headlightsOn<<' '<<flashlightOn<<'\n';
  out<<taxiCompany<<' '<<properties.size()<<'\n';
  for(auto &home:properties){
   out<<home.owned<<' '<<home.cars.size()<<'\n';
   for(auto &car:home.cars)writeStreetVehicle(out,car);
  }
  writeSocial(out);
  if(!out.flush())return false;
 }
 std::filesystem::rename(temporary,path,ec);return !ec;
}
void autosave(){if(autosaveOn&&canSave()&&!writeSave(0))note("AUTOSAVE FAILED / CHECK THE SAVE FOLDER",5);}
bool readSave(int slot){
 if(saveDir.empty())return false;
 std::ifstream in(savePath(slot));
 string tag;int version=0,base=0,money=0,coat=0,part=0,ride=-1,kit=0;
 double clock=0,life=0,angle=0;V at;
 if(!(in>>tag>>version>>base)||tag!="RC9SAVE"||(version<1||version>10)||base!=int(countyBase))return false;
 in>>clock>>money>>coat>>life>>part>>at.x>>at.y>>angle>>ride>>kit;
 size_t n=0;
 vector<StreetVehicle> cars;vector<Towed> records;vector<int> coats;
 vector<pair<int,U>> rides;vector<Report> pending;
 if(!(in>>n)||n>4096)return false;
 for(size_t i=0;i<n&&in;i++){
  StreetVehicle v{ParkedCar,{},0};
  if(!readStreetVehicle(in,v,version))return false;
  cars.push_back(v);
 }
 if(!(in>>n)||n>4096)return false;
 for(size_t i=0;i<n&&in;i++){
  Towed t{};in>>t.yard>>t.type>>t.color>>t.mine>>t.due;
  if(version>=9&&(!(in>>t.plate>>t.model)||t.model>(version>=10?cityModelOffset+citySpriteCount:5)))return false;
  if(t.yard<0||t.yard>2)return false;
  if(version>=3&&!readStored(in,t.cargo))return false;
  records.push_back(t);
 }
 bool hunted=false,over=false,boss=false;int down=0;double hunt=0;V known;
 in>>hunted>>over>>boss>>down>>hunt>>known.x>>known.y;
 if(!(in>>n)||n>64)return false;
 for(size_t i=0;i<n&&in;i++){int c=0;in>>c;coats.push_back(c);}
 if(!(in>>n)||n>256)return false;
 for(size_t i=0;i<n&&in;i++){pair<int,U> c{};in>>c.first>>c.second;rides.push_back(c);}
 if(!(in>>n)||n>4096)return false;
 for(size_t i=0;i<n&&in;i++){
  Report r{-1,0,{},{}};
  in>>r.due>>r.look.coat>>r.look.vehicle>>r.look.paint>>r.scene.x>>r.scene.y;
  if(version>=2){
   size_t points=0;
   if(!(in>>r.mobile>>r.crew>>r.caller.x>>r.caller.y>>r.phone.x>>r.phone.y>>r.step>>points)||points>200000||r.step>points)return false;
   if(!isfinite(r.caller.x)||!isfinite(r.caller.y)||!isfinite(r.phone.x)||!isfinite(r.phone.y)||
     (!r.mobile&&(!inMap(r.caller)||!inMap(r.phone))))return false;
   for(size_t j=0;j<points;j++){
    V p;if(!(in>>p.x>>p.y)||!isfinite(p.x)||!isfinite(p.y)||!inMap(p))return false;
    r.path.push_back(p);
   }
  }
  pending.push_back(r);
 }
 uint64_t owned=bit(Fists)|bit(Pistol),carried=owned;int weapon=Pistol;
 Belt equipment;vector<GroundWeapon> drops;
 int finishes[Arms]{},parts[Arms]{};unordered_map<int,vector<StoredWeapon>> lockers;
 if(version>=2){
  if(!(in>>owned>>carried>>weapon)||weapon<0||weapon>=Arms||!(carried&bit(Fists))||
     (owned&~allArms)||(carried&~owned)||!(carried&bit(weapon)))return false;
  for(int i=0;i<Arms;i++){
   if(!(in>>equipment.rounds[i]>>equipment.reserve[i])||
     equipment.rounds[i]<0||equipment.rounds[i]>gear[i].mag||equipment.reserve[i]<0)return false;
   if(version>=3&&(!(in>>finishes[i]>>parts[i])||finishes[i]<0||finishes[i]>3||parts[i]<0||parts[i]>2))return false;
  }
  if(!(in>>n)||n>4096)return false;
  for(size_t i=0;i<n;i++){
   GroundWeapon drop{};
   if(!(in>>drop.p.x>>drop.p.y>>drop.weapon>>drop.rounds>>drop.reserve)||!isfinite(drop.p.x)||!isfinite(drop.p.y)||!inMap(drop.p)||
     drop.weapon<=Fists||drop.weapon>=Arms)return false;
   if(drop.rounds<-1||drop.rounds>gear[drop.weapon].mag||drop.reserve<0)return false;
   if(version>=3&&(!(in>>drop.finish>>drop.part)||drop.finish<0||drop.finish>3||drop.part<0||drop.part>2))return false;
   drops.push_back(drop);
  }
  if(version>=3){
   if(!(in>>n)||n>4096)return false;
   for(size_t i=0;i<n;i++){
    int key=0;vector<StoredWeapon> items;
    if(!(in>>key)||key<0||!readStored(in,items)||!lockers.emplace(key,move(items)).second)return false;
   }
  }
 }
 vector<Casualty> bodies;MedicalJob unit;int nextBody=1;
 if(version>=4){
  if(!(in>>nextBody>>n)||nextBody<1||n>4096)return false;
  unordered_set<int> ids;
  for(size_t i=0;i<n;i++){
   Casualty body{};
   if(!readCasualty(in,body)||body.id>=nextBody||!ids.insert(body.id).second)return false;
   bodies.push_back(body);
  }
  if(!(in>>unit.active))return false;
  if(unit.active){
   size_t points=0;
   if(!readCasualty(in,unit.subject)||!(in>>unit.phase>>unit.p.x>>unit.p.y>>unit.medic.x>>unit.medic.y>>
     unit.destination.x>>unit.destination.y>>
     unit.angle>>unit.step>>points)||unit.phase<0||unit.phase>3||points>200000||unit.step>points||
     !inMap(unit.p)||!inMap(unit.medic)||!isfinite(unit.angle)||(unit.phase==3&&!inMap(unit.destination)))return false;
   for(size_t i=0;i<points;i++){
    V p;if(!(in>>p.x>>p.y)||!isfinite(p.x)||!isfinite(p.y)||!inMap(p))return false;unit.path.push_back(p);
   }
  }
 }
 bool radioPlaying=false;int volume=70;string station;
 if(version>=5&&(!(in>>radioPlaying>>volume>>quoted(station))||volume<0||volume>100||station.size()>512))return false;
 int stars=0;bool headlights=true,flashlight=false;
 if(version>=6&&(!(in>>stars>>headlights>>flashlight)||stars<0||stars>6))return false;
 int company=-1;
 vector<pair<bool,vector<StreetVehicle>>> deeds;
 if(version>=7){
  size_t count=0;if(!(in>>company>>count)||company<-1||company>2||count!=(referenceCanvas()?9u:0u))return false;
  for(size_t i=0;i<count;i++){
   bool owned=false;size_t slots=0;
   if(!(in>>owned>>slots)||slots>2||(!owned&&slots)||(i%3!=2&&slots))return false;
   vector<StreetVehicle> garage;
   for(size_t j=0;j<slots;j++){StreetVehicle car{ParkedCar,{},0};if(!readStreetVehicle(in,car,version))return false;garage.push_back(move(car));}
   deeds.push_back({owned,move(garage)});
  }
 }
 int phone=NoPhone,price[stockCount]{},last[stockCount]{},held[stockCount]{},stage[FriendCount]{};
 double dies=0;long long tick=0;
 if(version>=8){
  if(!(in>>phone>>dies>>tick)||phone<NoPhone||phone>GiftPhone||!isfinite(dies)||tick<0)return false;
  for(int i=0;i<stockCount;i++)
   if(!(in>>price[i]>>last[i]>>held[i])||price[i]<2||price[i]>999||held[i]<0||held[i]>100000)return false;
  for(int &value:stage)if(!(in>>value)||value<Stranger||value>Betrayed)return false;
 }
 if(!in||ride<-1||ride>=int(cars.size()))return false;
 beginRidePreview();
 if(!yards.size()&&!records.empty())return false;
 worldClock=clock;me().money=money;bag().coat=clamp(coat,0,3);health=life;chapter=part;cops.clear();
 rayDownUntil=0;rayHospitalPending=0;
 radioEntry=0;
 parking=move(cars);towed=move(records);mounted=ride;kitWith=kit;
 // Rebuilding the city restarted the opening; drop its live state.
 kitDriving=autopilot=hasDestination=spikesDown=false;gpsLine.clear();placeJobCars();
 policeHelicopters.clear();taxiCompany=company;
 for(auto &car:parking)if(car.associate&&!car.recovery)car.recovery=worldClock+30;
 if(version<7)placeHelicopters();
 for(size_t i=0;i<deeds.size();i++){properties[i].owned=deeds[i].first;properties[i].cars=move(deeds[i].second);}
 me().p=camera=kitAt=at;me().a=angle;me().car=-1;
 feud=hunted;feudOver=over;bossOut=boss;crewDown=down;huntAt=s.time+hunt;lastKnown=known;
 knownCoats=move(coats);knownCars=move(rides);
 for(auto &r:pending)if(r.due>=0||version==1)r.due+=s.time;
 reports=move(pending);
 bag().owned=owned;bag().carried=carried;belt()=equipment;belt().weapon=weapon;groundWeapons=move(drops);
 copy(begin(finishes),end(finishes),gunFinish);copy(begin(parts),end(parts),gunPart);weaponLockers=move(lockers);
 casualties=move(bodies);medical=move(unit);nextCasualty=nextBody;
 radioOn=radioPlaying;radioVolume=volume;radioStation=move(station);
 if(version>=8){
  phoneKind=phone;phoneDies=dies;marketTick=tick;
  for(int i=0;i<stockCount;i++){stockPrice[i]=price[i];stockLast[i]=last[i];shares[i]=held[i];}
  copy(begin(stage),end(stage),friendStage);
 }else marketTick=(long long)(clock/marketSeconds);
 mapIconsDirty=true;
 streetStars=stars;headlightsOn=headlights;flashlightOn=flashlight;streetSurrenderAsked=false;file().yielded=false;
 arrowFrom=-1e9;streetCameraTarget=streetCameraAngle=0;streetCameraPending=mounted>=0;
 autosaveAt=s.time+autosaveEvery;view=0;
 return true;
}
void readSettings(){
 std::ifstream in(saveDir+"/settings.rc9");bool on=true;
 if(!(in>>on))return;
 autosaveOn=on;in>>ws;if(in.eof())return;
 int volume=70;string station;bool playing=false;
 if(!(in>>volume>>quoted(station)>>playing)||volume<0||volume>100||station.size()>512){
  cerr<<"INVALID RADIO SETTINGS / "<<saveDir<<"/settings.rc9\n";return;
 }
 radioVolume=volume;radioStation=move(station);radioOn=playing;
 hotrodStation=radioStation;hotrodRadioOn=radioOn;
 in>>ws;
 if(!in.eof()&&(!(in>>quoted(hotrodStation)>>hotrodRadioOn)||hotrodStation.size()>512)){
  cerr<<"INVALID HOTROD RADIO SETTINGS / "<<saveDir<<"/settings.rc9\n";
  hotrodStation=radioStation;hotrodRadioOn=radioOn;
 }
}
bool writeSettings(){
 if(saveDir.empty())return true;
 error_code ec;std::filesystem::create_directories(saveDir,ec);
 std::ofstream out(saveDir+"/settings.rc9");
 out<<autosaveOn<<' '<<radioVolume<<' '<<quoted(radioStation)<<' '<<radioOn<<' '<<quoted(hotrodStation)<<' '<<hotrodRadioOn<<'\n';
 if(ec||!out.flush()){cerr<<"COULD NOT SAVE SETTINGS / "<<saveDir<<'\n';note("COULD NOT SAVE RADIO SETTINGS",5);return false;}
 return true;
}
void toggleAutosave(){
 autosaveOn=!autosaveOn;
 writeSettings();
}
void continueGame(){
 if(!startSet&&autosaveOn&&readSave(0))note("WELCOME BACK / ESC FOR SAVE AND LOAD",5);
}
void newGame(){
 if(!saveDir.empty()){error_code ec;std::filesystem::remove(savePath(0),ec);}
 beginRidePreview();camera=focus();view=0;
}

// The pause menu. Page 0 is the menu, 1 picks a save slot, 2 a load slot.
string slotName(int slot)const{
 string name=slot?"SLOT "+to_string(slot):"AUTOSAVE";
 std::ifstream in(savePath(slot));
 string tag;int version=0,base=0,money=0;double clock=0;
 if(saveDir.empty()||!(in>>tag>>version>>base>>clock>>money))return name+" / EMPTY";
 double hours=startHour+clock/gameHourSeconds;
 return name+" / DAY "+to_string(1+int(hours/24))+"  "+clockName(fmod(hours,24.))+"  $"+to_string(money);
}
vector<string> menuRows()const{
 vector<string> rows;
 if(menuPage==0){
  rows={"RESUME","SAVE GAME","LOAD GAME",string("AUTOSAVE / ")+(autosaveOn?"ON":"OFF"),confirmNew?"PRESS AGAIN TO START OVER":"NEW GAME"};
  int home=nearbyProperty();
  if((home>=0&&properties[home].owned&&!properties[home].garage)||
     (referenceCanvas()&&(s.h[s.active].p-coveAt).len()<120))rows.push_back("SAFE HOUSE WEAPON LOCKER");
  return rows;
 }
 for(int slot=menuPage==1?1:0;slot<=saveSlots;slot++)rows.push_back(slotName(slot));
 rows.push_back("BACK");return rows;
}
static Rect menuButton(int row){return {230,150+row*48,500,40};}
void closeMenu(){view=0;menuPage=menuRow=0;confirmNew=false;}
void chooseMenu(){
 int rows=int(menuRows().size());
 if(menuPage){
  int slot=menuRow+(menuPage==1?1:0);
  if(menuRow==rows-1){menuRow=menuPage;menuPage=0;return;}
  if(menuPage==1){
   bool saved=writeSave(slot);closeMenu();
   note(saved?"GAME SAVED / SLOT "+to_string(slot):"COULD NOT SAVE",4);
  }else if(readSave(slot)){closeMenu();note("GAME LOADED",4);}
  else note("NOTHING SAVED THERE",3);
  return;
 }
 if(menuRow!=4)confirmNew=false;
 if(menuRow==0)closeMenu();
 else if(menuRow==1){
  if(canSave()){menuPage=1;menuRow=0;}
  else{closeMenu();note(rayHospitalPending?"YOU CANNOT SAVE BEFORE HOSPITAL RECOVERY":"YOU CANNOT SAVE IN THE MIDDLE OF A CHASE",4);}
 }else if(menuRow==2){menuPage=2;menuRow=0;}
 else if(menuRow==3)toggleAutosave();
 else if(menuRow==5){
  int home=nearbyProperty();
  if(home>=0){propertyLocker();return;}
  openStorage(2);return;
 }
 else if(confirmNew){closeMenu();newGame();}
 else confirmNew=true;
}
void menuKey(int key){
 int rows=int(menuRows().size());
 if(key==27){if(menuPage){menuRow=menuPage;menuPage=0;}else closeMenu();}
 else if(key==1073741906||key=='w'){menuRow=(menuRow+rows-1)%rows;confirmNew=false;}
 else if(key==1073741905||key=='s'){menuRow=(menuRow+1)%rows;confirmNew=false;}
 else if(key==13||key==' '||key=='e')chooseMenu();
 else if(key==1073741893){closeMenu();startEdit();}
}
void menuClick(V at){
 for(int i=0;i<int(menuRows().size());i++)if(menuButton(i).covers(at)){menuRow=i;chooseMenu();return;}
}
