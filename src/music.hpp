#pragma once

// Audio data is prepared before the callback starts.
struct Music {
 static constexpr int rate=44100,fadeFrames=rate/4;
 enum Track {Off,Title,City,Country,Swamp,Island};
 array<vector<int16_t>,5> tracks;
 atomic<int> selected{Off};
 int playing=Off,gain=0;
 size_t cursor=0;

 bool loadTrack(Track track,const fs::path &path){
  auto &output=tracks[track-1];output.clear();
  RWops *file=SDL_RWFromFile(path.string().c_str(),"rb");
  if(!file){cerr<<"Cannot open music "<<path<<": "<<SDL_GetError()<<endl;return false;}
  Audio spec{};uint8_t *data=nullptr;U bytes=0;
  if(!SDL_LoadWAV_RW(file,1,&spec,&data,&bytes)){
   cerr<<"Cannot decode music "<<path<<": "<<SDL_GetError()<<endl;return false;
  }
  if(spec.freq!=rate||spec.format!=0x8010||spec.channels!=2||bytes<4||bytes%4){
   cerr<<"Invalid music format: "<<path<<endl;SDL_FreeWAV(data);return false;
  }
  auto *samples=reinterpret_cast<const int16_t*>(data);
  output.assign(samples,samples+bytes/sizeof(int16_t));
  SDL_FreeWAV(data);
  size_t frames=output.size()/2,fade=std::min<size_t>(rate*3/100,frames/2);
  for(size_t i=0;i<fade;i++)for(size_t channel=0;channel<2;channel++){
   output[i*2+channel]=int(output[i*2+channel])*int(i)/int(fade);
   size_t end=(frames-1-i)*2+channel;
   output[end]=int(output[end])*int(i)/int(fade);
  }
  return true;
 }
 bool prepare(){
  const fs::path dir=fs::read_symlink("/proc/self/exe").parent_path();
  bool titleReady=loadTrack(Title,dir/"title.wav");
  loadTrack(City,dir/"city.wav");
  loadTrack(Country,dir/"country.wav");
  loadTrack(Swamp,dir/"swamp.wav");
  loadTrack(Island,dir/"island.wav");
  return titleReady;
 }
 bool available(int track)const{
  return track>=Title&&track<=Island&&!tracks[track-1].empty();
 }
 pair<int,int> sample(int selection){
  if(selection!=playing&&gain==0){playing=selection;cursor=0;}
  if(!available(playing)){playing=Off;gain=0;return {};}
  if(selection!=playing)--gain;
  else if(gain<fadeFrames)++gain;
  const auto &track=tracks[playing-1];
  pair<int,int> result{int(track[cursor*2])*3*gain/(8*fadeFrames),
                       int(track[cursor*2+1])*3*gain/(8*fadeFrames)};
  if(++cursor==track.size()/2)cursor=0;
  return result;
 }
} music;

// Area music plays on arrival, then leaves long quiet stretches.
struct AmbientMusic{
 static constexpr double length=75,every=330;
 int track=0;
 double since=0;
 bool plays(int next,double now){
  if(next!=track||now<since||now>=since+every){track=next;since=now;}
  return now<since+length;
 }
};
Music::Track regionalMusic(V p){
 if(worldWiped)return Music::City;
 if(terrainOnly&&countyBase==CountyBase::Reference&&!imageMap.pixels.empty()){
  V q=(p-imageMapOrigin())*(1./imageScale);
  if(q.y>=640)return Music::Island;
  if(q.x>=145&&q.x<300&&q.y>=160&&q.y<320)return Music::Country;
  if(q.x<610&&q.y>=275&&q.y<620)return Music::Swamp;
  return Music::City;
 }
 if(terrainOnly)p=terrainSource(p);
 if(ruralTownAt(p))return Music::Country;
 if(p.y>=19750)return Music::Island;
 if(p.y>=11500&&p.x<10100)return Music::Swamp;
 return Music::City;
}
int nextMusicOverride(int current){
 return current==0?Music::City:current==Music::Island?0:current+1;
}
