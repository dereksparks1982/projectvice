int tests(bool images){
 Game g;g.init();
 auto sandbox=[&](){g.init();g.view=5;action(g,'s');g.ttl=0;};
 if(images){
  g.wheel();capture(g,"wheel");sandbox();g.equip(Assault);capture(g,"arms");g.init();g.view=7;capture(g,"supplies");g.init();
  capture(g,"start");g.s.time=1.2;g.update({},step);capture(g,"alley");
  for(int i=1;i<=4;i++){g.view=i;capture(g,"screen"+to_string(i));}
  g.view=0;g.switchTo();capture(g,"kit");g.camera={3210,960};g.s.time=235;capture(g,"bridge");
  g.camera={4050,960};capture(g,"pearl");
  g.init();g.enter();g.me().p=g.car().p={1910,997};g.camera=g.focus();capture(g,"pump");
  g.enter();g.me().p=stations[0].till()-V{58,0};g.equip(Pistol);g.secondaryAction();g.camera=g.focus();capture(g,"alarm");
  g.init();g.me().p=ports[7].quay();g.enter();g.camera=g.focus();capture(g,"nettle");
  g.s.time=163;g.camera=g.me().p={1535,6580};capture(g,"wet");
  g.init();g.me().p={7040,9906};g.camera=g.focus();g.dispatch();capture(g,"port");
  g.view=3;g.mapScale=2;capture(g,"detail");
  g.init();g.camera={11600,6200};capture(g,"flatwoods");
  g.camera={1500,8000};capture(g,"mangrove");
  g.camera={5500,10000};capture(g,"marsh");
  g.init();g.me().p={948,994};g.s.county.unit[0].car={800,994};g.report(0,1,g.me().p,0);
  g.camera=g.focus();for(int j=0;j<95;j++)g.update({},step);capture(g,"stop");
  g.init();g.me().p=jewels;g.camera=g.focus();capture(g,"mercer");g.secondaryAction();
  g.me().p={743,588};g.secondaryAction();g.camera=g.focus();capture(g,"door");
  g.init();g.report(0,6,g.me().p);g.file().delay=0;g.update({},step);capture(g,"search");
  g.init();g.cabinet(1);capture(g,"boot");
  g.init();g.me().p=g.s.cars[3].p;g.camera=g.focus();g.enter();capture(g,"bike");
  g.init();g.me().p=g.homeBay();g.camera=g.focus();action(g,'u');capture(g,"home");
  g.init();g.view=3;capture(g,"southmap");g.view=0;
  g.camera=trail[3];capture(g,"swamp");g.camera=mile[10];capture(g,"reef");
  g.init();g.startEdit();g.brush=Flower;capture(g,"editor");
  g.init();g.desk();capture(g,"desk");action(g,'l');capture(g,"paper");
  g.init();g.enter();g.puncture(0,17,-14);g.rubberTick(15);capture(g,"rubber");
  g.init();g.me().p=pads[0];g.desk();g.trade('5');g.fly({},step);capture(g,"scout");
  g.init();g.me().p=routines[0][4].p;action(g,'o');capture(g,"visit");
  g.init();
  auto visit=[&](V p,string name){g.me().p=g.camera=p;capture(g,name);};
  visit({11200,1920},"pencity");
  visit({9280,1920},"downtown");
  visit({3930,5440},"cypress");
  visit({4050,31040},"cove");
  visit({7680,4160},"freight");
  visit({14400,4300},"airport");
  g.init();
  g.camera={6500,4000};capture(g,"between");
  g.view=3;g.mapScale=0;capture(g,"worldmap");
  return 0;
 }
 int count=0,failed=0;
 auto check=[&](bool ok,string t){count++;if(!ok){cout<<"FAIL: "<<t<<endl;failed++;}};
 auto run=[&](double seconds,Controls c={}){for(int i=0;i<round(seconds*60);i++)g.update(c,step);};
 {
  check(vehicleAtlas.width==160&&vehicleAtlas.height==80,"the 25-variant vehicle atlas loads");
  check(cityVehicleAtlas.width==512&&cityVehicleAtlas.height==128,"the 118-sprite city vehicle atlas loads");
  check(buildingAtlas.width==768&&buildingAtlas.height==576,"the city building atlas loads");
  origin(center-g.me().p);fill(buf.begin(),buf.end(),0);
  vehicle({g.me().p,0,0,0x3569a0,101},false,false);auto first=buf;
  fill(buf.begin(),buf.end(),0);vehicle({g.me().p,0,0,0x3569a0,102},false,false);
  check(first!=buf,"different traffic models render distinct cars");
  fill(buf.begin(),buf.end(),0);vehicle({g.me().p,0,0,cityVehicleDesigns[0].color,106},false,false);first=buf;
  fill(buf.begin(),buf.end(),0);vehicle({g.me().p,0,0,cityVehicleDesigns[1].color,107},false,false);
  check(first!=buf,"new civilian vehicles render different designs");
  first=buf;
  fill(buf.begin(),buf.end(),0);vehicle({g.me().p,PI/2,0,cityVehicleDesigns[1].color,107},false,false);
  check(first!=buf,"new civilian vehicles render while rotated");
  fill(buf.begin(),buf.end(),0);
  vehicle({g.me().p,0,0,0xe9864d,100+int(cityModelOffset)+51},false,false);
  bool pickupFacesForward=false;
  for(int y=0;y<16&&!pickupFacesForward;y++)for(int x=0;x<32;x++){
   int ox=(50%16)*32,oy=(50/16)*16;
   U expected=cityVehicleAtlas.pixels[(oy+15-y)*512+ox+31-x];
   U original=cityVehicleAtlas.pixels[(oy+y)*512+ox+x];
   if(expected!=0xff00ff&&expected!=original&&buf[(int(center.y)+y*2-16)*W+int(center.x)+x*2-32]==expected)
    pickupFacesForward=true;
  }
  check(pickupFacesForward,"backwards pickup artwork is rotated to face its direction of travel");
  Game::StreetVehicle old{ParkedCar,g.me().p,0};old.model=5;
  stringstream data;Game::writeStreetVehicle(data,old);
  Game::StreetVehicle loaded{ParkedCar,{},0};
  check(Game::readStreetVehicle(data,loaded,9)&&loaded.model==5,"version 9 vehicle models remain readable");
  old.model=cityModelOffset+118;stringstream newer;Game::writeStreetVehicle(newer,old);
  check(Game::readStreetVehicle(newer,loaded,10)&&loaded.model==123,"new vehicle models round-trip through version 10");
  stringstream invalid;Game::writeStreetVehicle(invalid,old);
  check(!Game::readStreetVehicle(invalid,loaded,9),"version 9 rejects models outside its original range");
  origin();
 }
 {
  V p{3216,3216};
  vector<Prop> cells={{TownBuilding,p,0,3},{TownBuilding,p+V{32,0},0,3},
                      {TownBuilding,p+V{0,32},0,3},{TownBuilding,p+V{32,32},0,3},
                      {TownBuilding,p+V{64,0},0,4}};
  applyTerrain(cells);
  auto art=buildingArt.at(terrainKey(p)),neighbor=buildingArt.at(terrainKey(p+V{32,32}));
  check(art.w==2&&art.h==2&&art.sprite==neighbor.sprite&&buildingArt.at(terrainKey(p+V{64,0})).w==1,
   "connected building tiles share artwork while different finishes stay separate");
  origin(center-p);fill(buf.begin(),buf.end(),0);
  planArt(cells[0],0,false);auto left=buf;
  fill(buf.begin(),buf.end(),0);planArt(cells[1],0,false);
  check(left!=buf&&count_if(left.begin(),left.end(),[](U pixel){return pixel!=0;})>500,
   "building artwork renders across the editable tiles");
  cells.erase(cells.begin()+1);applyTerrain(cells);
  check(!editedBuilding(p+V{32,0})&&editedBuilding(p)&&buildingArt.count(terrainKey(p+V{32,0}))==0,
   "removing a building tile updates artwork without changing other collisions");
  applyTerrain({});origin();
 }
 {
  check(music.prepare(),"bundled title music loads in the expected stereo format");
  bool audible=true,quietSeams=true;
  for(const auto &track:music.tracks){
   long long energy=0;
   for(int16_t sample:track)energy+=abs(int(sample));
   audible&=!track.empty()&&energy>static_cast<long long>(track.size())*100;
   quietSeams&=!track.empty()&&abs(int(track.front()))<20&&abs(int(track.back()))<20;
  }
  check(audible&&music.tracks[0]!=music.tracks[1]&&music.tracks[1]!=music.tracks[2]&&
   music.tracks[2]!=music.tracks[3]&&music.tracks[3]!=music.tracks[4],
   "title and regional recordings are distinct and audible");
  bool fullTracks=music.tracks[0].size()>Music::rate*200*2;
  for(size_t i=1;i<music.tracks.size();i++)fullTracks&=music.tracks[i].size()>Music::rate*30*2;
  check(fullTracks,"the full title and regional tracks are loaded");
  check(quietSeams,"music loops begin and end quietly");
  size_t frame=Music::rate*10;
  bool stereoOk=false;
  if(music.tracks[0].size()>frame*2+1){
   music.playing=1;music.gain=Music::fadeFrames;music.cursor=frame;auto stereo=music.sample(1);
   stereoOk=stereo.first==int(music.tracks[0][frame*2])*3/8&&stereo.second==int(music.tracks[0][frame*2+1])*3/8;
  }
  check(stereoOk,"title music preserves both stereo channels");
  if(music.tracks[Music::Country-1].size()>frame*2+1){
   auto &country=music.tracks[Music::Country-1];
   music.playing=Music::Country;music.gain=Music::fadeFrames;music.cursor=frame;
   auto stereo=music.sample(Music::Country);
   check(stereo.first==int(country[frame*2])*3/8&&stereo.second==int(country[frame*2+1])*3/8,
    "regional music preserves both stereo channels");
  }else check(false,"regional music preserves both stereo channels");
  if(!music.tracks[0].empty()){music.playing=1;music.cursor=music.tracks[0].size()/2-1;music.sample(1);}
  check(!music.tracks[0].empty()&&music.cursor==0,"title music loops after its final stereo frame");
  music.playing=0;music.gain=0;
  music.selected=1;array<int16_t,4096> audio{};sound(nullptr,reinterpret_cast<uint8_t*>(audio.data()),int(audio.size()*sizeof(int16_t)));
  check(any_of(audio.begin(),audio.end(),[](int16_t sample){return sample!=0;}),"audio callback mixes the title music");
  music.selected=Music::Country;
  for(int i=0;i<Music::fadeFrames*2+1;i++)music.sample(Music::Country);
  check(music.playing==Music::Country&&music.gain==Music::fadeFrames,"regional changes fade out and in");
  fill(audio.begin(),audio.end(),0);sound(nullptr,reinterpret_cast<uint8_t*>(audio.data()),int(audio.size()*sizeof(int16_t)));
  check(any_of(audio.begin(),audio.end(),[](int16_t sample){return sample!=0;}),"audio callback mixes regional music");
  music.selected=0;fill(audio.begin(),audio.end(),0);sound(nullptr,reinterpret_cast<uint8_t*>(audio.data()),int(audio.size()*sizeof(int16_t)));
  for(int i=0;i<Music::fadeFrames;i++)music.sample(Music::Off);
  fill(audio.begin(),audio.end(),0);sound(nullptr,reinterpret_cast<uint8_t*>(audio.data()),int(audio.size()*sizeof(int16_t)));
  check(all_of(audio.begin(),audio.end(),[](int16_t sample){return sample==0;}),"music can be switched off independently");
  check(vehicleAudio.prepare(fs::read_symlink("/proc/self/exe").parent_path()/"assets"/"sounds"),
   "vehicle engine and siren loops load");
  check(pistolAudio.prepare(fs::read_symlink("/proc/self/exe").parent_path()/"assets"/"sounds"),
   "selected pistol recording loads");
  if(!pistolAudio.pcm.empty()){
   pistolAudio.trigger();int single=0,frames=0;
   while(!single&&frames++<2048)single=pistolAudio.sample();
   pistolAudio.cursors.fill(0);pistolAudio.trigger();pistolAudio.trigger();
   int overlap=0;for(int i=0;i<frames;i++)overlap=pistolAudio.sample();
   check(single!=0&&overlap==single*2,"successive pistol shots can overlap");
   pistolAudio.cursors.fill(0);
   fx=PistolTone;fill(audio.begin(),audio.end(),0);
   sound(nullptr,reinterpret_cast<uint8_t*>(audio.data()),int(audio.size()*sizeof(int16_t)));
   check(any_of(audio.begin(),audio.end(),[](int16_t sample){return sample!=0;}),
    "pistol recording plays through the audio callback");
   pistolAudio.cursors.fill(0);fx=0;
  }
  vehicleAudio.engineSpeed=100;vehicleAudio.engineLevel=1000;
  fill(audio.begin(),audio.end(),0);sound(nullptr,reinterpret_cast<uint8_t*>(audio.data()),int(audio.size()*sizeof(int16_t)));
  check(any_of(audio.begin(),audio.end(),[](int16_t sample){return sample!=0;}),"engine sounds remain audible with music off");
  vehicleAudio.engineLevel=0;vehicleAudio.engineGain=0;vehicleAudio.sirenLevel=1000;
  fill(audio.begin(),audio.end(),0);sound(nullptr,reinterpret_cast<uint8_t*>(audio.data()),int(audio.size()*sizeof(int16_t)));
  check(any_of(audio.begin(),audio.end(),[](int16_t sample){return sample!=0;}),"police sirens remain audible with music off");
  vehicleAudio.sirenLevel=0;vehicleAudio.sirenGain=0;
  bool oldTerrain=terrainOnly;terrainOnly=true;
  g.parking.clear();g.traffic.clear();g.cops.clear();g.mounted=-1;g.chapter=Game::NoStory;
  V listener=g.me().p;g.parking.push_back({ParkedCar,listener,0});g.mounted=0;
  auto idle=vehicleSoundState(g,true);
  g.parking[0].speed=180;
  auto driving=vehicleSoundState(g,true);
  g.cops.push_back({listener+V{300,0},0});
  auto near=vehicleSoundState(g,true);
  g.cops[0].p=listener+V{2000,0};
  auto far=vehicleSoundState(g,true);
  g.cops[0].foot=true;
  check(idle.engine==1000&&idle.speed==0&&driving.speed==180,"vehicle sound follows engine speed including idle");
  check(near.siren>0&&far.siren==0&&vehicleSoundState(g,false).siren==0,
   "pursuit sirens fade with distance and stay silent outside gameplay");
  g.parking.clear();g.cops.clear();g.mounted=-1;terrainOnly=oldTerrain;g.init();
  Music missing;
  check(!missing.loadTrack(Music::Country,"/nonexistent-race-and-chase-music.wav")&&
   !missing.available(Music::Country)&&missing.sample(Music::Country)==pair<int,int>{0,0},
   "missing regional music is reported and does not play another track");
  check(regionalMusic({9680,2720})==Music::City&&regionalMusic({3540,5980})==Music::Country&&
   regionalMusic({5000,15000})==Music::Swamp&&regionalMusic(parrotCoveCenter)==Music::Island&&
   regionalMusic({5000,11499})==Music::City&&regionalMusic({5000,11500})==Music::Swamp&&
   regionalMusic({5000,19749})==Music::Swamp&&regionalMusic({5000,19750})==Music::Island,
   "city, country town, swamp and islands select their own tracks");
  terrainOnly=true;
  check(regionalMusic(terrainWorld({3540,5980}))==Music::Country&&
   regionalMusic(terrainWorld({5000,15000}))==Music::Swamp&&
   regionalMusic(terrainWorld(parrotCoveCenter))==Music::Island,
   "regional music follows scaled terrain geography");
  worldWiped=true;
  check(regionalMusic(terrainWorld(parrotCoveCenter))==Music::City,
   "wiped maps do not inherit old region locations");
  worldWiped=false;terrainOnly=false;
  titleScreen(0,true,{20,20},true);
  auto coin=[&]{return std::count(buf.begin()+385*W,buf.begin()+420*W,gold);};
  check(coin()>300&&std::count(buf.begin(),buf.end(),pink)>1000,"title screen draws its neon artwork and INSERT COIN");
  titleScreen(.6,true,{20,20},true);
  check(coin()==0,"the coin message flashes");
  auto titlePixels=buf;
  titleScreen(0,true,{20,20},false);
  check(buf!=titlePixels,"title screen visibly reports unavailable title music");
 }
 {
  fs::path root=fs::temp_directory_path()/("rc9-radio-test-"+to_string(steady_clock::now().time_since_epoch().count()));
  auto makeTrack=[&](fs::path path,int channels,int rate,int16_t value){
   fs::create_directories(path.parent_path());
   drwav writer{};drwav_data_format format{drwav_container_riff,DR_WAVE_FORMAT_PCM,
    unsigned(channels),unsigned(rate),16};
   if(!drwav_init_file_write(&writer,path.string().c_str(),&format,nullptr))return false;
   vector<int16_t> samples(size_t(rate/10)*channels,value);
   bool ok=drwav_write_pcm_frames(&writer,rate/10,samples.data())==unsigned(rate/10);
   drwav_uninit(&writer);return ok;
  };
  check(makeTrack(root/"GTA Vice City"/"Emotion 98.3"/"02-song.wav",1,22050,2000)&&
   makeTrack(root/"GTA Vice City"/"Emotion 98.3"/"01-song.WAV",1,22050,6000)&&
   makeTrack(root/"GTA V"/"Flash FM"/"track.wav",2,44100,-6000),"radio fixtures are generated locally");
  ofstream(root/"GTA Vice City"/"Emotion 98.3"/"notes.txt")<<"Not audio";
  check(radio.scan(root)&&radio.stations.size()==2&&radio.stations[0].name=="GTA V/Flash FM",
   "nested collection folders become separate alphabetically sorted stations");
  int emotion=radio.find("GTA Vice City/Emotion 98.3");
  check(emotion>=0&&radio.stations[emotion].files[0].filename()=="01-song.WAV",
   "radio sorts tracks and recognizes uppercase extensions without treating text as audio");
  // The two tracks last 0.1 s each, so 0.15 s on air is halfway through the second.
  radio.onAir=chrono::steady_clock::now()-chrono::milliseconds(150);
  check(emotion>=0&&radio.start(size_t(emotion))&&radio.track==1&&radio.next.load()->samples.size()<8820,
   "tuning in joins the station's live broadcast instead of restarting it");
  radio.onAir=chrono::steady_clock::now()+chrono::hours(1);
  check(emotion>=0&&radio.start(size_t(emotion))&&radio.next.load()->samples.size()==8820&&
   radio.next.load()->samples[0]==radio.next.load()->samples[1],
   "radio converts mono 22050 Hz into bounded stereo 44100 Hz PCM");
  bool audible=false,looped=false,refilled=true;
  for(int i=0;i<15000;i++){auto sample=radio.sample();audible|=sample.first>0;
   if(i%100==0){looped|=radio.track==1;refilled&=radio.service();}}
  check(audible&&looped&&refilled,"radio plays and advances through its looping playlist");
  terrainOnly=true;g.init();g.view=0;g.radioStation="GTA Vice City/Emotion 98.3";
  check(g.radioName()=="Emotion 98.3","radio display uses only the station folder, not collection or track names");
  action(g,1073741903);
  check(!g.radioOn,"the radio cannot be tuned on foot");
  g.parking.push_back({ParkedCar,g.me().p,0});g.mounted=0;
  action(g,1073741903);
  check(g.radioOn&&g.radioStation=="GTA V/Flash FM"&&g.radioName()=="Flash FM","right arrow tunes the next station and wraps");
  action(g,1073741904);
  check(g.radioOn&&g.radioStation=="GTA Vice City/Emotion 98.3","left arrow tunes the previous station and wraps");
  g.s.time+=5;check(!g.radioBannerShowing(),"the station banner fades after a few seconds");
  action(g,1073741906);check(g.radioVolume==80&&g.radioBannerShowing(),"up arrow increases radio volume");
  for(int i=0;i<12;i++)action(g,1073741905);
  check(g.radioVolume==0,"down arrow lowers volume without going below zero");
  check(radio.sample()==pair<int,int>{0,0},"zero radio volume silences both channels");
  action(g,'r');check(!g.radioOn&&!radio.enabled,"R turns off radio independently");
  int on=0,off=0;unordered_set<string> heard;
  for(int i=0;i<100;i++){
   g.radioEntry=1;tuneEntryRadio(g);
   if(g.radioOn){on++;heard.insert(g.radioStation);}else off++;
  }
  check(on>70&&off>0&&off<30&&heard.size()==2,"stolen cars usually tune a random station, but sometimes have the radio off");
  g.hotrodStation="GTA V/Flash FM";g.hotrodRadioOn=true;g.radioEntry=2;tuneEntryRadio(g);
  check(g.radioOn&&g.radioStation=="GTA V/Flash FM","the hotrod restores its last station after other cars");
  g.saveDir=(root/"settings").string();g.radioVolume=40;g.radioOn=true;
  g.radioStation="GTA Vice City/Emotion 98.3";g.writeSettings();g.radioVolume=0;g.radioStation.clear();g.hotrodStation.clear();g.radioOn=false;g.readSettings();
  check(g.radioVolume==40&&g.radioOn&&g.radioName()=="Emotion 98.3"&&g.hotrodStation=="GTA V/Flash FM",
   "radio preferences and the hotrod's own station survive a restart");
  ofstream(root/"Broken"/"bad.mp3")<<"invalid mp3";
  check(radio.scan(root)&&!radio.start(size_t(radio.find("Broken")))&&!radio.error.empty(),
   "a station with corrupt audio is rejected with an explicit error");
  radio.enabled=false;radio.close();radio.next.store(nullptr);radio.playing.reset();radio.gain=0;radio.stations.clear();
  g.saveDir.clear();fs::remove_all(root);terrainOnly=false;g.init();
 }
 fill(buf.begin(),buf.end(),0x808080);
 filmGrade(0,0);U day=buf[0];
 fill(buf.begin(),buf.end(),0x808080);
 filmGrade(0,0);check(buf[0]==day,"film grade is deterministic");
 fill(buf.begin(),buf.end(),0x808080);
 filmGrade(1,0);check(((day>>16)&255)>((buf[0]>>16)&255)&&(day&255)<(buf[0]&255),"film grade cools at night");
 {
  g.camera=g.me().p;g.mouse.at=center+V{100,0};g.belt().weapon=Assault;
  origin(center-g.camera);fill(buf.begin(),buf.end(),0);
  carried(g,g.s.active);
  auto pixel=[](int x,int y){return buf[(H/2+y)*W+W/2+x];};
  U skin=g.s.active?0xbd6648:0xe7a576;
  check(pixel(4,2)==skin&&pixel(14,-3)==skin&&pixel(35,0)==0,"rifle held close with grip and support hands");
  g.me().car=3;g.belt().weapon=Pistol;fill(buf.begin(),buf.end(),0);
  carried(g,g.s.active);
  check(bike(g.car().type)&&pixel(8,2)==skin&&pixel(27,0)==0,"motorcycle sidearm stays in rider's hand");
  origin();g.init();
 }
 check(g.s.count>20&&g.s.count<=fleet,"vehicle capacity");
 check(keys.size()==size(chars),"font");
 for(int i=0;i<g.s.count;i++)check(g.space(g.s.cars[i].p,i,g.s.cars[i].a),
  "valid parked vehicle "+to_string(i)+" @ "+to_string(int(g.s.cars[i].p.x))+"/"+to_string(int(g.s.cars[i].p.y)));
 check(g.walk(g.me().p)&&g.walk(g.other().p),"spawn on pavement");
 check(!openAt({1280,730}),"building walls");
 check(land({3400,1400})&&land({9500,6000})&&land({6800,11480}),"continuous main island");
 check(mainIslandLand({11640,6240})&&mainIslandLand({1500,8000}),"main island terrain mask");
 check(!land({90,9000})&&!land({16620,9000}),"open water outside main island");
 check(mainIslandLand({14500,1000})&&!mainIslandLand({14500,11000}),
  "reference peninsula narrows toward its southern point");
 check(channelWater({6200,2150})&&!land({6200,2150})&&land({7000,2150}),
  "reference map has a navigable inland lake");
 check(mainlandStreet({7000,4160},90)&&mainlandStreet({11200,9000},90),
  "I-75 and I-95 are part of the traversable road plan");
 Atlas referenceAtlas(g);V mapStart=referenceAtlas.point({0,0}),mapEnd=referenceAtlas.point({double(MX),double(MY)});
 check(abs(mapStart.x-34)<1&&abs(mapStart.y-65)<1&&abs(mapEnd.x-634)<1&&abs(mapEnd.y-481)<1,
  "reference map overview fills the atlas with the full peninsula and Keys");
 check(mainlandBiome({1500,8000})==MangroveCoast&&mainlandBiome({5000,9000})==BlackwaterMarsh&&
  mainlandBiome({12000,5000})==PineFlatwoods&&mainlandBiome({14500,5000})==CoastalBeach,
  "south Florida mainland biomes");
 check(region({3540,5980})=="MANGROVE COVE"&&ruralTownAt({3000,6000})&&
  region({5000,14500})=="EVERGLADES"&&region(parrotCoveCenter)=="CAYO VISTA",
  "reference map has distinct Mangrove Cove, Everglades, and Cayo Vista regions");
 auto referenceZones=zones;auto referenceSpans=spans;auto referenceCuts=cuts;
 CountyBase previousBase=countyBase;
 bool classicLoaded=loadCounty(CountyBase::Classic);
 countyBase=CountyBase::Classic;
 bool classicNames=classicLoaded&&region({3540,5980})=="CYPRESS CROSSING"&&
  region({5000,14500})=="BLACKWATER SWAMP"&&region(parrotCoveCenter)=="PARROT COVE";
 countyBase=CountyBase::Reference;
 bool referenceLoaded=loadCounty(CountyBase::Reference);
 zones=move(referenceZones);spans=move(referenceSpans);cuts=move(referenceCuts);
 countyBase=previousBase;
 check(classicNames&&referenceLoaded&&worldName(CountyBase::Reference)!=worldName(CountyBase::Classic),
  "classic county remains selectable with an independent editor layer");
 {
  auto data=fs::temp_directory_path()/("pv-map-base-"+to_string(steady_clock::now().time_since_epoch().count()));
  fs::create_directories(data);
  const char* previousData=getenv("XDG_DATA_HOME");
  bool hadPreviousData=previousData!=nullptr;string previousDataPath=hadPreviousData?previousData:"";
  setenv("XDG_DATA_HOME",data.c_str(),1);
  Canvas referenceLayer,classicLayer;
  referenceLayer.path=worldName(CountyBase::Reference);
  classicLayer.path=worldName(CountyBase::Classic);
  bool madeLayers=referenceLayer.write({{Crate,{15100,9500},0,5}})&&
   classicLayer.write({{Bench,{15100,9500},0,5}});
  world={};g.startEdit();g.editKey('g');
  bool classicSelected=countyBase==CountyBase::Classic&&world.objects.size()==1&&world.objects[0].type==Bench;
  g.editKey('g');
  bool referenceSelected=countyBase==CountyBase::Reference&&world.objects.size()==1&&world.objects[0].type==Crate;
  check(madeLayers&&classicSelected&&referenceSelected,"editor switches bases without mixing saved edits");
  countyBase=CountyBase::Reference;loadCounty(countyBase);setup();world={};terrainImage={};roadPaths.clear();
  applyTerrain({});g.init();
  if(hadPreviousData)setenv("XDG_DATA_HOME",previousDataPath.c_str(),1);else unsetenv("XDG_DATA_HOME");
  fs::remove_all(data);
 }
 check(region({9680,2720})=="PEN CITY"&&penCityAt({9680,2720})&&
  penCity.w*penCity.h>=2*ruralTown.w*ruralTown.h,
  "dense city is distinct and at least twice the rural town footprint");
 check((V{9680,2720}-V{4140,6320}).len()>6000,
  "rural town and city are separated by a meaningful drive");
 int cityBlocks=0;
 for(auto &site:sites)if(penCity.covers({site.r.x+site.r.w/2.,site.r.y+site.r.h/2.}))cityBlocks++;
 check(cityBlocks>=35,"Pen City has a broad built-up street grid");
 bool roadsClear=true;
 for(auto &site:sites){
  auto [x,y,w,h]=site.r;
  if(!penCity.covers({x+w/2.,y+h/2.}))continue;
  for(int road=320;road<13000;road+=640)
   if((x<road+72&&x+w>road-72)||(y<road+72&&y+h>road-72))roadsClear=false;
 }
 check(roadsClear,"Pen City buildings stay off the carriageways");
 auto clearRoutes=[](const auto &streets){
  for(auto s:streets)for(int i=s.vertical?s.y:s.x;i<=s.end;i+=16){
   V p=s.vertical?V{double(s.x),double(i)}:V{double(i),double(s.y)};
   if(!openAt(p,s.radius()-4))return false;
  }
  return true;
 };
 check(clearRoutes(cityStreets),"city streets clear through to the airfield");
 check(clearRoutes(countryStreets),"country streets clear through to Pen City");
 auto pavedRoute=[](V from,V to){
  auto path=Game::findRoute(from,to);
  return !path.empty()&&all_of(path.begin(),path.end(),[](V p){
   return p.y>=shoreY?terrain(p).street>0:mainlandStreet(p,64);
  });
 };
 check(pavedRoute({3520,5440},{12480,4160}),"GPS follows Main Street to the airport without crossing fields");
 check(pavedRoute({1600,4160},{12480,4160})&&pavedRoute({11200,1600},{11200,10000}),
  "I-75 and I-95 connect across the playable mainland");
 check(pavedRoute({8640,4160},mile[0]),"Pen City connects to the coastal highway");
 check(pavedRoute(parrotCoveCenter,{5940,31040}),"island main street reaches the marina");
 check(baseSurface({2880,6500})==SurfaceDirt&&baseSurface({5440,6080})==SurfaceGrass&&
  baseSurface({9280,3200})==SurfaceGrass,"farm tracks and interrupted streets replace the uniform road grid");
 bool ruralVehicles=true;
 constexpr int ruralModels[]={3,16,15,6};
 for(int j=0;j<int(size(ruralCars));j++){
  bool found=false;
  for(int i=0;i<g.s.count;i++)if(samePlace(g.s.cars[i].p,ruralCars[j],1)&&
    g.s.motors.title[i].model==ruralModels[j])found=true;
  ruralVehicles&=found;
 }
 check(ruralVehicles,"rural work vehicles spawn");
 check(openAt({3150,960})&&openAt({5230,960}),"both bridges");
 check(g.nearest()==0,"start by own car");
 run(1.5);check(g.s.tow==1,"encounter begins");action(g,'e');check(g.me().car==0,"enter");
 action(g,'f');check(g.s.tow==2&&g.s.rider==0,"take passenger");
 run(5,{0,-1});cout<<"First drive: "<<g.me().p.x<<" / "<<g.me().p.y<<endl;
 check(g.s.tow==4&&g.me().money==320,"follow tow truck for reward");
 action(g,'e');check(g.me().car==0,"no exit while driving");
 run(1,{0,0,true});action(g,'e');check(g.me().car==-1,"brake and exit");
 V ray=g.me().p;action(g,9);check(g.s.active==1&&g.me().money==465&&g.other().p.x==ray.x,"switch identities");
 check(g.nearest()==1,"second vehicle");
 run(47);check(g.other().money==320,"no wages for stranded driver on bridge approach");action(g,9);
 check(g.me().money!=g.other().money,"separate wallets");
 g.init();run(28);check(g.other().money>=487&&g.other().p.x<6360,"Kit completes a shift while Ray is active");check(g.s.tow==3,"unattended resolution");
 action(g,'p');run(1);check(g.view==2&&g.s.time<28.1,"phone pauses");
 action(g,'1');check(g.me().job==0,"delivery issued");g.me().p=targets[0];run(.2);check(g.me().money==380&&g.me().job<0,"delivery pays once");
 g.me().p=targets[g.s.fare];action(g,'f');check(g.s.guest<0,"fare needs car");
 g.me().car=0;g.car().p=g.me().p;action(g,'f');check(g.s.guest==0,"pick up fare");
 if(g.destination()>=0){g.car().p=targets[g.destination()];run(.2);}
 check(g.s.guest==-1&&g.me().money==475,"fare pays");
 g.init();g.me().p=lanes;
 for(int i=1;i<=3;i++){action(g,'f');check(g.view==4,"bowling starts");run(.6);action(g,' ');check(g.me().outings==i,"one outing");action(g,' ');check(!g.view,"return from lane");}
 action(g,'p');action(g,'2');check(g.me().p.x>6000,"friend favor");
 g.init();g.me().p=g.s.cars[2].p;action(g,'e');check(g.file().pending.witness>=0||g.file().stars>0,"witnessed theft reported");
 run(1);check(g.file().busted<=0,"theft never leads to immediate booking");
 g.init();g.me().p=g.booth();run(7);action(g,'f');check(g.s.mystery==1,"payphone");g.me().p={1458,1134};action(g,'f');check(g.s.mystery==2&&g.me().money==420,"hidden envelope");
 g.init();action(g,9);run(28);
 check(g.other().money>240,"Ray completes a shift while Kit is active");
 g.init();action(g,'e');run(1,{1,-1});check(g.car().a!=0,"steer");
 g.init();run(2);action(g,'e');action(g,'f');action(g,9);
 auto tmp=fs::temp_directory_path()/("pv-"+to_string(steady_clock::now().time_since_epoch().count()));
 auto file=(tmp/"test.pv").string();check(save(g,file),"save game");
 Game copy;copy.init();check(loadSave(copy,file)&&copy.s.active==1&&copy.s.rider==0&&copy.s.tow==2,"reload with actor roles intact");
 check(save(g,file),"second save creates backup");
 ofstream(file,ios::binary|ios::trunc)<<"bad";check(!loadSave(copy,file),"reject damaged primary");check(loadSave(copy,file+".bak"),"recover valid backup");
 fs::remove(file);fs::remove(file+".bak");fs::remove(tmp);
 g.init();run(1.5);g.enter();g.takeDelivery();run(30,{0,-1});cout<<"Long drive: "<<g.me().p.x<<" / "<<g.me().p.y<<endl;
 check(g.me().p.x>5900,"cross to port by road");check(g.me().job==-1&&g.me().money==380,"delivery at actual curb");
 g.init();unsigned r=44;
 for(int j=0;j<300;j++){
  r=r*1664525+1013904223;
  if(j%19==0)action(g,9);
  if(j%23==0)action(g,'e');
  run(.38,{int(r%3)-1,int((r>>6)%3)-1,(r%5)==0});
  for(auto &h:g.s.h)check(openAt(h.p,6),"no escape from playable map");
 }
 // Exercise the same SDL mouse event layout as live gameplay.
 auto point=[&](int type,int button,V at){
  Event e{};e.type=type;e.scan=button;e.key=int(at.x);int y=int(at.y);memcpy(e.tail,&y,4);pointerEvent(g,e);
 };
 auto scroll=[&](int y,bool flipped=false){Event e{};e.type=0x403;e.key=y;e.tail[0]=flipped;pointerEvent(g,e);};
 g.init();g.s.count=1;g.me().car=0;g.car().p=g.me().p={3200,960};g.car().a=0;g.car().v=0;g.camera=g.me().p;
 point(0x401,3,center+V{0,220});
 for(int i=0;i<60;i++)g.drive(g.me(),{},step);
 check(g.car().v==0&&g.car().a==0,"right mouse does not drive or steer");
 point(0x402,3,center);
 for(int i=0;i<60;i++)g.drive(g.me(),{0,-1},step);
 check(g.car().v>0,"keyboard throttle drives the car");
 sandbox();
 for(int i=1;i<=Arms;i++){scroll(-1);check(g.belt().weapon==i%Arms,"cycle "+to_string(i));}
 scroll(1);check(g.belt().weapon==Baton,"reverse wrap");scroll(1,true);check(g.belt().weapon==Fists,"natural scroll");
 action(g,'q');point(0x401,1,wedge(Rifles));point(0x400,0,wedge(Autos));
 check(g.category==Rifles,"group stays selected while crossing wheel");
 point(0x401,1,{640,197});check(!g.view&&g.belt().weapon==Assault&&g.belt().shots==0,"click to equip without firing");
 auto east=[&](){return center+g.me().p-g.camera+V{200,0};};
 point(0x401,1,east());run(.35);check(g.belt().shots>=3&&g.s.fight.body[0].hp<145,"automatic fire into vehicle");
 action(g,27);int fired=g.belt().shots;scroll(-1);action(g,27);run(.3);
 check(g.belt().weapon==Assault&&g.belt().shots==fired&&!g.mouse.held,"pause releases trigger");
 action(g,'r');run(1.1);check(g.belt().rounds[Assault]==30&&g.belt().reserve[Assault]==90-fired,"reload accounting");
 point(0x401,1,east());action(g,9);check(!g.mouse.held&&g.belt().shots==0&&g.belt().weapon==Fists,"switch releases trigger and separates loadouts");
 action(g,9);check(g.belt().weapon==Assault&&g.belt().rounds[Assault]==29,"return to original inventory");
 check(save(g,file)&&loadSave(copy,file)&&copy.belt().rounds[Assault]==29&&copy.s.fight.body[0].hp==g.s.fight.body[0].hp,"combat persistence");
 fs::remove(file);fs::remove(tmp);
 g.init();g.equip(Pistol);point(0x401,1,east());
 check(g.tone==PistolTone,"firing a pistol requests the selected recording");run(.6);
 check(g.belt().shots==1,"semi automatic needs another press");
 point(0x401,3,east());check(g.belt().heavy&&g.belt().shots==1,"pistol bash");
 sandbox();g.equip(Double);point(0x401,3,east());check(g.belt().rounds[Double]==0,"both barrels");
 sandbox();g.equip(Sniper);point(0x401,3,east());check(g.zoom()>1&&g.belt().shots==0,"scope");action(g,'q');check(!g.mouse.zoom,"wheel resets scope");
 g.init();g.s.fight.people[1].p=g.me().p-V{25,0};V west=east()-V{400,0};
 point(0x401,1,west);check(g.s.fight.people[1].hp==43,"punch toward cursor");
 run(.35);g.s.fight.people[1].p=g.me().p-V{25,0};point(0x401,3,west);point(0x402,3,west);
 check(g.s.fight.people[1].hp==9,"tap to kick");
 point(0x401,3,west);run(.4);g.hurt(0,20);
 check(g.mouse.block&&g.belt().armour==45&&g.belt().hp==100,"hold block and absorb damage");
 point(0x402,3,west);check(!g.mouse.block,"stop blocking");
 g.hurt(0,200);run(2.8);check(g.belt().hp==100&&g.me().money==240-g.bag().loss&&g.bag().loss>0,"clinic return");
 g.init();g.me().p={960,960};g.s.fight.people[1].p={977,960};action(g,'f');
 check(g.s.fight.people[1].wait>0&&g.me().car<0,"F speaks to a pedestrian");
 g.me().p=storePos[0];g.equip(Pistol);action(g,'f');action(g,'1');
 check(g.belt().reserve[Pistol]==72&&g.me().money==225,"buy ammunition");
 sandbox();action(g,'e');g.equip(Bat);point(0x401,1,east());check(g.belt().swing==0,"no melee in car");
 g.equip(SMG);point(0x401,1,east());check(g.belt().shots==1&&g.s.fight.body[0].hp==145,"drive-by clears own vehicle");
 sandbox();g.equip(Remote);point(0x401,1,east());run(.6);
 check(g.s.fight.effects[0].kind==Remote&&g.s.fight.effects[0].ttl>0,"charge persists");
 action(g,'e');point(0x401,3,east());check(g.me().car>=0&&g.s.fight.body[0].hp<145,"right click triggers vehicle secondary action");
 for(int i=0;i<Arms;i++){
  sandbox();g.equip(i);point(0x401,1,east());point(0x402,1,east());run(1.2);
  check(g.belt().rounds[i]==max(0,gear[i].mag-1),"primary "+string(gear[i].name));
 }
 #include "region_tests.inc"
 #include "county_tests.inc"
 #include "exchange_tests.inc"
 #include "next_tests.inc"
 #include "street_tests.inc"
 #include "tale_tests.inc"
 {
  auto file=countyFile(CountyBase::Reference).parent_path()/"assets"/"reference-layout.bmp";
  bool loaded=readReferenceBmp(file.string(),imageMap);
  terrainOnly=true;setup();world={};terrainImage={};roadPaths.clear();applyTerrain({});
  V origin=imageMapOrigin();
  V sea=origin+V{20.5*imageScale,400.5*imageScale};
  V landPoint=origin+V{350.5*imageScale,450.5*imageScale};
  check(loaded&&imageMap.width==920&&imageMap.height==822&&prepareReferenceTemplate(),
   "reference layout generates an original editable map");
  check(!land(sea)&&land(landPoint)&&
   regionalMusic(origin+V{222,213}*imageScale)==Music::Country&&
   regionalMusic(origin+V{463,383}*imageScale)==Music::Swamp&&
   regionalMusic(origin+V{481,711}*imageScale)==Music::Island,
   "reference-based map uses its water and distinct music regions");
  g.init();g.startEdit();g.workingView();editorScene(g);
  int sx=425,sy=268;
  V sample=g.camera+(V{sx+.5,sy+.5}-center)*(1/g.editorScale());
  U expected=0;
  check(imageGroundPixel(sample,expected)&&buf[sy*W+sx]==expected,
   "editor draws the generated terrain");
  terrainImage.set(terrainKey(landPoint),WaterInk);
  U color=0;
  check(!imageBackground(landPoint,color)&&!land(landPoint),
   "painting water overrides the terrain and changes collision");
  terrainImage.set(terrainKey(landPoint),SandInk);
  check(!imageBackground(landPoint,color)&&land(landPoint)&&editorGround(landPoint)==inkColors[SandInk],
   "painting land overrides the generated terrain");
  auto layer=fs::temp_directory_path()/("pv-image-layer-"+to_string(steady_clock::now().time_since_epoch().count()));
  Canvas saved,reloaded;
  saved.path=layer.string();
  check(saved.write({})&&reloaded.read(layer.string(),false)&&
   reloaded.image.get(terrainKey(landPoint))==SandInk&&
   fs::path(worldName(CountyBase::Reference)).filename()=="terrain.large.world",
   "map edits save separately from earlier reference layers");
  fs::remove(layer);
  terrainImage.set(terrainKey(landPoint),NaturalInk);
  g.view=0;g.camera=landPoint;blankScene(g);
  int px=200,py=200;
  V playPixel=g.camera+V{double(px+4),double(py+4)}-center;
  check(imageGroundPixel(playPixel,expected)&&buf[py*W+px]==expected,
   "playtest renders the same generated terrain");
  worldWiped=true;
  check(!imageBackground(landPoint,color),"wiping the map hides the generated terrain");
  worldWiped=false;terrainImage={};applyTerrain({});
  auto templateFile=fs::temp_directory_path()/("pv-editable-map-"+to_string(steady_clock::now().time_since_epoch().count()));
  Canvas fresh;
  bool templateLoaded=readEditorWorld(fresh,templateFile.string());
  int city=0,country=0,island=0,trees=0;
  for(auto &a:fresh.objects){
   if(a.type!=TownBuilding){trees+=a.type==Palm||a.type==Pine||a.type==Bush;continue;}
   V p=(a.p-imageMapOrigin())*(1./imageScale);
   city+=p.x>=605&&p.x<788&&p.y<560;
   country+=p.x>=158&&p.x<291&&p.y>=162&&p.y<302;
   island+=p.x>=385&&p.x<557&&p.y>=678&&p.y<742;
  }
  check(templateLoaded&&fresh.roads.size()>30&&city>1000&&country>100&&island>100&&trees>1000,
   "fresh map has editable roads, town buildings and vegetation");
  bool largeCityBuilding=false;
  for(auto &[key,art]:buildingArt){
   V pos{double(key%terrainWidth()*32+16),double(key/terrainWidth()*32+16)};
   V map=(pos-imageMapOrigin())*(1./imageScale);
   if(map.x>=605&&map.x<788&&map.y<560&&art.w>=5&&art.h>=5){largeCityBuilding=true;break;}
  }
  check(largeCityBuilding,"new Pen City maps include large multi-tile buildings");
  bool airportsReady=true;
  for(const auto &site:airportSites){
   auto nearby=[&](int type,V at){
    V worldAt=imageMapOrigin()+at*imageScale;
    return any_of(fresh.objects.begin(),fresh.objects.end(),[&](const Prop &a){
     return a.type==type&&(a.p-worldAt).len()<600;
    });
   };
   airportsReady&=nearby(Helipad,site.helipad)&&nearby(ParkedHelicopter,site.helipad)&&
    nearby(ParkedPlane,site.plane)&&nearby(WarehouseLot,site.helipad);
  }
  check(airportsReady,"each new airport has an editable helipad, helicopter and plane");
  {
   string path=templateFile.string()+".aircraft";
   V p=imageMapOrigin()+V{700,300}*imageScale;
   p={floor(p.x/32)*32+16,floor(p.y/32)*32+16};
   vector<Prop> tools={{SpriteCar,p,2,118},{ParkedPlane,p+V{32,0},1,5},
    {ParkedHelicopter,p+V{64,0},3,5},{RunwayMarking,p+V{96,0},0,5}};
   Canvas loaded;
   check(world.write(tools,path)&&loaded.read(path,false)&&loaded.objects.size()==4&&
    loaded.objects[0].price==118&&loaded.objects[1].type==ParkedPlane&&
    loaded.objects[2].type==ParkedHelicopter&&loaded.objects[3].type==RunwayMarking,
    "vehicle models, aircraft and runway markings survive map export and import");
   fs::remove(path);
  }
  int sidewalkCount=0;bool sidewalkClear=true,buildingSetbacks=true;
  for(auto &a:fresh.objects){
   if(a.type==Sidewalk){
    sidewalkCount++;
    sidewalkClear&=!editedRoad(a.p)&&!editedBuilding(a.p)&&g.walk(a.p);
   }
   if(a.type==TownBuilding||(businessTool(a.type)&&a.type!=SafeHouse))
    for(V d:{V{32,0},V{-32,0},V{0,32},V{0,-32}})buildingSetbacks&=!editedRoad(a.p+d);
  }
  check(sidewalkCount>100&&sidewalkClear,"some town streets have walkable sidewalks clear of roads and buildings");
  check(buildingSetbacks,"new town buildings leave space beside the road");
  int stranded=0;
  {
   unordered_map<int,V> tiles;unordered_set<int> seen;
   for(auto &a:fresh.objects)if(a.type==TownBuilding)tiles[terrainKey(a.p)]=a.p;
   for(auto &[key,start]:tiles){
    if(!seen.insert(key).second)continue;
    bool fronts=false;vector<V> pending{start};
    while(!pending.empty()){
     V p=pending.back();pending.pop_back();
     for(V d:{V{32,0},V{-32,0},V{0,32},V{0,-32}}){
      fronts|=editedRoad(p+d*2);
      int next=terrainKey(p+d);
      if(tiles.count(next)&&seen.insert(next).second)pending.push_back(p+d);
     }
    }
    stranded+=!fronts;
   }
  }
  check(stranded==0,"every town building fronts a street or back road");
  int village=0,drowned=0;
  for(auto &a:fresh.objects){
   V p=(a.p-imageMapOrigin())*(1./imageScale);
   village+=a.type==TownBuilding&&p.x>=112&&p.x<158&&p.y>=200&&p.y<238;
  }
  // Highways, the Keys causeway and the two country roads bridge water;
  // town streets and back roads (from the seventh road on) never do.
  for(size_t i=6;i<fresh.roads.size();i++)
   for(V p:roadCurve(fresh.roads[i]))drowned+=!referenceLand(p);
  check(village>50&&fishingPiers.size()==3,"Mangrove Cove's fishing village reaches the cove");
  int wideBusinesses=0;
  vector<V> phones;
  bool crowded=false;
  unordered_set<int> commercialCells;
  for(auto &a:fresh.objects){
   if(a.type==PhoneBooth){
    for(V other:phones)crowded|=(a.p-other).len()<phoneSpacing;
    phones.push_back(a.p);
   }
   if(businessTool(a.type))commercialCells.insert(terrainKey(a.p));
  }
  for(auto &a:fresh.objects)if(businessTool(a.type)&&a.type!=SafeHouse)
   wideBusinesses+=commercialCells.count(terrainKey(a.p+V{32,0}))&&
    commercialCells.count(terrainKey(a.p+V{0,32}))&&commercialCells.count(terrainKey(a.p+V{32,32}));
  cout<<"public phones "<<phones.size()<<'\n';
  check(phones.size()>=3&&!crowded&&wideBusinesses>20,"public phones are spread out and businesses span multiple rows");
  check(drowned==0,"no town street runs into the water");
  {
   int labels=0;
   for(auto &a:fresh.objects)if(a.type==TownBuilding){
    V p=(a.p-imageMapOrigin())*(1./imageScale);
    for(auto [l,t,r,b]:referenceLabels)labels+=p.x>=l&&p.x<=r&&p.y>=t&&p.y<=b;
   }
   check(labels>20,"ground under the map's names is built on");
   bool tracks=true;
   for(int t=0;t<trackCount;t++)tracks&=g.trackReady(t);
   check(tracks,"the figure-8, oval, drag strip and mud run are all laid");
  }
  world=move(fresh);g.init();g.startEdit();g.workingView();g.editVisible=15;
  editorScene(g);
  V labelPoint=imageMapOrigin()+V{725,302}*imageScale;
  V screen=(labelPoint-g.camera)*g.editorScale()+center;
  sx=int(screen.x);sy=int(screen.y);
  int labelPixels=0;
  for(int y=sy-4;y<=sy+4;y++)for(int x=sx-24;x<=sx+24;x++)labelPixels+=buf[y*W+x]==white;
  check(labelPixels>10,"original map labels are drawn over the roads");
  V highway=imageMapOrigin()+V{320,194}*imageScale;
  bool roadBefore=editedRoad(highway);
  U sourceRoad=0,underRoad=0;
  check(imageMapPixel(highway,sourceRoad)&&imageGroundPixel(highway,underRoad)&&sourceRoad!=underRoad,
   "generated ground beneath reconstructed roads is not copied artwork");
  size_t roadCount=roadPaths.size();
  g.brush=RoadTwo;g.editMode=EditSelect;g.camera=roadPaths[0].nodes[2];g.editZoom=0;g.mouse.at=center;
  g.paint(false);
  check(g.roadSelected==0,"a reconstructed road can be selected in the editor");
  g.editKey('x');
  check(roadBefore&&roadPaths.size()==roadCount-1&&!editedRoad(highway),
   "the reconstructed interstate can be removed as an editable road");
  g.editKey('u');
  check(roadPaths.size()==roadCount&&editedRoad(highway),"undo restores the reconstructed interstate");
  size_t buildings=g.draft.size();V firstBuilding=g.draft[0].p;
  g.brush=LandPaint;g.editMode=EditSelect;g.camera=firstBuilding;g.mouse.at=center;g.paint(false);
  check(g.selected>=0&&samePlace(g.draft[g.selected].p,firstBuilding,.01),
   "a reconstructed building can be selected in the editor");
  g.editKey('x');
  check(g.draft.size()==buildings-1&&!editedBuilding(firstBuilding),
   "a reconstructed building cell can be removed");
  check(g.saveDraft(false),"edited reconstruction saves");
  Canvas savedTemplate;
  check(readEditorWorld(savedTemplate,templateFile.string())&&savedTemplate.objects.size()==buildings-1&&
   savedTemplate.roads.size()==roadCount,"reopening a saved draft does not regenerate deleted buildings");
  auto tree=find_if(g.draft.begin(),g.draft.end(),[](const Prop &a){
   return a.type==Palm||a.type==Pine||a.type==Bush;
  });
  check(tree!=g.draft.end(),"reconstructed vegetation is available for editing");
  if(tree!=g.draft.end()){
   V treePoint=tree->p;size_t before=g.draft.size();
   g.camera=treePoint;g.mouse.at=center;g.paint(false);
   check(g.selected>=0&&samePlace(g.draft[g.selected].p,treePoint,.01),
    "reconstructed vegetation can be selected");
   g.editKey('x');
   check(g.draft.size()==before-1,"reconstructed vegetation can be removed");
   g.editKey('u');
   check(g.draft.size()==before,"undo restores reconstructed vegetation");
  }
  g.startSet=false;g.playDraft();
  V at=(g.me().p-imageMapOrigin())*(1./imageScale);
  check(g.mounted>=0&&g.kitWith&&g.parking[g.mounted].color==Game::camaroBlue&&
   editedRoad(g.me().p)&&at.x>550&&at.x<660&&abs(at.y-213)<16&&region({3540,5980})=="MANGROVE COVE",
   "playtest opens with Kit in the blue Camaro on the highway out of Pen City");
  check(g.chapter==Game::Chase&&abs(remainder(g.me().a-PI,2*PI))<.3&&g.cops.size()==2&&g.policeHelicopters.size()==1,
   "the opening is a police chase toward Mangrove Cove");
  {
   auto plane=find_if(g.parking.begin(),g.parking.end(),[](const auto &v){return v.type==ParkedPlane;});
   bool flew=false;
   if(plane!=g.parking.end()){
    int id=int(plane-g.parking.begin()),oldMounted=g.mounted,oldChapter=g.chapter,oldRadio=g.radioEntry;
    V oldPosition=g.me().p;double oldAngle=g.me().a;
    bool oldDriving=g.kitDriving,oldKit=g.kitWith,oldCamera=g.streetCameraPending;
    auto oldPlane=g.parking[id];
    g.mounted=-1;g.chapter=Game::NoStory;g.kitDriving=g.kitWith=false;
    g.me().p=oldPlane.p+V{0,32};g.mountStreetVehicle();
    if(g.mounted==id){V before=g.me().p;g.streetDrive({0,-1},1);flew=(g.me().p-before).len()>100;}
    g.parking[id]=oldPlane;g.mounted=oldMounted;g.chapter=oldChapter;g.radioEntry=oldRadio;
    g.me().p=oldPosition;g.me().a=oldAngle;g.kitDriving=oldDriving;g.kitWith=oldKit;g.streetCameraPending=oldCamera;
   }
   check(flew,"a placed small plane can be boarded and flown");
  }
  {
   auto savedCops=g.cops;
   auto &cop=g.cops[0];V start=cop.p;
   g.chaseCruiser(cop,cop.p+dir(cop.angle)*500,1/60.);
   check(cop.speed>0&&cop.speed<=200./60.+.001,"chasing cruisers accelerate gradually");
   double before=cop.angle;
   g.chaseCruiser(cop,cop.p+dir(cop.angle+PI/2)*500,1/60.);
   check(abs(remainder(cop.angle-before,2*PI))<=1.6/60.+1e-6,
    "chasing cruisers turn gradually when their target changes direction");
   for(int i=0;i<60;i++)g.chaseCruiser(cop,cop.p+dir(cop.angle)*500,1/60.);
   check((cop.p-start).len()>50,"chasing cruisers move forward as they accelerate");
   g.cops=savedCops;
  }
  check(count_if(g.parking.begin(),g.parking.end(),[](const auto &car){return car.barricade&&car.police;})==3,
   "the roadblock uses real collision vehicles across every highway lane");
  V start=g.me().p;double road=0;
  check(roadAngleAt(start,g.me().a,road)&&abs(remainder(g.streetCameraAngle-road,PI))<1e-6&&g.arrowFrom==g.s.time,
   "the chase opens with a level road and a direction arrow");
  {
   g.traffic.clear();g.cops.clear();
   const int car=g.mounted;const double heading=g.parking[car].angle;
   g.parking.push_back({ParkedCar,start+dir(heading)*110.,heading});
   g.parking[car].speed=200;
   for(int i=0;i<60;i++)g.streetDrive({0,-1},1/60.);
   check((g.parking[car].p-g.parking.back().p).len()>60,"a car cannot drive through another car");
   g.parking.pop_back();g.parking[car].speed=0;g.parking[car].p=g.me().p=start;
   // Ray's shots all miss while Kit drives, then she takes the gun.
   g.cops.push_back({start+dir(heading)*-200.,heading});
   check(g.kitDriving&&g.prologueAmmo==gear[Pistol].mag,"the chase starts with one pistol magazine");
   g.swapAt=g.s.time;g.storyTick(1/60.);
   check(!g.kitDriving&&g.prologueAmmo==gear[Pistol].mag,
    "Kit receives the full magazine when Ray does not shoot");
   g.kitDriving=true;g.swapAt=g.s.time+9;g.prologueAmmo=1;g.s.time+=.4;g.shoot(g.cops[0].p);
   g.storyTick(1/60.);
   check(!g.kitDriving&&g.prologueAmmo==0,"an exhausted magazine hands over the wheel without reloading");
   g.kitDriving=true;g.swapAt=g.s.time+9;g.prologueAmmo=gear[Pistol].mag;g.rayShots=0;
   for(int i=0;i<6;i++){
    g.s.time+=.4;g.shoot(g.cops[0].p);
    if(!i)check(g.tone==PistolTone,"the opening handgun uses the selected recording");
   }
   g.storyTick(1/60.);
   check(g.cops[0].hp==8&&g.kitDriving&&g.prologueAmmo==gear[Pistol].mag-6,
    "Ray's optional missed shots use the shared magazine without forcing an early handoff");
   g.s.time=g.swapAt+.01;g.storyTick(1/60.);
   check(!g.kitDriving&&g.prologueAmmo==gear[Pistol].mag-6,"Kit takes the remaining rounds when Ray takes the wheel");
   g.s.time+=1;g.shots.clear();g.shoot(g.cops[0].p);
   check(g.shots.empty(),"Ray drives without a gun");
   for(int i=0;i<2;i++){
    g.s.time+=4.1;g.kitShoot();
    if(!i)check(g.tone==PistolTone,"Kit's handgun uses the selected recording");
   }
   check(g.cops[0].hp==7&&g.prologueAmmo==gear[Pistol].mag-8&&g.kitReady>=g.s.time+2.2,
    "Kit shoots sporadically using only the remaining rounds");
   int remaining=g.prologueAmmo;g.prologueAmmo=0;g.s.time+=5;size_t shots=g.shots.size();g.kitShoot();
   check(g.shots.size()==shots&&g.prologueAmmo==0,"Kit cannot fire or reload an empty magazine");
   g.prologueAmmo=remaining;
   {
    V kept=g.parking[car].p;
    g.parking[car].p=start;g.parking[car].angle=heading;g.parking[car].speed=200;
    V off=start;
    for(int i=0;i<120;i++){g.parking[car].angle=heading+PI/2;g.parking[car].speed=200;g.streetDrive({0,-1},1/60.);off=g.parking[car].p;}
    check(editedRoad(off),"the opening chase cannot leave the road");
    g.parking[car].p=kept;g.parking[car].angle=heading;g.parking[car].speed=g.parking[car].lateral=0;g.me().p=kept;
   }
   g.chapter=Game::NoStory;g.s.time+=1;g.shots.clear();
   Event click{};click.type=0x401;click.scan=1;click.key=700;int y=200;memcpy(click.tail,&y,4);
   pointerEvent(g,click);
   const bool fired=g.mouse.held&&!g.shots.empty();
   click.type=0x402;pointerEvent(g,click);
   check(fired&&!g.mouse.held,"clicking fires from the car and releasing stops");
   g.chapter=Game::Chase;
  }
  g.me().p=g.parking[g.mounted].p=start+V{1200,0};g.storyTick(1/60.);
  check(g.chapter==Game::Chase&&(g.me().p-start).len()<1&&g.rewindUntil>g.s.time,"the wrong way rewinds to the start");
  for(int i=0;i<60*10&&g.arrestedUntil==0;i++){g.s.time+=1/60.;g.storyTick(1/60.);}
  check(g.arrestedUntil>g.s.time&&g.mounted<0,"staying in the stopped Camaro results in officers pulling the player out and arresting them");
  g.s.time=g.arrestedUntil+.1;g.storyTick(1/60.);
  check(g.chapter==Game::Chase&&g.mounted>=0&&(g.me().p-start).len()<1&&
   g.prologueAmmo==gear[Pistol].mag&&g.info.find("ESCAPE THE COPS")!=string::npos,
   "the BUSTED sequence flashes back to the Camaro with a renewed escape objective");
  g.me().p=g.parking[g.mounted].p=g.roadblockAt+V{700,0};g.storyTick(1/60.);
  g.cops.clear();V earlyCar=g.me().p;g.parking[g.mounted].speed=0;g.mountStreetVehicle();
  V earlyExit=g.me().p;g.storyTick(1/60.);
  check(g.chapter==Game::Swamp&&!g.lateEscape&&g.mounted<0&&earlyExit.y>earlyCar.y&&
   (earlyExit-earlyCar).len()<=48.01&&g.walk(earlyExit)&&g.walk(g.kitAt),
   "bailing early places Ray and Kit safely to the south without the late pursuit penalty");
  g.beginRidePreview();
  g.parking[g.mounted].cargo.push_back({Snub,3,7,2,1});
  g.me().p=g.parking[g.mounted].p=g.roadblockAt+V{700,0};g.storyTick(1/60.);
  check(g.chapter==Game::Roadblock&&g.arrowDown,"a roadblock stops the run part way");
  g.me().p=g.parking[g.mounted].p=g.spikeAt+V{40,0};g.storyTick(1/60.);
  g.me().p=g.parking[g.mounted].p=g.spikeAt-V{40,0};g.parking[g.mounted].speed=220;g.storyTick(1/60.);
  V stopped=g.me().p;g.driveTick({0,-1},1/60.);
  check(g.parking[g.mounted].flat&&g.parking[g.mounted].speed==0&&(g.me().p-stopped).len()<.01,
   "crossing the spike strip stops the Camaro even between updates");
  int west=0,east=0;
  for(auto &car:g.traffic)if(car.roadblockQueue)(car.way<0?west:east)++;
  check(west>=3&&east>=3,"the roadblock creates civilian queues on both approaches");
  for(int i=0;i<60*4;i++)g.trafficTick(1/60.);
  check(all_of(g.traffic.begin(),g.traffic.end(),[&](const auto &car){
   return !car.roadblockQueue||(car.way<0?car.p.x>g.roadblockAt.x+50:car.p.x<g.roadblockAt.x-50);
  }),"queued cars stop behind the roadblock instead of ghosting through");
  {
   auto traffic=g.traffic;auto people=g.people;auto parking=g.parking;
   int ride=g.mounted;unsigned rng=g.cityRng;V at=g.me().p;bool kit=g.kitWith;
   auto jammed=g.traffic[0];jammed.roadblockQueue=false;jammed.v=0;jammed.stuck=30;jammed.want=1;
   g.traffic={jammed};g.people.clear();g.trafficTick(1/60.);
   check(g.traffic.empty(),"a hopelessly jammed driver leaves instead of driving through cars");
   g.mounted=-1;g.kitWith=true;g.traffic={jammed};g.me().p=jammed.p;g.cityRng=0;
   while(true){unsigned seed=g.cityRng;if(g.cityRoll()<.35){g.cityRng=seed;break;}}
   jammed.model=cityModelOffset+3;g.traffic[0].model=jammed.model;g.traffic[0].type=ParkedPickup;
   check(g.takeTrafficCar()&&g.people.size()==2&&g.traffic.empty()&&g.info=="KIT PULLS OUT THE PASSENGER"&&
    g.parking[g.mounted].model==cityModelOffset+3&&g.parking[g.mounted].type==ParkedPickup,
    "carjacking drags the driver out and Kit drags out the passenger");
   g.mounted=-1;g.cashDrops.clear();
   auto &victim=g.people[0];victim.weapon=Knife;V where=victim.p;size_t weapons=g.groundWeapons.size();
   g.injurePerson(victim);
   check(g.cashDrops.size()==1&&g.groundWeapons.size()==weapons+1,"a knocked down person drops cash and their weapon");
   int cash=g.me().money,amount=g.cashDrops[0].amount;g.me().p=where+V{16,14};g.cashTick();
   check(g.me().money==cash+amount&&g.cashDrops.empty(),"walking over dropped cash picks it up");
   g.me().money=cash;g.casualties.clear();g.groundWeapons.resize(weapons);
   V kitAt=g.kitAt;double down=g.kitDownUntil;
   auto crosses=g.roadCrosses;
   g.traffic.clear();g.parking.clear();g.people.clear();g.roadCrosses.clear();
   g.me().p=where+V{100,0};g.kitAt=where+V{100,80};g.kitDownUntil=0;
   jammed.color=0;
   double impatient=g.roomAhead(where,{1,0},&jammed);
   jammed.color=1;
   check(impatient>1000&&g.roomAhead(where,{1,0},&jammed)<100,
    "some drivers yield to Ray in the street but others keep driving");
   g.hitKit(where,where+V{200,0},0,180);
   check(g.kitDownUntil==0,"a car passing beside Kit does not knock her down");
   g.kitAt=where+V{100,0};
   g.hitKit(where,where+V{200,0},0,180);
   V fallen=g.kitAt;g.kitTick(1);
   check(g.kitDownUntil>g.s.time&&(g.kitAt-fallen).len()==0,
    "a car crossing Kit knocks her down and pauses following");
   g.kitDownUntil=g.s.time-.1;g.me().p=where+V{200,0};g.kitTick(.1);
   check((g.kitAt-fallen).len()>0,"Kit resumes following after recovering from an impact");
   double health=g.health,rayDown=g.rayDownUntil;int heroCar=g.me().car,pending=g.rayHospitalPending;
   auto cops=g.cops;g.cops.clear();g.kitWith=false;g.me().car=-1;g.rayDownUntil=0;
   jammed.color=0;jammed.roadblockQueue=false;jammed.way=1;
   jammed.s=g.lines[jammed.road].length()*.5;jammed.v=150;jammed.want=180;jammed.stuck=0;
   V heading;jammed.p=g.lanePoint(jammed,&heading);jammed.angle=atan2(heading.y,heading.x);
   g.me().p=jammed.p+heading*40;g.traffic={jammed};
   g.trafficTick(1/60.);
   check(g.health<health&&g.rayDownUntil>g.s.time&&g.traffic[0].v<75,
    "a moving traffic car hits Ray, knocks him down and slows on impact");
   double afterHit=g.health;V prone=g.me().p;
   g.hitRay(jammed.p,jammed.p+heading*100,jammed.angle,150);
   check(g.health==afterHit,"a single impact cannot repeatedly damage Ray while he is down");
   int speed=g.simulationSpeed;g.simulationSpeed=0;g.blankUpdate({1,0},1/60.);g.simulationSpeed=speed;
   check((g.me().p-prone).len()<.01,"Ray cannot walk while knocked down");
   g.rayDownUntil=g.s.time-.1;g.me().p=jammed.p+heading*40+heading.left()*80;
   g.hitRay(jammed.p,jammed.p+heading*100,jammed.angle,150);
   check(g.health==afterHit&&g.rayDownUntil<g.s.time,"cars missing Ray do not cause damage");
   g.mounted=0;g.me().p=jammed.p+heading*40;
   g.hitRay(jammed.p,jammed.p+heading*100,jammed.angle,150);
   check(g.health==afterHit,"Ray is not treated as a pedestrian while inside a vehicle");
   g.mounted=-1;g.health=health;g.rayDownUntil=rayDown;g.rayHospitalPending=pending;g.me().car=heroCar;g.cops=cops;
   g.kitAt=kitAt;g.kitDownUntil=down;
   g.roadCrosses=crosses;
   g.traffic=traffic;g.people=people;g.parking=parking;g.mounted=ride;g.cityRng=rng;g.me().p=at;g.kitWith=kit;
  }
  V lateCar=g.me().p;g.mountStreetVehicle();V lateExit=g.me().p;g.storyTick(1/60.);
  check(g.chapter==Game::Swamp&&g.lateEscape&&g.mounted<0&&g.walk(g.swampAt)&&
   (lateExit-lateCar).len()<=48.01&&g.info.find("FORGET THE MONEY")!=string::npos,
   "bailing from the spiked Camaro starts the harder swamp escape without teleporting");
  check(storySwamp(g.swampAt)&&!storySwamp(g.coveAt),"swamp scenery is limited to the hideout area");
  check(count_if(g.parking.begin(),g.parking.end(),[](const auto &car){return car.police&&!car.barricade;})>=2,
   "pursuing cruisers remain parked when their officers chase on foot");
  g.camera=g.me().p;draw(g);
  int gpsText=0;
  for(int y=479;y<510;y++)for(int x=20;x<204;x++)gpsText+=buf[y*W+x]==gold;
  check(buf[320*W+12]==mint&&gpsText>30&&g.gpsTask()=="HIDE IN THE SWAMP"&&
   (g.gpsTarget()-g.swampAt).len()<1,"the minimap contains the current objective and GPS target");
  Event gpsClick{};gpsClick.type=0x401;gpsClick.scan=1;gpsClick.key=40;int gpsY=360;memcpy(gpsClick.tail,&gpsY,4);
  pointerEvent(g,gpsClick);
  check(g.view==3&&!g.mouse.held,"clicking the minimap opens the full GPS map instead of shooting");
  g.view=0;
  g.cops.clear();g.me().p=g.swampAt;g.storyTick(3);g.storyTick(4);
  check(g.chapter==Game::HeadHome&&none_of(g.parking.begin(),g.parking.end(),
   [](const auto &v){return v.color==Game::camaroBlue;}),"hiding loses the cops and the Camaro is towed");
  check(g.towed.size()==1&&g.towed[0].cargo.size()==1&&g.towed[0].cargo[0].finish==2,
   "the Camaro's stored custom weapon survives the opening impound");
  g.me().money=1000;g.belt().weapon=Pistol;
  check(g.commissionGun(0)&&g.commissionGun(4)&&g.gunFinish[Pistol]==1&&g.gunPart[Pistol]==2,
   "gunsmith work uses ordinary cash without an edition or chapter gate");
  auto buggy=find_if(g.parking.begin(),g.parking.end(),[](const auto &v){return v.type==SwampBuggy;});
  auto airboat=find_if(g.parking.begin(),g.parking.end(),[](const auto &v){return v.type==Airboat;});
  check(buggy!=g.parking.end()&&(buggy->p-g.swampAt).len()<300&&openAt(buggy->p),
   "the swamp escape supplies an accessible buggy");
  check(airboat!=g.parking.end()&&!referenceLand(airboat->p)&&g.walk(airboat->p+dir(airboat->angle)*32),
   "a southern airboat can be boarded from dry shore");
  if(airboat!=g.parking.end()){
   g.me().p=airboat->p+dir(airboat->angle)*32;g.mountStreetVehicle();
   check(g.mounted>=0&&g.parking[g.mounted].type==Airboat,"the player can board the airboat from shore");
   if(g.mounted>=0){
    V before=g.me().p;g.parking[g.mounted].angle+=PI;g.streetDrive({0,-1},1);
    check((g.me().p-before).len()>50,"the airboat drives over water");
    g.parking[g.mounted].speed=0;g.mounted=-1;
   }
  }
  g.me().p=g.coveAt;g.storyTick(1/60.);
  check(g.chapter==Game::HeadHome&&g.cops.empty(),"arriving at the safe house does not end the prologue or bring cops");
  {
   auto reports=g.reports;g.reports.clear();
   Game::Report report{};report.witness=99999;report.due=g.s.time;report.scene=g.coveAt;report.crew=false;
   g.reports.push_back(report);g.reportTick(0);
   check(g.cops.empty()&&g.streetStars==0,"a delayed police report cannot send cops to the prologue safe house");
   g.reports=reports;
  }
  check(none_of(g.parking.begin(),g.parking.end(),[&](const auto &v){
   return v.police&&!v.barricade&&(v.p-g.coveAt).len()<600;
  }),"the starter police cruiser is not parked at the safe house");
  g.mounted=0;
  check(!g.enterPrologueHome()&&g.chapter==Game::HeadHome,"Ray must get out before entering the safe house");
  g.mounted=-1;
  auto homeBuggy=find_if(g.parking.begin(),g.parking.end(),[](const auto &v){return v.type==SwampBuggy;});
  check(homeBuggy!=g.parking.end(),"the swamp buggy is available for the safe house");
  if(homeBuggy!=g.parking.end()){homeBuggy->p=g.coveAt+V{80,0};homeBuggy->mine=true;}
  action(g,'f');draw(g);
  check(g.view==17&&g.chapter==Game::HeadHome,"entering the safe house begins the conversation indoors");
  action(g,27);
  check(g.view==17&&g.chapter==Game::HeadHome,"the mandatory conversation cannot be skipped");
  action(g,13);action(g,13);
  check(g.view==17&&g.chapter==Game::HeadHome,"free roam waits until the friend offers Ray a place to stay");
  action(g,13);action(g,13);action(g,13);
  check(g.view==0&&g.chapter==Game::Impound&&!g.gpsActive(),"the conversation opens free roam without requiring impound recovery");
  homeBuggy=find_if(g.parking.begin(),g.parking.end(),[](const auto &v){return v.type==SwampBuggy;});
  check(homeBuggy!=g.parking.end()&&homeBuggy->plate>=100000&&homeBuggy->color==0x8e4249,
   "Ray's friend repaints and replates the buggy");
  int completed=0;
  for(int attempt=0;attempt<2;attempt++){
   g.me().p=g.coveAt;g.mounted=-1;g.toggleJob();
   auto target=find_if(g.parking.begin(),g.parking.end(),[](const auto &v){return v.chopTarget;});
   if(g.job.kind!=Game::ChopJob||target==g.parking.end())break;
   int previous=g.me().money;g.mounted=int(target-g.parking.begin());g.jobTick(0);
   if(g.job.stage!=1)break;
   g.parking[g.mounted].p=g.coveAt;g.parking[g.mounted].speed=0;g.jobTick(0);
   if(g.job.kind==Game::NoJob&&g.me().money>previous)completed++;
  }
  check(completed==2,"the chop shop repeatedly offers a target and pays on vehicle delivery");
  auto parkingBeforeChopChecks=g.parking;
  g.me().p=g.coveAt;g.mounted=-1;g.toggleJob();
  auto target=find_if(g.parking.begin(),g.parking.end(),[](const auto &v){return v.chopTarget;});
  check(g.job.kind==Game::ChopJob&&target!=g.parking.end(),"another chop shop request can be started");
  if(target!=g.parking.end()){
   g.parking.push_back({ParkedCar,g.coveAt,0});g.mounted=int(g.parking.size())-1;g.jobTick(0);
   check(g.job.kind==Game::ChopJob&&g.job.stage==0,"a different vehicle cannot complete the chop shop request");
   g.mounted=-1;g.toggleJob();
   check(g.job.kind==Game::NoJob&&none_of(g.parking.begin(),g.parking.end(),[](const auto &v){return v.chopTarget;}),
    "cancelling the request clears its target");
  }
  g.toggleJob();target=find_if(g.parking.begin(),g.parking.end(),[](const auto &v){return v.chopTarget;});
  if(target!=g.parking.end())target->hp=0;
  g.jobTick(0);
  check(g.job.kind==Game::NoJob&&g.info.find("TARGET LOST")!=string::npos,"a destroyed target ends the chop shop request");
  g.parking=move(parkingBeforeChopChecks);
  g.health=40;
  check(g.safeHouse()&&g.view==1&&g.health==100,"Ray's safe house provides rest and a save menu");
  g.menuRow=5;g.chooseMenu();
  check(g.view==7&&g.storageMode==2&&g.storeWeapon(Pistol),"the safe house offers a physical weapon locker");
  check(!g.carrying(Pistol)&&g.weaponLockers[0].size()==1&&g.weaponLockers[0][0].finish==1,
   "storing a gun frees a carried slot and preserves gunsmith work");
  g.view=0;
  g.me().p=g.impoundAt;g.me().money=200;
  check(g.claimTowed()&&g.me().money==50&&g.parking.back().color==Game::camaroBlue&&g.chapter==Game::StoryDone,
   "the Camaro can be bought back from impound");
  check(g.parking.back().cargo.size()==1&&g.parking.back().cargo[0].part==1&&g.weaponLockers[0].size()==1,
   "reclaiming the Camaro returns its cargo without removing safe-house weapons");
  // Wrecks are collected, saved games come back, and unclaimed cars are crushed.
  g.chapter=Game::NoStory;g.cops.clear();g.traffic.clear();
  g.me().p=g.coveAt;g.parking.back().hp=0;
  for(int i=0;i<60*120&&g.towed.empty();i++)g.towTick(1/60.);
  check(g.towed.size()==1&&g.towed[0].mine&&!g.tow.active,"a wrecked car is towed to a yard");
  g.saveDir=(fs::temp_directory_path()/("rc9-save-test-"+to_string(steady_clock::now().time_since_epoch().count()))).string();
  g.worldClock=3600;g.me().money=77;
  g.groundWeapons.push_back({g.me().p,Knife});
  g.bag().owned|=bit(Snub);g.bag().carried|=bit(Snub);g.belt().weapon=Snub;g.belt().rounds[Snub]=2;
  Game::Report walking{-1,-1,{},g.me().p};walking.mobile=false;walking.caller=g.me().p;
  walking.phone=g.me().p+V{32,0};walking.path={walking.phone};g.reports.push_back(walking);
  g.addCasualty(g.me().p+V{64,0},0,false,true);
  g.radioOn=true;g.radioVolume=30;g.radioStation="GTA Vice City/Emotion 98.3";
  g.towed.push_back({0,ParkedPickup,0xb69b77,true,g.worldClock+100,{},123456,cityModelOffset+3});
  check(g.writeSave(1),"the game can be saved to a slot");
  g.me().money=0;g.towed.clear();g.worldClock=0;
  check(g.readSave(1)&&g.me().money==77&&g.towed.size()==2&&g.worldClock==3600,"loading restores the saved game");
  check(g.towed.back().type==ParkedPickup&&g.towed.back().model==cityModelOffset+3&&g.towed.back().plate==123456,
   "impound preserves new vehicle designs and plates through saving");
  g.towed.pop_back();
  check(g.groundWeapons.size()==1&&g.groundWeapons[0].weapon==Knife&&g.belt().weapon==Snub&&g.belt().rounds[Snub]==2&&
   g.reports.size()==1&&g.reports[0].due<0&&g.reports[0].path.size()==1,
   "saves preserve dropped weapons, ammunition and witnesses walking to a phone");
  check(g.weaponLockers[0].size()==1&&g.weaponLockers[0][0].finish==1&&g.weaponLockers[0][0].part==2&&
   g.towed[0].cargo.size()==1&&g.towed[0].cargo[0].finish==2,"saves retain customized locker and impounded vehicle weapons");
  check(g.casualties.size()==1&&g.casualties[0].police,"uncollected bodies survive saving and loading");
  check(g.radioOn&&g.radioVolume==30&&g.radioName()=="Emotion 98.3","saved games retain radio preferences");
  g.casualties.clear();
  g.reports.clear();g.groundWeapons.clear();
  g.chapter=Game::Chase;
  check(!g.writeSave(2),"saving is blocked during a chase");
  g.chapter=Game::NoStory;g.worldClock=g.towed[0].due;g.towTick(1/60.);
  check(g.towed.empty(),"an unclaimed car is crushed after a day");
  g.worldClock=0;const double opening=g.gameHour();g.worldClock=12*6*3600/6.;
  check(g.darkness()==0&&opening==16&&abs(g.gameHour()-16)<.01,"a full day and night lasts twelve real hours");
  {
   ofstream legacy(g.savePath(2));
   legacy<<"RC9SAVE 1 "<<int(countyBase)<<"\n0 88 0 100 0\n"<<g.me().p.x<<' '<<g.me().p.y
    <<" 0 -1 1\n0\n0\n0 0 0 0 -1 0 0\n0\n0\n0\n";
  }
  check(g.readSave(2)&&g.me().money==88,"previous-version saves remain readable after weapon-storage changes");
  {
   ofstream broken(g.savePath(3));broken<<"RC9SAVE 3 "<<int(countyBase)<<"\n0 10";
  }
  check(!g.readSave(3)&&g.me().money==88,"a truncated new save leaves the current game unchanged");
  // Deeds, garage vehicles and associate contracts survive a save.
  {
   g.chapter=Game::NoStory;g.streetStars=0;g.cops.clear();g.policeHelicopters.clear();g.feud=false;
   g.kitDriving=g.autopilot=g.hasDestination=false;g.mounted=-1;g.me().money=12000;
   check(g.properties.size()==9&&g.taxiDepots.size()==3,"each town has a house, safehouse, garage and taxi company");
   check(g.serviceSolid(g.properties[0].p+V{0,-80})&&!g.serviceSolid(g.properties[0].p),
    "property structures collide but leave their interaction entrance accessible");
   g.me().p=g.properties[0].p;
   check(g.propertyInteract()&&g.view==15&&!g.properties[0].owned,"buying a property requires confirmation");
   g.propertyOfferKey(27);check(!g.properties[0].owned&&g.me().money==12000,"cancelling a deed spends nothing");
   g.propertyInteract();g.propertyOfferKey(13);
   check(g.properties[0].owned&&g.me().money==11000,"confirmed house purchase charges its exact price");
   g.health=20;g.propertyInteract();
   check(g.health==100&&g.view==1,"owned home provides rest and a save menu");
   g.view=0;g.propertyLocker();
   check(g.view==7&&g.storageLocker==1000000000,"owned home has a separate persistent weapon locker");g.view=0;
   g.me().p=g.properties[2].p;g.propertyInteract();g.propertyOfferKey(13);
   Game::StreetVehicle stored{ParkedCar,g.me().p,0};stored.color=0x123456;stored.mine=true;stored.plate=123456;stored.model=cityModelOffset+115;
   stored.cargo.push_back({Snub,3,7,2,1});g.parking.push_back(stored);g.mounted=int(g.parking.size())-1;
   g.propertyInteract();
   check(g.mounted<0&&g.properties[2].cars.size()==1&&g.properties[2].cars[0].cargo.size()==1,
    "garage storage removes the active car without losing its cargo");
   for(int company=0;company<3;company++){
    g.me().p=g.taxiDepots[company];g.taxiDepotInteract();
    check(g.taxiCompany==company,"taxi associate registration works in each town");
   }
   g.view=3;g.mapCategory=Game::MapTaxi;g.mapSearch="pen";
   auto filtered=g.filteredMapIcons();
   check(filtered.size()==1&&filtered[0].name=="PEN CITY TAXI","map search intersects category filters case-insensitively");
   g.mapSearch="no such icon";check(g.filteredMapIcons().empty(),"unmatched map searches show no results");
   g.mapSearch="";g.mapCategory=Game::MapAircraft;
   auto aircraftIcons=g.filteredMapIcons();
   check(count_if(aircraftIcons.begin(),aircraftIcons.end(),[](const auto &icon){return icon.name=="HELICOPTER";})>=2,
    "map locates the flyable helicopters");
   g.mapCategory=Game::MapTaxi;g.mapSearch="pen";g.routeMapKey(13);
   check(g.view==0&&g.hasDestination&&!g.autopilot&&(g.gpsGoal-g.taxiDepots[1]).len()<1,
    "selecting a map result sets its exact destination without taking over driving");
   g.hasDestination=false;
   g.view=3;g.mapSearch.clear();g.mapCategory=Game::MapAll;draw(g);
   int terrainPixels=0,oceanPixels=0;
   for(int y=80;y<H;y++)for(int x=0;x<660;x++){
    U color=buf[y*W+x];oceanPixels+=color==dim(oceanColor(),190);
    terrainPixels+=color!=0x10253a&&color!=dim(oceanColor(),190);
   }
   check(terrainPixels>10000&&oceanPixels>10000,"full GPS map renders the island terrain and ocean rather than a blank road sketch");
   {g.openRouteMap();if(g.view!=3)g.openRouteMap();
    V corner,zoomed;double fit,scale;g.mapBounds(corner,fit);
    V cursor{250,200},under=corner+cursor*(1/fit);
    g.mapPointerEvent(0x403,0,cursor,1);g.mapBounds(zoomed,scale);
    check(scale>fit&&(zoomed+cursor*(1/scale)-under).len()<1,"wheel zooms the GPS map about the cursor");
    bool routed=g.hasDestination;
    g.mapPointerEvent(0x401,1,cursor,0);g.mapPointerEvent(0x400,0,cursor+V{40,0},0);g.mapPointerEvent(0x402,1,cursor+V{40,0},0);
    V dragged;g.mapBounds(dragged,scale);
    check(g.view==3&&g.hasDestination==routed&&abs((zoomed.x-dragged.x)*scale-40)<1,"dragging pans the GPS map without setting a waypoint");
    g.routeMapKey('d');V keyed;g.mapBounds(keyed,scale);
    g.routeMapKey('0');g.mapBounds(zoomed,scale);
    check(keyed.x>dragged.x&&scale==fit&&(zoomed-corner).len()<1,"WASD pans and 0 restores the full island view");
    draw(g);auto first=buf;draw(g);check(first==buf,"cached map redraws are identical");
    g.routeMapKey('0');
   }
   {g.view=0;g.mounted=-1;g.streetStars=0;g.cops.clear();g.chapter=Game::NoStory;g.me().money=20000;
    auto cash=g.me().money;
    g.me().p=g.friendAt[Game::Duke];g.blankKey('e');
    check(g.friendStage[Game::Duke]==Game::Asked,"Duke asks a favour before he is a friend");
    g.parking.push_back({ParkedCar,g.me().p,0});g.mounted=int(g.parking.size())-1;g.blankKey('e');
    check(g.friendStage[Game::Duke]==Game::Friend&&g.mounted<0&&g.me().money==cash,"bringing Duke a car earns his friendship");
    g.me().p=g.friendAt[Game::Rosa];g.blankKey('e');g.me().p=g.friendAt[Game::Lou];g.blankKey('e');
    check(g.friendStage[Game::Rosa]==Game::Friend&&g.phoneKind==Game::GiftPhone,"delivering Rosa's envelope earns a paid-for phone");
    g.blankKey('e');g.mudWon();
    check(g.friendStage[Game::Lou]==Game::Friend&&g.entryFee(mudTrack)==raceTracks[mudTrack].fee/2,"a mud win earns Lou's half-price entries");
    g.worldClock+=40*24*Game::gameHourSeconds;g.marketUpdate();g.phoneTick();
    check(g.friendStage[Game::Duke]==Game::Friend&&g.phoneKind==Game::GiftPhone,"friendships and gifted phones do not lapse with time");
    g.me().p=g.coveAt;g.blankKey('p');
    int price=g.stockPrice[0];cash=g.me().money;g.blankKey('b');
    check(g.view==16&&g.shares[0]==10&&g.me().money==cash-10*price,"the phone reaches the one market and buys a lot");
    draw(g);
    check(g.writeSave(2),"market save succeeds");
    g.blankKey('v');check(g.shares[0]==0&&g.me().money==cash,"selling returns the quoted price");
    g.friendStage[Game::Duke]=Game::Stranger;g.phoneKind=Game::NoPhone;
    check(g.readSave(2)&&g.shares[0]==10&&g.friendStage[Game::Duke]==Game::Friend&&g.phoneKind==Game::GiftPhone,
     "friends, shares and phone survive a save");
    g.betray(Game::Rosa);
    check(g.friendStage[Game::Rosa]==Game::Betrayed&&!g.phoneKind&&g.friendStage[Game::Duke]==Game::Friend,
     "betrayal is personal and Rosa cuts the phone she paid for");
    g.givePhone(Game::StolenPhone);g.worldClock=g.phoneDies-1;g.phoneTick();
    check(g.phoneKind==Game::StolenPhone,"a stolen phone works for a while");
    g.worldClock+=2;g.phoneTick();check(!g.phoneKind,"a stolen phone is eventually cut off");
    for(int t=0;t<500;t++){g.worldClock+=Game::marketSeconds;g.marketUpdate();}
    check(all_of(begin(g.stockPrice),end(g.stockPrice),[](int p){return p>=2&&p<=999;}),"share prices stay in range");
    g.view=0;g.streetStars=0;g.cops.clear();g.me().money=1000;g.me().p=g.trackStart(mudTrack);
    g.parking.push_back({ParkedCar,g.me().p,0});g.mounted=int(g.parking.size())-1;
    g.blankKey('b');g.blankKey('t');
    check(g.race.track==mudTrack&&g.race.rivals.size()==3&&g.me().money==1000-mudEvents[1].fee/2,
     "B picks a mud event and T starts it from the keyboard");
    g.blankKey('t');check(g.race.track<0,"T forfeits the race");g.mudEvent=0;g.mounted=-1;
    for(auto &stage:g.friendStage)stage=Game::Stranger;
   }
   g.view=0;
   g.me().p=g.taxiDepots[2]+V{300,0};
   Game::StreetVehicle borrowed{ParkedCar,g.me().p,0};borrowed.cargo.push_back({Snub,2,5});
   g.parking.push_back(borrowed);g.mountStreetVehicle();
   check(g.mounted>=0&&g.parking[g.mounted].associate,"an associate can use a borrowed street car for fares");
   int taxiCar=g.mounted;g.toggleJob();int before=g.me().money;
   g.parking[taxiCar].speed=0;g.parking[taxiCar].p=g.job.p;g.jobTick(1/60.);
   int fare=20+int(g.job.work);
   g.parking[taxiCar].p=g.job.p;g.jobTick(1/60.);
   check(g.job.done==1&&g.me().money==before+fare,"associate keeps one hundred percent of the fare");
   g.endJob("SHIFT OVER");g.mounted=-1;g.worldClock+=31;g.me().p=g.taxiDepots[0];
   g.recoverTaxiCars();
   check(!g.parking[taxiCar].associate&&(g.parking[taxiCar].p-g.taxiDepots[2]).len()<120&&
    g.parking[taxiCar].cargo.size()==1,"dispatch recovers the borrowed vehicle to its company with cargo intact");
   check(g.writeSave(2),"property and associate save succeeds");
   g.properties[0].owned=false;g.properties[2].cars.clear();g.taxiCompany=-1;
   check(g.readSave(2)&&g.properties[0].owned&&g.properties[2].cars.size()==1&&
    g.properties[2].cars[0].cargo[0].finish==2&&g.properties[2].cars[0].plate==123456&&
    g.properties[2].cars[0].model==cityModelOffset+115&&g.taxiCompany==2,"deeds, vehicle identity, garage cargo and taxi contract persist");
   auto &home=g.properties[2];g.me().p=home.p;g.mounted=-1;
   // Clear the driveway without disturbing the stored vehicle.
   for(auto &car:g.parking)if((car.p-home.p).len()<160)car.p=car.p+V{512,0};
   size_t cars=g.parking.size();g.propertyInteract();
   check(home.cars.empty()&&g.parking.size()==cars+1&&g.parking.back().color==0x123456,
    "garage retrieval returns one car without duplication");
   g.me().p=home.p;g.view=0;
   g.properties[1].owned=false;g.me().p=g.properties[1].p;g.me().money=0;
   g.propertyInteract();g.propertyOfferKey(13);
   check(!g.properties[1].owned&&g.me().money==0,"insufficient cash cannot purchase a safehouse");g.propertyOfferKey(27);
   int heli=-1;for(int i=0;i<int(g.parking.size());i++)if(g.parking[i].type==Helipad){heli=i;break;}
   check(heli>=0,"parked helicopters survive saving");
   if(heli>=0){
    g.me().p=g.parking[heli].p;g.mountStreetVehicle();V start=g.me().p;
    g.streetDrive({0,-1},1);
    check(g.mounted==heli&&(g.me().p-start).len()>100,"the player can board and fly a parked helicopter");
    g.parking[heli].speed=0;g.mounted=-1;
   }
   g.chapter=Game::Swamp;g.me().p=g.swampAt;
   Game::PoliceHelicopter pursuit{g.swampAt+V{200,0}};
   check(!g.helicopterSees(pursuit),"swamp canopy lets the player hide from police aircraft");
   g.chapter=Game::NoStory;g.streetStars=4;g.policeHelicopters.clear();g.helicopterTick(1/60.);
   check(g.policeHelicopters.size()==1,"high wanted levels deploy police helicopters");
   g.policeHelicopters[0].hp=0;g.helicopterTick(1/60.);g.helicopterTick(1/60.);
   check(g.policeHelicopters.empty(),"destroyed police aircraft do not instantly respawn");
   g.streetStars=0;g.helicopterTick(1/60.);check(g.policeHelicopters.empty(),"police aircraft leave when the heat ends");
  }
  fs::remove_all(g.saveDir);g.saveDir.clear();g.worldClock=0;
  g.startEdit();g.playDraft();g.chapter=Game::NoStory;g.cops.clear();g.kitDriving=false;
  // The side jobs run from their own vehicles at Mangrove Cove.
  {
   int ran=0;
   for(int i=0;i<int(g.parking.size());i++){
    g.mounted=i;int kind=g.jobVehicle();
    if(!kind){g.mounted=-1;continue;}
    g.me().p=g.parking[i].p;g.toggleJob();
    if(g.job.kind!=kind){g.mounted=-1;continue;}
    const int money=g.me().money;
    for(int step=0;step<600&&!g.job.done;step++){
     g.s.time+=1/60.;g.parking[i].speed=kind==Game::VigilanteJob?100:0;
     g.parking[i].p=g.job.p;g.jobTick(1/60.);
     if(kind==Game::VigilanteJob)g.s.time+=.1;
    }
    if(g.job.done&&g.me().money>money)ran|=1<<kind;
    g.toggleJob();g.mounted=-1;
   }
   check(ran==((1<<Game::TaxiJob)|(1<<Game::VigilanteJob)|(1<<Game::FireJob)),
    "taxi, vigilante and fire jobs can each be completed and pay");
  }
  g.startEdit();g.playDraft();g.chapter=Game::NoStory;g.cops.clear();g.kitDriving=false;
  g.autopilot=g.hasDestination=false;
  for(V town:{V{222,213},V{725,302},V{463,383},V{481,711}})
   check(g.planRoute(imageMapOrigin()+town*imageScale),"autopilot routes from the start to each region");
  // Enter the drags, cross the line first and collect the prize.
  {
   V start=g.trackStart(dragTrack);
   g.parking[g.mounted].p=g.me().p=start;g.me().money=500;g.streetStars=0;
   g.streetRaceAction();
   bool entered=g.race.track==dragTrack&&g.me().money==500-raceTracks[dragTrack].fee;
   g.s.time=g.race.go+1;
   V finish=g.race.grid+(g.race.line[1]-g.race.line[0]).unit()*(dragDistance+10);
   g.parking[g.mounted].p=g.me().p=finish;
   g.raceTick(1/60.);
   check(entered&&g.race.track<0&&g.me().money==500-raceTracks[dragTrack].fee+raceTracks[dragTrack].prize,
    "a drag race charges entry and pays the winner");
  }
  // Tyres slide on a hard turn, and mud is slower going and can bog a car.
  {
   auto &car=g.parking[g.mounted];
   V road=imageMapOrigin()+V{320,194}*imageScale,swamp=imageMapOrigin()+V{425,500}*imageScale;
   auto topSpeed=[&](V p){
    car.speed=car.lateral=0;car.angle=0;g.bog=0;
    for(int i=0;i<300;i++){car.p=p;g.rollVehicle(car,{0,-1},1/60.,265);}
    return car.speed;
   };
   double paved=topSpeed(road),muddy=topSpeed(swamp);
   car.p=road;car.speed=200;car.lateral=0;
   g.rollVehicle(car,{1,0},1/60.,265);
   check(paved>230&&muddy<paved*.6&&car.lateral<-1,"pavement is quick, mud is slow and turning slides");
   Game::StreetVehicle normal{ParkedCar,road,0},drifting=normal;
   normal.speed=drifting.speed=180;
   for(int i=0;i<24;i++){
    normal.p=drifting.p=road;
    g.rollVehicle(normal,{1,-1,false,false},1/60.,265);
    g.rollVehicle(drifting,{1,-1,false,true},1/60.,265);
   }
   double slide=abs(drifting.lateral);
   check(slide>abs(normal.lateral)*1.5&&drifting.speed>60,"holding drift produces a powered corner slide");
   for(int i=0;i<30;i++){drifting.p=road;g.rollVehicle(drifting,{0,-1,false,false},1/60.,265);}
   check(abs(drifting.lateral)<slide*.1,"releasing drift restores tire grip");
   g.driftSmoke.clear();g.lastDriftSmoke=-1e9;g.emitDriftSmoke(drifting);
   check(g.driftSmoke.size()==2,"drift smoke comes from both rear tires");
   double savedTime=g.s.time;g.s.time+=1;g.driftSmokeTick();
   check(g.driftSmoke.empty(),"drift smoke fades after the slide");g.s.time=savedTime;g.lastDriftSmoke=-1e9;
   car.p=swamp;car.speed=0;g.bog=0;
   for(int i=0;i<180;i++)g.churnMud(car,{0,-1},1/60.,0);
   check(g.bog>.6,"spinning wheels bog down in mud");
   car.speed=car.lateral=0;g.bog=0;g.ruts.clear();
  }
  // Bailing out of a moving car hurts a little and the car rolls on by itself.
  {
   int ride=g.mounted;auto saved=g.parking;
   V road=imageMapOrigin()+V{320,194}*imageScale;
   g.parking[ride].p=g.me().p=road;g.parking[ride].angle=0;g.parking[ride].speed=250;
   g.health=100;g.mountStreetVehicle();
   check(g.mounted<0&&g.health<90&&g.health>70&&g.rayDownUntil>g.s.time,"bailing at speed injures Ray lightly");
   for(int i=0;i<60;i++)g.coastTick(1/60.);
   check(g.parking[ride].p.x>road.x+30&&g.parking[ride].speed<250,"the driverless car coasts and slows");
   for(int i=0;i<600;i++)g.coastTick(1/60.);
   check(!g.parking[ride].rolling&&g.parking[ride].speed==0,"the driverless car comes to rest");
   g.parking=saved;g.mounted=ride;g.me().p=g.parking[ride].p=road;g.parking[ride].speed=60;
   g.health=100;g.rayDownUntil=0;g.mountStreetVehicle();
   check(g.mounted<0&&g.health==100&&g.rayDownUntil==0,"hopping out slowly does no damage");
   g.parking=saved;g.mounted=ride;g.me().p=g.parking[ride].p=road;
  }
  g.startEdit();g.playDraft();g.chapter=Game::NoStory;g.cops.clear();g.kitDriving=false;
  // Drive the whole way to the city through live traffic.
  g.planRoute(imageMapOrigin()+V{725,302}*imageScale);
  for(int i=0;i<60*600&&g.autopilot;i++)g.blankUpdate({},1/60.);
  check(!g.autopilot&&!g.hasDestination&&(g.me().p-g.gpsGoal).len()<80,"autopilot drives the Camaro into Pen City");
  g.chapter=Game::HeadHome;g.me().money=500;g.downed(true);
  check(g.chapter==Game::Chase&&g.me().money==500&&g.health==100,
   "being downed during the mandatory prologue restarts it without hospital charges");
  fs::remove(templateFile);
  imageGround={};imageMap={};referenceWater.clear();referenceTemplate={};terrainImage={};roadPaths.clear();world={};applyTerrain({});
 }
 terrainOnly=true;world.objects.clear();applyTerrain(world.objects);setup();g.init();g.startEdit();
 check(sites.empty()&&highway.empty()&&g.s.count==0&&g.draft.empty(),"terrain workspace starts empty");
 {
  g.editZoom=0;g.camera={30000,30000};g.toggleWipe();g.pickBrush(LandPaint);g.mouse.at=center;
  V p=g.spot();g.editCells({p,p+V{32,0},p+V{64,0}});
  auto click=[&](V at){point(0x401,1,at);point(0x402,1,at);};
  click({800,470});check(g.placingStart,"set start button begins placement");
  g.editKey('-');g.editKey('=');
  check(g.placingStart&&g.editZoom==0,"keyboard zoom remains available while choosing a start");
  int painted=terrainImage.painted;click(center+V{0,96});
  check(g.placingStart&&!g.startSet&&terrainImage.painted==painted,"water is rejected without painting while placing a start");
  click(center+V{32,0});
  check(g.startSet&&!g.placingStart&&samePlace(g.playStart,p+V{32,0},.01)&&!g.editDragging&&terrainImage.painted==painted,
   "clicking land places the playtest start without painting");
  point(0x400,0,{200,200});draw(g);
  check(buf[270*W+512]==gold,"start marker is visible in the editor");
  g.mouse.at=center+V{32,0};g.editKey('t');
  check(g.startSet&&samePlace(g.playStart,p+V{32,0},.01),"T still sets the start under the pointer");
  g.trip().boat=0;g.playDraft();
  check(g.view==0&&!g.afloat()&&samePlace(g.me().p,g.playStart,.01)&&samePlace(g.camera,g.playStart,.01),"playtest starts on foot and focuses at the chosen point");
  g.me().p=p;g.startEdit();g.playDraft();
  check(g.view==0&&samePlace(g.me().p,p+V{32,0},.01),"chosen start is reused after returning from playtest");
  g.startEdit();terrainImage.set(terrainKey(g.playStart),WaterInk);g.playDraft();
  check(g.view==8&&g.editStatus=="START BLOCKED / SET A NEW START","a start made invalid by edits is reported instead of spawning in water");
  click({800,470});g.editKey(27);
  check(!g.placingStart&&g.startSet,"escape cancels placement without losing the previous start");
  g.editZoom=7;g.editKey('-');g.editKey('=');g.editKey('+');
  check(g.editZoom==6,"minus zooms out and plus or equals zooms in");
  g.editKey(1073741910);g.editKey(1073741911);
  check(g.editZoom==6,"keypad minus and plus control zoom");
  for(int i=0;i<20;i++)g.editKey('-');
  check(g.editZoom==g.maxZoom()&&MY*g.editorScale()<=418,"minus reaches the full-map zoom");
  g.pickBrush(SpeedLimit);g.price=5;click({800,435});
  check(g.price==4,"inspector minus still changes object properties");
  g.discardDraft();g.init();g.startEdit();
 }
 {
  g.workingView();g.toggleWipe();g.brush=Sand;
  bool corners=true;
  for(V screen:{V{190,46},V{738,46},V{190,452},V{738,452}}){
   g.mouse.at=screen;V cell=g.spot();
   point(0x401,1,screen);point(0x402,1,screen);
   corners&=g.streetKey(cell)>=0&&terrainImage.get(terrainKey(cell))==SandInk;
  }
  check(corners&&terrainImage.painted==4,"initial working view can paint all four corners of the workspace");
  g.overview();g.mouse.at=center;draw(g);
  check(buf[100*W+200]==0x252137&&buf[200*W+500]==inkColors[WaterInk],"overview distinguishes outside map from editable ocean");
  int before=terrainImage.painted;
  point(0x401,1,{200,100});
  check(!g.editDragging&&terrainImage.painted==before&&g.editStatus.find("OUTSIDE MAP")!=string::npos,"painting outside the map explains the boundary");
  point(0x402,1,{200,100});
  g.camera={0,0};g.editZoom=0;g.mouse.at={700,400};draw(g);
  check(buf[100*W+200]==0x252137,"outside-map shading remains visible at full zoom");
  g.discardDraft();g.init();g.startEdit();
 }
 {
  g.workingView();g.toggleWipe();g.brush=Sand;g.mouse.at=center;
  for(int n=0;n<40;n++)g.editKey(']');
  V p=g.spot();
  check(g.brushRadius==512&&g.editStatus=="BRUSH 1025 CELLS","brush sizes reach 1,025 cells");
  g.camera=p;g.editZoom=7;origin();fill(buf.begin(),buf.end(),0);
  brushFootprint(g,p);
  check(buf[270*W+608]==mint&&buf[270*W+480]==0,"large brush outline matches its footprint");
  g.brushRadius=384;point(0x400,0,center);
  point(0x401,1,{340,524});point(0x402,1,{340,524});draw(g);
  check(g.brushRadius==512&&buf[270*W+608]==mint,"brush-size button keeps a true-scale preview on the map");
  g.editDragging=true;g.editDragRecorded=false;
  g.editCells(g.brushCells(p));
  auto edge=g.expandedStroke(p,p+V{512.*32,0},true);
  g.editCells(move(edge));g.editDragging=false;
  check(terrainImage.painted>1000000&&terrainImage.get(terrainKey(p+V{1024.*32,0}))==SandInk,"large brush drag paints over a million cells through its leading edge");
  g.editKey('u');check(!terrainImage.painted&&worldWiped,"large brush drag undoes as one stroke");
  g.discardDraft();g.init();g.startEdit();
 }
 {
  auto click=[&](V p){point(0x401,1,p);point(0x402,1,p);};
  auto finishFill=[&](){while(!g.fillJob.seeds.empty())g.advanceBucket();};
  check(g.palette()==vector<int>{WaterPaint,LandPaint,Grass,Sand,DirtPaint,RockPaint,SwampPaint,
    DeepPaint,ShallowPaint,BogPaint,MudPaint,MarshPaint,ForestPaint,ConcretePaint},"terrain opens with only labeled ground colors");
  click({120,20});auto roads=g.palette();
  check(g.brush==RoadTwo&&find(roads.begin(),roads.end(),Grass)==roads.end(),"roads replace the terrain tools");
  click({40,20});click({60,395});click({600,376});
  check(!worldWiped&&!g.wipeConfirm&&g.history.empty(),"cancel wipe leaves draft untouched");
  click({60,395});click({340,376});
  g.mouse.at=center;V p=g.spot();
  check(worldWiped&&!land(p)&&g.brush==LandPaint,"wipe opens an ocean with the land pencil");
  for(V d:{V{32,0},V{-32,0},V{0,32},V{0,-32}})click(center+d);
  click({44,120});click({80,360});click(center);finishFill();
  check(terrainImage.painted==5&&terrainOverride(p)==1&&baseSurface(p)==SurfaceGrass&&!land(p+V{32,32}),"four-connected bucket stays inside diagonal shores");
  g.editKey('u');check(!land(p)&&terrainImage.painted==4,"bucket undoes separately from the outline");
  g.editKey('r');g.editKey('9');g.blockClick(p);g.blockClick(p+V{32,0});g.editKey('y');g.blockClick(p+V{128,0});
  check(terrainImage.get(terrainKey(p+V{128,0}))==GrassInk&&land(p+V{128,32}),"rotated terrain copy preserves colors");
  click({60,395});click({340,376});
  check(worldWiped&&!terrainImage.painted,"wipe works again on a custom island");
  g.editKey('u');check(land(p),"undo repeated wipe restores custom terrain");g.editKey('r');
  click({80,360});click(center);g.advanceBucket();g.editKey(27);
  check(!g.paintPrompt()&&!terrainImage.painted,"cancel an in-progress ocean fill without partial paint");
  click(center);finishFill();draw(g);
  int area=terrainWidth()*terrainHeight();
  check(g.fillJob.edge&&g.fillJob.count==area&&!terrainImage.painted,"open outline warns before filling the whole map");
  click({340,314});click({44,90});click(center);finishFill();click({340,314});
  check(terrainImage.painted==area&&terrainImage.get(0)==WaterInk&&terrainImage.get(area-1)==WaterInk&&g.draft.size()==1,"full canvas water consumes no object records");
  g.editKey('u');check(land(p),"full water undo restores land");g.editKey('r');
  click({120,20});g.pickBrush(RoadPaint);click(center);g.pickBrush(Crate);g.editCells({p+V{64,0}});
  check(editedRoad(p)&&g.propAt(p+V{64,0})>=0&&g.draft.size()==3,"road and object placement still work after full canvas water");
  string path=file+".ocean";
  check(world.write(g.draft,path)&&fs::file_size(path)<300000,"uniform ocean exports compactly");
  g.toggleWipe();g.pickBrush(Sand);g.editCells({p+V{32,0}});
  check(g.importDraft(path)&&terrainImage.painted==area&&editedRoad(p)&&!land(p+V{32,0}),"full map imports with bridge and water");
  g.editKey('u');check(baseSurface(p+V{32,0})==SurfaceSand&&editedRoad(p),"import undo restores the previous terrain without replacing the road");
  g.editKey('r');g.playDraft();g.startEdit();
  check(terrainImage.painted==area&&editedRoad(p),"playtest preserves the raster");
  {ofstream bad(path);bad<<"PEN7 0 "<<terrainWidth()<<" "<<terrainHeight()<<"\n0 "<<terrainWidth()+1<<" 1\n-1\n";}
  check(!g.importDraft(path)&&terrainImage.painted==area&&editedRoad(p),"reject malformed row without changing active map");
  {ofstream old(path);old<<"PEN6 1000000\n";
   for(int k=0;k<999999;k++)old<<WaterPaint<<" "<<k%originalTerrainWidth*32+16<<" "<<k/originalTerrainWidth*32+16<<" 0 5\n";
   old<<Grass<<" 16 16 0 5\n";}
  check(g.importDraft(path)&&terrainImage.painted==999999&&g.draft.size()==1&&g.draft[0].type==Grass&&!land(terrainOffset+V{16,16}),"migrate a full legacy map without losing surface overlays");
  g.discardDraft();check(!terrainImage.painted&&!worldWiped&&world.objects.empty(),"discard restores original map after playtest and import");
  fs::remove(path);fs::remove(tmp);g.init();g.startEdit();
 }
 {
  g.workingView();g.editZoom=0;g.camera={30000,30000};g.toggleWipe();g.pickBrush(RoadTwo);
  g.mouse.at=center;V p=g.spot();
  auto clickRoad=[&](V screen){point(0x401,1,screen);point(0x402,1,screen);};
  point(0x401,1,center);point(0x400,0,{750,270});point(0x402,1,{750,270});
  check(g.roadDraftNodes.size()==1&&roadPaths.empty()&&g.editStatus=="RELEASE INSIDE THE MAP",
   "releasing a road drag outside the map keeps the draft");
  g.editKey(27);
  clickRoad(center);g.editKey('s');g.pickBrush(LandPaint);
  check(g.brush==RoadTwo&&g.roadDraftNodes.size()==1&&g.editStatus=="FINISH OR CANCEL THE ROAD FIRST","unfinished roads cannot be silently saved or replaced");
  point(0x401,3,center);point(0x402,3,center);
  check(g.roadDraftNodes.size()==1&&roadPaths.empty(),"right-click leaves the unfinished road unchanged");
  V pan=g.camera;
  point(0x401,3,center);point(0x400,0,center+V{40,0});point(0x402,3,center+V{40,0});
  check(g.roadDraftNodes.size()==1&&roadPaths.empty()&&samePlace(g.camera,pan-V{40,0},.01),"right-drag still pans while drawing a road");
  g.camera=pan;
  clickRoad(center+V{128,0});
  point(0x401,3,center+V{128,0});point(0x402,3,center+V{128,0});
  check(g.roadDraftNodes.size()==2&&roadPaths.empty(),"right-click does not finish a two-point road draft");
  point(0x401,1,center+V{128,0});point(0x400,0,center+V{192,64});point(0x402,1,center+V{192,64});
  check(roadPaths.size()==1&&roadPaths[0].nodes.size()==3&&roadPaths[0].kind==1&&editedRoad(p)&&baseSurface(p)==SurfaceHard,
   "dragging from the last point and releasing finishes the road");
  fill(buf.begin(),buf.end(),0);drawNetworkMarkings(g.camera,1.);
  int markKey=-1,markX=0,markY=0;
  for(int y=230;y<330&&markKey<0;y++)for(int x=480;x<680;x++)if(buf[y*W+x]==gold){
   V worldPoint=g.camera+V{double(x)-center.x,double(y)-center.y};
   int k=g.streetKey(worldPoint);
   if(k>=0&&editedRoad(worldPoint)&&int(worldPoint.x)%32>4&&int(worldPoint.x)%32<27&&int(worldPoint.y)%32>4&&int(worldPoint.y)%32<27){
    markKey=k;markX=x;markY=y;break;
   }
  }
  check(markKey>=0,"asphalt roads display automatic yellow center markings");
  if(markKey>=0){
   V mark=g.cellCenter(markKey);g.pickBrush(MarkClear);g.editCells({mark});
   fill(buf.begin(),buf.end(),0);drawNetworkMarkings(g.camera,1.);
   check(buf[markY*W+markX]!=gold&&(roadMarks[markKey]&3)==0,"manual eraser hides the automatic line without removing the road");
   g.pickBrush(MarkWhite);g.editCells({mark});
   check((roadMarks[markKey]&3)==2&&editedRoad(mark),"manual white markings replace erased center lines");
  }
  g.pickBrush(RoadTwo);g.chooseTool(EditSelect);
  clickRoad(center);point(0x401,1,center);point(0x400,0,center+V{0,32});point(0x402,1,center+V{0,32});
  check(samePlace(roadPaths[0].nodes[0],p+V{0,32},1),"selected road points can be dragged");
  g.editKey('u');check(samePlace(roadPaths[0].nodes[0],p,1)&&editedRoad(p),"undo restores the road node and drivable surface");
  g.pickBrush(RoadDirt);point(0x401,1,center+V{0,128});point(0x400,0,center+V{128,128});point(0x402,1,center+V{128,128});
  check(roadPaths.size()==2&&baseSurface(p+V{32,128})==SurfaceDirt,"a single drag builds a drivable dirt road");
  g.pickBrush(MarkWhite);g.editCells({p+V{32,128}});
  fill(buf.begin(),buf.end(),0);drawNetworkMarkings(g.camera,1.);
  check(buf[398*W+512]==white,"manual markings can be drawn on dirt roads");
  g.roadDraftKind=2;g.roadDraftNodes={p+V{0,2000},p+V{128,2000}};g.finishRoad();
  g.roadDraftKind=3;g.roadDraftNodes={p+V{0,4000},p+V{128,4000}};g.finishRoad();
  check(editedRoad(p+V{64,2080})&&editedRoad(p+V{64,4128}),"four- and six-lane roads create wider drivable surfaces");
  check(roadPathAt(p+V{64,0},16)==0&&roadPathAt(p+V{64,128},16)==1&&roadPathAt(p+V{64,700},16)<0,
   "bulldozer identifies the nearby road and ignores distant roads");
  size_t objectsBefore=g.draft.size();
  g.pickBrush(RoadTwo);g.chooseTool(EditErase);g.editVisible&=~1u;clickRoad(center+V{64,0});
  check(roadPaths.size()==4&&g.editStatus=="LAYER LOCKED","bulldozer respects a hidden ground layer");
  g.editVisible|=1u;clickRoad(center+V{64,0});
  check(roadPaths.size()==3&&!editedRoad(p)&&!g.editDragging&&g.draft.size()==objectsBefore,
   "bulldozer removes a clicked road without deleting objects or painting");
  g.editKey('u');check(roadPaths.size()==4&&editedRoad(p),"bulldozing a road is undoable");
  g.pickBrush(RoadTwo);g.chooseTool(EditSelect);g.roadSelected=0;g.editKey('x');
  check(roadPaths.size()==3&&!editedRoad(p),"selected roads can be deleted");
  g.editKey('u');check(roadPaths.size()==4&&editedRoad(p),"deleting a road can be undone");
  string path=file+".network";
  Canvas restored;
  check(world.write(g.draft,path)&&restored.read(path,false)&&restored.roads.size()==4&&
   (markKey<0||any_of(restored.objects.begin(),restored.objects.end(),[](const Prop &a){return a.type==MarkWhite;})),
   "road nodes, road types and manual markings survive export");
  roadPaths.clear();applyTerrain(g.draft);
  check(g.importDraft(path)&&roadPaths.size()==4&&editedRoad(p),"import restores editable roads");
  g.editKey('u');check(roadPaths.empty()&&!editedRoad(p),"undo import restores the previous network");
  g.editKey('r');g.playDraft();
  roadPaths.push_back({1,{p+V{2800,2800},p+V{3200,3200}}});applyTerrain(g.draft);
  g.me().p=p+V{3000,3000};g.camera=g.me().p;
  g.parking.push_back({ParkedCar,g.me().p,0});g.mounted=int(g.parking.size())-1;g.streetCameraPending=true;
  g.blankUpdate({},step);
  double locked=g.streetCameraTarget;
  check(!g.streetCameraPending&&abs(remainder(locked-PI/4,PI))<.01,"entering a diagonal road aligns the camera once");
  g.parking[g.mounted].angle=PI/2;g.blankUpdate({},step);
  check(abs(g.streetCameraTarget-locked)<1e-8,"turning the vehicle does not automatically rotate the camera");
  g.blankKey(']');check(abs(g.streetCameraTarget-locked-PI/2)<1e-8,"manual camera rotation uses a quarter turn");
  double requested;bool foundRoad=roadAngleAt(g.me().p,g.parking[g.mounted].angle,requested);
  g.blankKey('c');check(foundRoad&&abs(remainder(g.streetCameraTarget-requested,PI))<1e-8,"camera can realign with the current road on request");
  g.streetCameraAngle=PI/2;g.camera=g.me().p;g.mouse.at=center+V{100,0};
  V aim=g.mouseWorld()-g.camera;
  check(abs(aim.x)<.001&&abs(aim.y-100)<.001,"aim follows the rotated camera without zooming");
  g.mounted=-1;V walkStart=g.me().p;g.stride({1,0},.1);
  check(abs(g.me().p.x-walkStart.x)<.01&&g.me().p.y>walkStart.y,"walking follows the rotated screen");
  rotatedStreet(g,[](Game &){fill(buf.begin(),buf.end(),0);origin();b(539,264,12,12,mint);});
  check(buf[210*W+480]==0&&std::count(buf.begin(),buf.end(),mint)>0,"camera rotates the actual world view rather than only the controls");
  g.streetCameraAngle=PI/2;
  rotatedStreet(g,[](Game &){fill(buf.begin(),buf.end(),mint);origin();});
  check(std::count(buf.begin(),buf.end(),mint)==W*H,"a turned view is filled to the corners at normal size");
  {
   auto oldRoad=roadPaths.back();
   int oldMounted=g.mounted;g.mounted=int(g.parking.size())-1;
   roadPaths.back()={1,{p+V{2800,2800},p+V{3000,2800},p+V{3400,3200}}};applyTerrain(g.draft);
   const auto &segments=vice_road_detail::centerlines;
   auto segment=find_if(segments.begin(),segments.end(),[&](const auto &s){
    return s.road==roadPaths.size()-1&&s.a.x>p.x+3150;
   });
   if(segment!=segments.end()){
    V at=(segment->a+segment->b)*.5;
    g.me().p=g.parking[g.mounted].p=at;g.parking[g.mounted].speed=0;
    g.streetCameraRoadAligned=true;g.streetCameraTarget=0;
    double axis=0;bool found=roadAngleAt(at,g.parking[g.mounted].angle,axis);
    g.blankUpdate({},step);
    check(found&&abs(remainder(g.streetCameraTarget-axis,PI))<1e-6,
     "road-aligned camera updates its target when the road bends");
    g.streetCameraAngle=g.streetCameraTarget;
    rotatedStreet(g,[](Game &scene){
     fill(buf.begin(),buf.end(),0);drawNetworkRoads(scene.camera,1.);
    });
    int top=H,bottom=0;
    for(int x=W/2-100;x<=W/2+100;x+=100){
     int first=-1,last=-1;
     for(int y=H/2-100;y<=H/2+100;y++)if(buf[y*W+x]==road){
      if(first<0)first=y;
      last=y;
     }
     if(first>=0){int middle=(first+last)/2;top=min(top,middle);bottom=max(bottom,middle);}
    }
    check(top<H&&bottom-top<5,"road-aligned rendering keeps a curved-road tangent horizontal");
    g.blankKey(']');double manual=g.streetCameraTarget;g.blankUpdate({},step);
    check(!g.streetCameraRoadAligned&&g.streetCameraTarget==manual,
     "manual camera rotation stays fixed until road alignment is restored");
   }else check(false,"curved-road camera test has a road segment");
   g.mounted=oldMounted;roadPaths.back()=oldRoad;applyTerrain(g.draft);
  }
  roadPaths.pop_back();applyTerrain(g.draft);
  g.startEdit();
  check(roadPaths.size()==4&&editedRoad(p),"road network survives playtest and return");
  auto network=move(roadPaths);roadPaths.clear();vector<Prop> legacy={{WorldWipe,{}}};
  for(int i=-4;i<=4;i++)legacy.push_back({RoadPaint,p+V{i*32.,i*32.},0,5});
  applyTerrain(legacy);g.me().p=p;g.mounted=-1;g.streetCameraTarget=0;
  check(g.alignStreetCamera()&&abs(remainder(g.streetCameraTarget-PI/4,PI))<.01,"camera alignment supports legacy painted roads");
  roadPaths=move(network);applyTerrain(g.draft);
  {ofstream bad(path);bad<<"PEN8 0 "<<terrainWidth()<<' '<<terrainHeight()<<" 1\n-1\n9 2 16 16 48 48\n";}
  check(!g.importDraft(path)&&roadPaths.size()==4,"invalid road files leave the draft unchanged");
  g.discardDraft();check(roadPaths.empty(),"discard restores the saved network");
  fs::remove(path);fs::remove(tmp);g.init();g.startEdit();
 }
 {
  V p{30000,30000};
  vector<Prop> wiped={{WorldWipe,{}}};
  bool widths=true;
  for(int kind=0;kind<4;kind++)for(double angle:{0.,PI/8,PI/4,3*PI/8,PI/2}){
   V d=dir(angle),normal=d.left();
   roadPaths={{kind,{p-d*600,p+d*600}}};applyTerrain(wiped);
   for(double scale:{1.,.25}){
    fill(buf.begin(),buf.end(),0);drawNetworkRoads(p,scale);
    int observed=0,limit=int(roadWidth(kind)*scale/2)+5;
    for(int t=-limit;t<=limit;t++){
     int x=int(floor(480+normal.x*t)),y=int(floor(270+normal.y*t));
     if(buf[y*W+x]==networkRoadColor(kind))observed++;
    }
    widths&=abs(observed-roadWidth(kind)*scale)<=3;
   }
  }
  check(widths,"all road types retain their width on horizontal, diagonal and vertical stretches at full and quarter zoom");
  bool curves=true;
  for(int kind=0;kind<4;kind++){
   roadPaths={{kind,{p+V{-700,0},p+V{0,140},p+V{700,0}}}};applyTerrain(wiped);
   const auto &s=vice_road_detail::centerlines[vice_road_detail::centerlines.size()/3];
   V middle=(s.a+s.b)*.5,normal=(s.b-s.a).unit().left();
   for(double scale:{1.,.25}){
    fill(buf.begin(),buf.end(),0);drawNetworkRoads(middle,scale);
    int observed=0,limit=int(roadWidth(kind)*scale/2)+5;
    for(int t=-limit;t<=limit;t++){
     int x=int(floor(480+normal.x*t)),y=int(floor(270+normal.y*t));
     if(buf[y*W+x]==networkRoadColor(kind))observed++;
    }
    curves&=abs(observed-roadWidth(kind)*scale)<=4;
   }
  }
  check(curves,"all road types retain their width through curves");
  roadPaths={{1,{p+V{-500,0},p+V{500,0}}},{0,{p+V{0,-500},p+V{0,500}}}};
  applyTerrain(wiped);fill(buf.begin(),buf.end(),0);drawNetworkRoads(p,1.);
  check(buf[270*W+480]==road,"asphalt remains on top where it crosses dirt");
  fill(buf.begin(),buf.end(),0);drawNetworkRoads(p,1./512);
  bool overviewCrossing=buf[270*W+480]==road;
  roadPaths={{0,{p+V{10000,-500},p+V{10000,500}}}};applyTerrain(wiped);
  fill(buf.begin(),buf.end(),0);drawNetworkRoads(p,1./512);
  check(overviewCrossing&&buf[270*W+480]==0,
   "simplified overview roads preserve crossing order and update after edits");
  roadPaths={{0,{{0,8},{200,8}}}};applyTerrain(wiped);
  fill(buf.begin(),buf.end(),0);drawNetworkRoads({0,0},1.);
  check(buf[278*W+490]==networkRoadColor(0)&&buf[278*W+479]==0&&buf[269*W+490]==0,
   "road surfaces are clipped at world boundaries");
  roadPaths={{0,{p-V{512,512},p+V{512,512}}}};
  g.draft={{WorldWipe,{}},{RoadPaint,p+V{0,64},0,5}};applyTerrain(g.draft);
  g.camera=p;g.view=8;g.editZoom=2;editorScene(g);
  check(networkSurface.count(terrainKey(p+V{0,64}))&&buf[286*W+480]==road&&buf[294*W+480]!=road,
   "zoomed editor preserves overlapping legacy road paint without showing the network cell raster");
  g.editZoom=0;blankScene(g);
  check(buf[334*W+480]==road&&buf[366*W+480]!=road&&buf[270*W+480]==networkRoadColor(0),
   "full-zoom editor renders the true road surface and legacy paint");
  g.view=0;g.me().p=p+V{4000,4000};blankScene(g);
  check(buf[334*W+480]==road&&buf[366*W+480]!=road&&buf[270*W+480]==networkRoadColor(0),
   "playtest renders the true road surface and legacy paint");
  g.discardDraft();g.init();g.startEdit();
 }
 {
  g.camera=g.me().p;g.mouse.at=center;V originCell=g.spot(),obstacle=originCell+V{64,0};
  g.brush=Crate;g.editCells({obstacle});g.brush=WaterPaint;
  auto dragToCrate=[&](){
   point(0x401,1,center);point(0x400,0,center+V{64,0});point(0x402,1,center+V{64,0});
  };
  dragToCrate();draw(g);
  check(g.paintPrompt()&&!g.editDragging&&buf[290*W+510]==mint,"water overlap shows a visible cancel button and ends the drag");
  point(0x401,1,{600,314});point(0x402,1,{600,314});
  check(!g.paintPrompt()&&land(obstacle)&&!land(originCell),"click cancel preserves the object and completed paint");
  point(0x401,1,{46,524});point(0x402,1,{46,524});
  check(land(originCell),"toolbar responds immediately after cancelling water warning");
  dragToCrate();point(0x401,1,{334,314});point(0x402,1,{334,314});
  check(!g.paintPrompt()&&!land(obstacle)&&!g.editDragging,"click apply resolves water overlap without starting another stroke");
  g.editKey('u');check(land(originCell)&&land(obstacle)&&g.draft.size()==1,"confirmed water drag undoes as one stroke");
  g.editKey('u');g.overview();g.brushRadius=12;
  for(int i=0;i<4;i++){
   point(0x401,1,center);
   for(int x=1;x<=48;x++)point(0x400,0,center+V{double(x),double(i*12)});
   point(0x402,1,center+V{48.,double(i*12)});draw(g);
  }
  check(!g.paintPrompt()&&!g.editDragging&&terrainImage.painted>100000&&g.draft.empty(),"dense water strokes use no object records");
  point(0x401,1,{805,201});point(0x402,1,{805,201});
  check(g.editMode==EditErase,"tools still respond after large water drags");
  g.init();g.startEdit();
 }
 {
  string path=file+".oldsize";int w=originalTerrainWidth,h=originalTerrainHeight;
  fs::create_directories(fs::path(path).parent_path());
  auto oldMap=[&](bool roads){
   ofstream out(path);
   out<<(roads?"PEN8 1 ":"PEN7 0 ")<<w<<' '<<h;
   if(roads)out<<" 1";
   out<<"\n"<<w-2<<" 2 "<<int(LandInk)<<"\n"<<2*w+5<<" 1 "<<int(SandInk)
      <<"\n"<<w*h-1<<" 1 "<<int(GrassInk)<<"\n-1\n";
   if(roads)out<<"1 2 16 16 48 48\n"<<MarkWhite<<" 16 16 0 5\n";
  };
  for(bool roads:{false,true}){
   oldMap(roads);Canvas old;
   bool loaded=fs::exists(path)&&old.read(path,false);int ox=int(terrainOffset.x)/32,oy=int(terrainOffset.y)/32;
   int middle=(oy+2)*terrainWidth()+ox+5;
   check(loaded&&old.image.get(oy*terrainWidth()+ox+w-2)==LandInk&&old.image.get(middle)==SandInk&&
     old.image.get((oy+h-1)*terrainWidth()+ox+w-1)==GrassInk&&old.image.get(2*w+5)==NaturalInk&&
     (!roads||(old.roads.size()==1&&samePlace(old.roads[0].nodes[0],terrainOffset+V{16,16},.01)&&
       old.objects.size()==1&&old.objects[0].type==MarkWhite&&samePlace(old.objects[0].p,terrainOffset+V{16,16},.01))),
     roads?"old-size road maps move terrain, roads and markings together":"old-size terrain maps move rows together");
   TerrainImage savedImage=terrainImage;auto savedRoads=roadPaths;
   terrainImage=old.image;roadPaths=old.roads;
   string expanded=path+".expanded";Canvas saved,again;
   bool roundtrip=saved.write(old.objects,expanded)&&again.read(expanded,false);
   check(roundtrip&&again.image.get(middle)==SandInk&&
     (!roads||(again.roads.size()==1&&samePlace(again.roads[0].nodes[0],terrainOffset+V{16,16},.01))),
     "expanded map reloads without shifting old content twice");
   terrainImage=move(savedImage);roadPaths=move(savedRoads);fs::remove(expanded);
  }
  {ofstream out(path);out<<"PEN6 2\n"<<WorldWipe<<" 0 0 0 5\n"<<RoadPaint<<" 16 16 0 5\n";}
  Canvas old;
  check(old.read(path,false)&&old.objects.size()==2&&samePlace(old.objects[1].p,terrainOffset+V{16,16},.01),
   "legacy object-only maps move with the original terrain");
  Canvas prior=world;TerrainImage priorImage=terrainImage;auto priorRoads=roadPaths;
  world=old;Game editor;editor.init();editor.startEdit();
  bool saved=editor.saveDraft(false);Canvas migrated,backup;
  check(saved&&fs::exists(path+".bak")&&backup.read(path+".bak",false)&&backup.legacySize&&
   backup.objects.size()==2&&samePlace(backup.objects[1].p,terrainOffset+V{16,16},.01)&&
   migrated.read(path,false)&&!migrated.legacySize&&
   migrated.objects.size()==2&&samePlace(migrated.objects[1].p,terrainOffset+V{16,16},.01),
   "first save backs up the old map and preserves migrated coordinates");
  world=move(prior);terrainImage=move(priorImage);roadPaths=move(priorRoads);applyTerrain(g.draft);
  fs::remove(path+".bak");
  fs::remove(path);fs::remove(tmp);
 }
 V island=terrainWorld(parrotCoveCenter),channel=terrainWorld({3150,960});
 check(terrainWidth()==2*originalTerrainWidth&&terrainHeight()==2*originalTerrainHeight&&
  1LL*MX*sourceHeight==1LL*MY*sourceWidth,"canvas has four times the original area");
 check(!naturalLand({terrainOffset.x-16,terrainOffset.y+100})&&
  !naturalLand({terrainOffset.x+originalTerrainWidth*32.+16,terrainOffset.y+100})&&
  !naturalLand({terrainOffset.x+100,terrainOffset.y-16})&&
  !naturalLand({terrainOffset.x+100,terrainOffset.y+originalTerrainHeight*32.+16}),
  "new canvas starts as ocean on all sides of the original map");
 g.overview();check(MX*g.editorScale()<=560&&MY*g.editorScale()<=418,"overview fits the full enlarged canvas");
 check(openAt(terrainWorld({1280,730}))&&baseSurface(terrainWorld({960,960}))==SurfaceGrass&&!land(channel),
  "old shops, streets and bridge decks removed");
 check(land(island)&&!terrain(island).street&&!land(terrainWorld({4000,27000})),
  "island and ocean remain without island roads");
 action(g,'k');check(samePlace(g.camera,island,1),"island shortcut follows expanded coast");
 g.camera=channel;g.mouse.at=center;g.brush=RoadPaint;g.editCells({g.spot()});
 check(land(channel)&&baseSurface(channel)==SurfaceHard,"user can rebuild a bridge");
 g.toggleWipe();check(!land(island),"water wipe removes terrain");
 g.toggleWipe();check(land(island)&&!land(channel)&&sites.empty(),"restore returns terrain only");
 g.playDraft();run(2);action(g,'p');action(g,'e');
 check(!g.view&&!g.s.count&&!g.s.tow&&!g.s.tale.step,"no campaign activity during terrain playtest");
 V start=g.me().p;run(1,{1,0});check(abs((g.me().p-start).len()-96)<.01,"travel speed stays unchanged on enlarged terrain");
 g.startEdit();g.camera=g.me().p;g.mouse.at=center;
 V rideStart=g.spot();
 g.brush=RoadPaint;g.editCells({rideStart,rideStart+V{32,0},rideStart+V{32,32}});
 for(int type:{Cyclist,CycleCop,MotorRider,MotorCop}){
  g.brush=type;g.editCells({rideStart+V{0,96.*(type-Cyclist)}});
 }
 g.playDraft();run(.45);
 check(g.riders.size()==4&&g.riders[0].heading==1&&g.riders[0].p.y>rideStart.y&&
  g.riders[1].travel>0&&g.riders[2].travel>g.riders[1].travel&&g.riders[3].travel>0,
  "placed cyclists turn on painted roads and motorcycles ride faster");
 g.startEdit();g.playDraft();
 check(g.riders.size()==4&&samePlace(g.riders[0].p,rideStart,1),"playtest restarts riders at authored positions");
 g.startEdit();g.discardDraft();check(g.riders.empty(),"discard removes unsaved riders");
 g.startEdit();g.camera=rideStart;g.mouse.at=center;g.editZoom=0;
 g.brush=RoadPaint;g.editKey('7');g.paint(false);g.mouse.at=center+V{96,0};g.paint(false);
 g.mouse.at=center+V{96,96};g.paint(false);
 bool connected=editedRoad(rideStart)&&editedRoad(rideStart+V{96,96});
 for(size_t i=1;i<g.draft.size();i++)connected&=(g.draft[i].p-g.draft[i-1].p).len()==32;
 check(connected&&g.history.size()==1,"curve produces a connected road in one undo step");
 g.editKey('u');g.editKey('8');g.mouse.at=center;g.paint(false);g.mouse.at=center+V{96,0};g.paint(false);
 check(editedRoad(rideStart+V{96,0})&&editedRoad(rideStart-V{0,96})&&!editedRoad(rideStart),"ring leaves centre open");
 g.editKey('u');g.editKey('1');g.brush=RoadPaint;g.editCells({rideStart,rideStart+V{32,0},rideStart+V{64,0}});
 g.brush=OneWay;g.editCells({rideStart});
 g.editKey('9');g.blockClick(rideStart);g.blockClick(rideStart+V{64,0});g.editKey('y');
 V pasted=rideStart+V{128,0};g.blockClick(pasted);
 check(editedRoad(pasted+V{0,64})&&streetAt(pasted).heading==1,"rotated block includes road and one way direction");
 g.blockClick(pasted);g.editKey('u');
 check(!editedRoad(pasted)&&editedRoad(rideStart),"occupied paste rejected without consuming undo");
 g.editKey('1');g.brush=Residential;g.price=3;g.editCells({rideStart+V{64,32},rideStart+V{64,64}});
 g.editKey('y');g.cityStats();
 check(g.residents==12&&editedBuilding(rideStart+V{64,32})&&!editedBuilding(rideStart+V{64,64}),"only roadside zones develop and floor count sets housing capacity");
 g.editKey('u');g.cityStats();check(!g.residents,"undo restores undeveloped zoning");
 g.brush=TrafficLight;g.editCells({rideStart+V{32,0}});
 g.brush=SpeedLimit;g.price=1;g.editCells({rideStart});
 g.brush=TrafficCar;g.editCells({rideStart});
 g.brush=Sidewalk;g.editCells({rideStart+V{0,-32},rideStart+V{32,-32}});
 g.brush=Walker;g.editCells({rideStart+V{0,-32}});
 g.brush=ParkedCycle;g.editCells({rideStart+V{0,32}});
 g.brush=Hospital;g.editCells({rideStart+V{160,128}});
 Canvas cityMap;
 check(world.write(g.draft,file+".city")&&cityMap.read(file+".city")&&cityMap.objects.size()==g.draft.size()&&
  streetAt(rideStart).heading==0&&streetAt(rideStart).limit==1,"city map reload preserves stacked traffic rules");
 fs::remove(file+".city");fs::remove(tmp);
 for(int i=0;i<CityViews;i++){g.editKey(9);draw(g);}
 g.me().p=rideStart+V{0,32};g.playDraft();g.s.time=4;run(.5);draw(g);
 check(g.riders.size()==2&&!g.riders[0].travel&&g.riders[1].travel>0,"red signal holds traffic while pedestrians use sidewalk");
 g.s.time=8;run(.25);check(g.riders.size()==2&&abs(g.riders[0].travel-8)<.01,"green signal releases traffic at posted speed");
 action(g,' ');double pausedAt=g.s.time;action(g,'e');check(g.mounted<0,"interact does not mount a vehicle");action(g,'f');run(.5,{0,-1});
 check(g.s.time==pausedAt&&g.mounted==0&&g.me().p.x>rideStart.x,"player can cycle with simulation paused");
 action(g,'3');run(.25);check(abs(g.s.time-pausedAt-1)<.01,"simulation runs at four times speed");
 action(g,1073741893);g.playDraft();
 check(g.mounted<0&&g.parking.size()==1&&samePlace(g.parking[0].p,rideStart+V{0,32},1),"driving never moves saved parking positions");
 g.startEdit();g.brush=BusRoute;g.editCells({rideStart,rideStart+V{32,0}});
 g.brush=BusStop;g.editCells({rideStart});g.brush=CityBus;g.editCells({rideStart});
 g.playDraft();g.s.time=0;run(1);
 check(g.riders.size()==2&&g.riders.back().boarding&&!g.riders.back().travel,"bus waits for passengers at stop");
 run(1.5);check(g.riders.size()==2&&g.riders.back().travel>0,"bus resumes on painted route");
 g.startEdit();check(g.trafficVisits.count(terrainKey(rideStart)),"measured traffic retained when returning to editor");
 g.brush=PowerPlant;g.editCells({rideStart+V{192,32}});
 g.brush=PowerLine;g.editCells({rideStart+V{160,32},rideStart+V{128,32},rideStart+V{96,32},rideStart+V{64,32}});
 g.brush=WaterPipe;g.editCells({rideStart+V{64,32}});
 g.me().p=rideStart;g.developZones();g.cityStats();
 check(g.buildingCount==1&&g.connectedBuildings[0]==1&&g.connectedBuildings[1]==0,"power reaches developed lots without connecting overlapping water lines");
 g.brush=PowerLine;g.editCells({rideStart+V{128,32}},true);g.cityStats();
 check(g.connectedBuildings[0]==0,"a cut line disconnects downstream buildings");
 g.editKey('u');g.cityStats();check(g.connectedBuildings[0]==1,"undo reconnects utility network");
 world.objects.clear();applyTerrain(world.objects);g.init();g.startEdit();
 g.camera=rideStart+V{160,0};g.mouse.at=center;V room=g.spot();
 g.pickBrush(SpriteCar);g.vehicleSprite=118;g.editCells({room+V{128,0}});
 check(g.draft.size()==1&&g.draft[0].type==SpriteCar&&g.draft[0].price==118,
  "the vehicle catalogue places the selected city sprite");
 origin();fill(buf.begin(),buf.end(),0);
 g.editZoom=0;g.chooseTool(EditPaint);g.brushRadius=0;
 brushFootprint(g,room);
 bool modelPreview=count_if(buf.begin(),buf.end(),[](U color){return color!=0&&color!=mint;})>100;
 check(modelPreview,"full-zoom vehicle brush previews the chosen sprite before placement");
 g.selected=0;
 g.editKey(editAdjustDown);
 check(g.draft[0].price==117,"the model inspector changes a selected vehicle");
 g.editKey('u');
 Prop placedSprite=g.draft[0];
 g.editKey('u');
 check(g.draft.empty(),"placing a city sprite is undoable");
 world.objects={placedSprite,{SpriteCar,room+V{192,0},0,51},
  {SpriteCar,room+V{256,0},0,11}};g.beginRidePreview();
 check(any_of(g.parking.begin(),g.parking.end(),[](const auto &v){
  return v.type==ParkedCar&&v.model==cityModelOffset+118;
 }),"a placed city sprite retains its model in playtest");
 check(any_of(g.parking.begin(),g.parking.end(),[](const auto &v){
  return v.type==ParkedPickup&&v.color==0xb84336&&v.model==cityModelOffset+51;
 })&&any_of(g.parking.begin(),g.parking.end(),[](const auto &v){
  return v.type==ParkedVan&&v.color==0xe6e5df&&v.model==cityModelOffset+11;
 }),"editor-placed pickups and vans retain their traffic classifications and colors");
 world.objects.clear();applyTerrain(world.objects);g.init();g.startEdit();
 g.camera=rideStart+V{160,0};g.mouse.at=center;
 auto studioClick=[&](int x,int y){
  Event click{};click.type=0x401;click.key=x;click.scan=1;memcpy(click.tail,&y,4);
  pointerEvent(g,click);click.type=0x402;pointerEvent(g,click);
 };
 g.pickBrush(SpriteCar);g.vehicleSprite=1;studioClick(800,411);draw(g);
 check(g.vehicleBrowser&&g.vehiclePage==0,"vehicle browser opens from the inspector");
 studioClick(701,429);check(g.vehiclePage==1,"vehicle browser pages through sprites");
 studioClick(220,140);
 check(!g.vehicleBrowser&&g.vehicleSprite==25&&g.draft.empty(),
  "choosing a sprite configures the brush without placing it");
 g.editCells({room+V{128,0}});studioClick(800,411);studioClick(324,140);
 check(g.draft.size()==1&&g.draft[0].price==26,"browser can change an existing placed vehicle");
 g.editKey('u');check(g.draft[0].price==25,"changing a placed vehicle through the browser is undoable");
 studioClick(800,411);g.editKey(27);
 check(!g.vehicleBrowser&&g.draft[0].price==25,"closing the browser leaves the selected vehicle unchanged");
 g.pickBrush(SpriteCar);g.vehicleSprite=118;studioClick(800,411);
 check(g.vehicleBrowser&&g.vehiclePage==4,"browser opens at the page containing the current model");
 studioClick(740,365);
 check(g.vehicleBrowser&&g.vehicleSprite==118&&g.draft.size()==1,
  "empty cells on the last page cannot select invalid models or paint the map");
 studioClick(532,365);
 check(!g.vehicleBrowser&&g.vehicleSprite==118,"the last available vehicle can be selected");
 g.editKey('u');g.pickBrush(LandPaint);
 for(int tab=0;tab<int(size(categories));tab++){
  studioClick(tab*tabWidth+30,20);draw(g);
  g.scrollPalette(100);draw(g);
 }
 studioClick(680,20);studioClick(44,95);studioClick(480,270);
 check(g.draft.size()==1&&g.draft.front().type==PlankFloor&&g.walk(room),"construction tab paints walkable flooring");
 studioClick(760,20);studioClick(78,85);studioClick(922,20);
 check(g.palette()==vector<int>{SofaSeat}&&g.draft.size()==1,"favorite catalogue filters without placing a prop");
 studioClick(43,95);studioClick(910,412);studioClick(762,436);studioClick(480,270);
 check(g.draft.size()==2&&g.activeProp().type==SofaSeat&&g.activeProp().owner==1&&g.activeProp().price==1,"inspector configures rotation and finish before placement");
 studioClick(938,436);studioClick(45,520);
 check(g.draft.size()==2&&g.draft.back().price==1,"toolbar undo reverses a single swatch change");
 studioClick(143,520);studioClick(30,54);for(char c:string("wall"))g.editKey(c);
 studioClick(44,95);studioClick(544,270);
 check(!g.typing&&g.brush==WallPanel&&!g.walk(room+V{64,0}),"clicking search result exits typing and paints a solid wall");
 studioClick(680,20);studioClick(136,211);studioClick(544,270);
 check(g.brush==DoorFrame&&g.walk(room+V{64,0}),"doorway replaces a wall and opens a walkable entrance");
 Canvas furnished;
 check(world.write(g.draft,file+".room")&&furnished.read(file+".room")&&furnished.objects.size()==3&&
  furnished.objects[1].type==SofaSeat&&furnished.objects[1].owner==1&&furnished.objects[1].price==9,"floor, colored furniture and doorway survive export");
 fs::remove(file+".room");fs::remove(tmp);
 studioClick(810,104);studioClick(480,270);
 g.editKey(1073741903);g.editKey(1073741903);
 check(g.editStatus=="CELL OCCUPIED"&&samePlace(g.activeProp().p,room+V{32,0},1),"furniture nudge stops before overwriting a doorway");
 g.mouse.at=center;g.editKey('d');
 check(g.draft.size()==4&&g.activeProp().price==9&&g.activeProp().owner==1&&samePlace(g.activeProp().p,room,1),"duplicate furniture preserves finish and facing");
 studioClick(803,353);studioClick(760,438);
 check(g.activeProp().price==9&&g.editStatus=="LAYER LOCKED","hidden prop is protected against inspector edits");
 studioClick(803,353);
 studioClick(910,523);draw(g);
 check(!g.view&&g.walk(room),"playtest button opens the furnished draft");
 g.startEdit();g.draft.clear();g.me().p=room+V{0,64};g.camera=room;
 for(V p:{room,room+V{160,0}}){
  g.draft.push_back({TileFloor,p});
  g.draft.push_back({SofaSeat,p});
  for(V d:directions)g.draft.push_back({d.y==1?DoorFrame:WallPanel,p+d*32});
 }
 g.draft.push_back({PlankFloor,room-V{96,0}});
 g.draft.push_back({RoadPaint,room+V{96,64}});
 g.pickBrush(PhoneBooth);applyTerrain(g.draft);g.editCells({g.me().p,room+V{160,64}});
 check(g.activeProp().price==6,"payphone defaults to blue");
 g.playDraft();g.camera=room;draw(g);
 auto roofPixel=[&](int dx){return buf[(H/2+4)*W+W/2+dx];};
 check(roofPixel(0)==0x995642&&roofPixel(160)==0x995642&&!g.roofAt(room-V{96,0}),"only enclosed buildings are roofed outside");
 run(.4,{0,-1});check(g.me().p.y>room.y+47,"walking alone cannot cross a closed doorway");
 action(g,'f');g.camera=room;draw(g);
 check(samePlace(g.me().p,room,1)&&roofPixel(0)!=0x995642&&roofPixel(160)==0x995642,"F reveals only the occupied building");
 action(g,'f');draw(g);check(roofPixel(0)==0x995642&&samePlace(g.me().p,room+V{0,64},1),"F restores the exterior roof on exit");
 action(g,'e');draw(g);check(g.phoneOpen,"E reaches the payphone operator");
 action(g,'1');check(!g.phoneOpen&&g.parking.size()==1&&g.parking[0].cab,"dispatch summons a temporary cab to a clear road");
 int cashBefore=g.me().money;action(g,'e');action(g,'3');g.me().p=room+V{160,64};action(g,'e');
 check(g.deliveryTo<0&&g.me().money==cashBefore+5,"second booth completes a courier call");
 run(12.1);check(g.ringing>=0&&g.deliveryTo<0,"nearby phone rings without starting a job");
 run(11);check(g.ringing<0&&g.deliveryTo<0,"unanswered call expires without assigning work");
 g.startEdit();check(g.walk(room+V{0,32})&&g.draft.size()==16,"return restores editable doors without saving the cab");
 {
  g.init();terrainOnly=true;g.view=0;imageGround={};imageMap={};referenceWater.clear();
  terrainImage={};world.objects.clear();
  V p=terrainWorld({8320,6144});
  roadPaths={{1,{p+V{-2000,0},p+V{2000,0}}},{1,{p+V{992,-1200},p+V{992,1200}}}};
  applyTerrain({});g.me().p=g.camera=p;g.mounted=-1;g.parking.clear();g.simulationSpeed=1;g.beginRidePreview();
  run(4);
  check(g.cityLive&&g.traffic.size()>3&&all_of(g.traffic.begin(),g.traffic.end(),
    [](const Game::TrafficAuto &c){return editedRoad(c.p);}),"traffic fills the drawn roads and stays on them");
  check(Game::followSpeed(200,200,30,.1)<150&&Game::followSpeed(100,200,1000,.1)>100,
   "drivers brake for a short gap and speed up on a clear road");
  check(!g.parking.empty(),"a car waits at the curb when play starts");
  g.me().p=g.parking[0].p;g.mounted=0;
  check(g.planRoute(p+V{992,900}),"a destination is routed along the roads");
  run(60);
  check(!g.autopilot&&(g.parking[0].p-(p+V{992,900})).len()<80,"autopilot drives around the turn and arrives");
  g.planRoute(p);g.driveTick({1,0},step);
  check(!g.autopilot,"steering takes the wheel back from autopilot");

  auto scene=[&](){
   g.beginRidePreview();g.traffic.clear();g.people.clear();g.populateAt=1e18;g.mounted=-1;
   g.me().p=g.camera=p;g.bag().coat=0;
   Game::Person person{};
   person.id=1;person.kind=Game::CallGirl;person.p=person.goal=p+V{30,0};
   g.people.push_back(person);
  };
  auto witness=[&](V at){
   Game::Person person{};
   person.id=2;person.kind=Game::CallGirl;person.p=person.goal=at;
   person.mobile=true;
   g.people.push_back(person);
  };
  scene();
  g.medicalCenters={p+V{300,0},p+V{1000,0}};g.health=100;g.me().money=600;
  unsigned seed=0;
  do{g.cityRng=seed++;}while(g.cityRoll()<.1);
  g.cityRng=seed-1;V nearest=g.dryGround(g.medicalCenters[0]+V{0,70});
  g.hitRay(p-V{100,0},p+V{100,0},0,100);
  check(g.rayHospitalPending==1&&g.rayDownUntil>g.s.time,"a nonfatal fast collision knocks Ray out before hospital recovery");
  g.s.time=g.rayDownUntil+.01;g.cityTick(0);
  check(g.rayHospitalPending==0&&g.health==100&&g.me().money==500&&(g.me().p-nearest).len()<1,
   "a knockout costs $100 and respawns Ray at the nearest hospital");
  scene();
  g.medicalCenters={p+V{300,0},p+V{1000,0}};g.health=10;g.me().money=600;
  nearest=g.dryGround(g.medicalCenters[0]+V{0,70});
  g.hitRay(p-V{100,0},p+V{100,0},0,100);
  check(g.rayHospitalPending==2,"a serious hit can kill Ray when his health is low");
  g.s.time=g.rayDownUntil+.01;g.cityTick(0);
  check(g.health==100&&g.me().money==100&&(g.me().p-nearest).len()<1,
   "death costs $500 and respawns Ray at the nearest hospital");
  scene();g.medicalCenters={p+V{300,0}};g.health=1;g.me().money=0;
  g.hitRay(p-V{100,0},p+V{100,0},0,100);g.s.time=g.rayDownUntil+.01;g.cityTick(0);
  check(g.me().money==0&&g.health==100,"hospital fees never put Ray into debt");
  scene();g.bag().carried&=~bit(Baton);g.people[0].weapon=Knife;action(g,'q');
  check(g.groundWeapons.size()==1&&g.groundWeapons[0].weapon==Knife,"armed people drop their weapon when killed");
  g.killPerson(g.people[0]);
  check(g.groundWeapons.size()==1,"a corpse cannot duplicate weapon drops");
  action(g,'f');
  check(g.groundWeapons.empty()&&g.belt().weapon==Knife&&g.carrying(Knife),"F chooses a nearby weapon instead of a vehicle");
  g.belt().weapon=Pistol;g.belt().rounds[Pistol]=2;g.belt().reserve[Pistol]=7;
  action(g,'j');
  check(!g.carrying(Pistol)&&g.belt().weapon==Fists&&g.groundWeapons.back().rounds==2,"J drops the equipped weapon and its ammunition");
  action(g,'f');
  check(g.carrying(Pistol)&&g.belt().rounds[Pistol]==2&&g.belt().reserve[Pistol]==7,"picking up a dropped gun does not create free ammunition");

  g.bag().owned|=bit(Snub);g.bag().carried|=bit(Snub);
  auto held=g.carriedWeapons();
  int pistolSlot=int(find(held.begin(),held.end(),Pistol)-held.begin());
  g.mouse.at=center+dir(pistolSlot*2*PI/int(held.size())-PI/2)*125.;
  action(g,9);g.selectWheel();g.holdWheel(false);
  check(!g.view&&!g.wheelTab&&gear[g.belt().weapon].group==Pistols,"holding and releasing Tab equips the pointed weapon");
  Event middle{};middle.type=0x401;middle.scan=2;middle.key=int(g.mouse.at.x);
  int wheelY=int(g.mouse.at.y);memcpy(middle.tail,&wheelY,4);pointerEvent(g,middle);
  middle.type=0x402;pointerEvent(g,middle);
  check(g.view==6&&g.wheelToggle,"a middle click keeps the weapon wheel open after release");
  Event scroll{};scroll.type=0x403;scroll.key=1;pointerEvent(g,scroll);
  int selected=g.hover;
  middle.type=0x401;middle.scan=1;pointerEvent(g,middle);
  check(!g.view&&!g.wheelToggle&&g.belt().weapon==selected,"scrolling then left-clicking equips without firing");
  g.clickWheel();int equipped=g.belt().weapon;action(g,27);
  check(!g.view&&!g.wheelToggle&&g.belt().weapon==equipped,"Esc cancels a toggled weapon wheel");
  g.groundWeapons.push_back({p,SMG});
  uint64_t full=g.bag().carried;
  check(g.pickWeapon()&&g.bag().carried==full&&g.groundWeapons.size()==1,"a full loadout refuses a third firearm without discarding equipment");
  g.parking.push_back({ParkedCar,p+V{48,0},0});g.storageVehicle=int(g.parking.size())-1;g.openStorage(1);
  check(g.storeWeapon(Knife)&&!g.carrying(Knife)&&g.parking.back().cargo.size()==1,
   "vehicle cargo stores a weapon and frees a loadout slot");
  check(g.takeStoredWeapon(0)&&g.carrying(Knife)&&g.parking.back().cargo.empty(),"vehicle cargo returns the stored weapon");
  g.belt().weapon=Pistol;g.me().money=0;
  check(!g.commissionGun(0)&&g.gunFinish[Pistol]==0,"gunsmith work fails explicitly when cash is insufficient");
  g.me().money=1000;
  check(g.commissionGun(0)&&g.commissionGun(3)&&g.me().money==675,"gunsmith finishes and parts charge their displayed prices");
  check(g.storeWeapon(Pistol)&&g.parking.back().cargo[0].finish==1&&g.parking.back().cargo[0].part==1,
   "vehicle cargo preserves special gun variants");
  check(g.takeStoredWeapon(0)&&g.gunFinish[Pistol]==1&&g.gunPart[Pistol]==1,
   "retrieving a special gun restores its finish and performance part");
  g.openStorage(3,g.streetKey(p));int beforePurchase=g.me().money;
  auto carried=g.carriedWeapons();int nonFists=int(carried.size())-1;g.storageRow=nonFists+2;g.chooseStorage();
  check(g.me().money==beforePurchase,"a gun-store purchase respects the carried firearm limit");
  g.view=0;

  scene();g.people.clear();g.me().a=0;draw(g);auto unlit=buf;action(g,'h');draw(g);
  int beamPixels=0;
  for(int y=260;y<280;y++)for(int x=510;x<620;x++)beamPixels+=buf[y*W+x]!=unlit[y*W+x];
  check(beamPixels>100,"the in-game flashlight illuminates the world rather than only changing its HUD");
  check(g.flashlightOn&&g.headlightsOn,"H toggles the flashlight on foot without changing headlights");
  origin(center-p);fill(buf.begin(),buf.end(),ink);auto dark=buf;playerLights(g);
  check(buf!=dark,"the flashlight renders an actual light beam");origin();
  g.parking.push_back({ParkedCar,p,0});g.mounted=int(g.parking.size())-1;action(g,'h');
  check(!g.headlightsOn&&g.flashlightOn,"H toggles headlights when driving instead of the flashlight");
  scene();g.people.clear();g.bag().carried|=bit(Grenade);g.belt().rounds[Grenade]=2;g.belt().reserve[Grenade]=0;
  g.mouse.at=center+V{200,0};g.belt().weapon=Pistol;action(g,'g');
  check(g.grenades.size()==1&&g.belt().rounds[Grenade]==1&&g.belt().weapon==Pistol,
   "G throws one carried grenade without replacing the equipped firearm");
  if(!g.grenades.empty()){
   V target=g.grenades[0].target;Game::Person victim{};victim.id=999;victim.kind=Game::Passerby;
   victim.p=victim.goal=target;g.people.push_back(victim);
   g.s.time+=2;g.grenadeTick();check(g.people[0].hp>0,"grenade damage waits for its fuse");
   g.s.time+=.6;g.grenadeTick();
   check(g.grenades.empty()&&g.people[0].hp==0&&g.casualties.size()==1,"grenade explosions damage nearby people and retain their bodies");
  }
  scene();g.people.clear();g.cops={{p+V{80,0},0,0,true,3}};g.streetStars=3;g.civicTick(1/60.);
  g.groundWeapons.push_back({p,SMG});action(g,'f');
  check(g.streetSurrenderAsked&&g.file().yielded&&g.groundWeapons.size()==1,
   "F prioritizes an active three-star surrender request over weapon pickup");
  run(3);
  check(g.arrestedUntil>g.s.time&&g.health==100,"surrendering leads to arrest without police killing the player");
  scene();g.people.clear();g.cops={{p+V{80,0},0,0,true,3}};g.streetStars=4;g.belt().weapon=Fists;g.civicTick(.25);
  action(g,'f');
  check(!g.streetSurrenderAsked&&!g.file().yielded&&g.cops[0].swat&&g.health==100,
   "four-star SWAT can pursue arrest without offering voluntary surrender or automatically shooting");

  scene();witness(p+V{0,120});g.people[1].mobile=false;g.booths.clear();
  action(g,'q');run(35);
  check(!g.feud&&g.reports.empty(),"a witness without a mobile or payphone cannot report a crime");
  scene();witness(p+V{0,120});g.people[1].mobile=false;
  g.booths.insert(g.streetKey(p+V{192,64}));action(g,'q');run(1);
  check(!g.feud&&!g.reports.empty()&&!g.reports[0].mobile&&g.reports[0].due<0&&
   (g.reports[0].caller-(p+V{0,120})).len()>0,"a witness physically walks to a public phone before reporting");
  run(40);
  check(g.feud,"a completed public-phone call passes on the observed description");
  scene();witness(p+V{0,120});g.people[1].mobile=false;
  g.booths.insert(g.streetKey(p+V{192,64}));action(g,'q');
  g.killPerson(g.people[1]);run(40);
  check(!g.feud,"a witness killed on the way to the phone cannot complete the call");
  scene();action(g,'q');run(90);
  check(none_of(g.people.begin(),g.people.end(),[](const Game::Person &person){return person.id==1&&person.hp>0;})&&
   !g.feud&&g.hunters.empty(),"an unseen killing leaves the crew with nothing");
  scene();action(g,'q');run(20);
  check(g.casualties.size()==1&&(g.casualties[0].p-(p+V{30,0})).len()<1&&!g.medical.active,
   "a body remains where it fell until a recovery crew arrives");
  run(50);
  check(g.casualties.empty(),"a morgue crew physically collects the body before removing it");
  run(60);
  check(!g.medical.active,"the recovery van completes delivery instead of returning to the crime scene");
  scene();g.injurePerson(g.people[0]);run(20);
  check(g.casualties.size()==1&&g.casualties[0].alive,"injured civilians wait for an ambulance rather than becoming blood puddles");
  scene();witness(p+V{0,120});action(g,'q');run(20);
  check(!g.feud,"word does not travel at once");
  run(15);
  check(g.feud&&g.hunters.empty()&&g.matches(),"a witness passes on the clothes, but nobody comes right away");
  g.bag().coat=1;
  check(!g.matches(),"changing clothes on foot throws the crew off");
  g.bag().coat=0;bool came=false;
  for(int i=0;i<60&&!came;i++){run(1);came=!g.hunters.empty();}
  check(came,"the crew eventually comes looking");
  scene();witness(p+V{0,700});g.people[1].sawAt=g.s.time;g.people[1].sawFrom=p+V{100,0};action(g,'q');run(35);
  check(g.feud,"someone who only saw the player arrive can still describe them");
  g.hunters.clear();g.hunters.push_back({p+V{30,0},p});g.hunters[0].boss=true;g.hunters[0].hp=1;
  g.me().p=p;action(g,'q');
  check(!g.feud&&g.feudOver&&g.hunters.empty(),"killing the boss ends the feud");
  g.openRouteMap();draw(g);check(g.view==3,"playtest opens a destination map");
  g.pickDestination(center);check(g.view==0&&g.hasDestination,"clicking the map sets a destination");

  V sea=p+V{0,2000};
  g.startEdit();g.pickBrush(DeepPaint);g.editCells({sea});g.pickBrush(ForestPaint);g.editCells({sea+V{32,0}});
  Canvas inks;string inkPath=file+".inks";
  check(!land(sea)&&land(sea+V{32,0})&&world.write(g.draft,inkPath)&&inks.read(inkPath,false)&&
   inks.image.get(terrainKey(sea))==DeepInk&&inks.image.get(terrainKey(sea+V{32,0}))==ForestInk,
   "new water stays water, new ground is walkable, and both survive a save");
  fs::remove(inkPath);

  countyBase=CountyBase::Reference;terrainImage={};roadPaths.clear();imageMap.width=imageMap.height=100;
  imageMap.pixels.assign(10000,0x07566f);referenceWater.assign(10000,1);applyTerrain({});
  g.overview();
  check(mapArea.w<100*imageScale+3000&&mapArea.h<100*imageScale+3000&&g.streetKey({100,100})<0&&g.streetKey(imageMapOrigin()+V{8,8})>=0&&g.editZoom<7,
   "the ocean around a reference map is trimmed to a thin rim");
  imageMap={};referenceWater.clear();applyTerrain({});
 }
 cout<<count-failed<<" / "<<count<<" checks passed"<<endl;return failed?1:0;
}
