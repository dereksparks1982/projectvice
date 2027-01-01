#pragma once

// Audio data is prepared before the callback starts.
struct Music {
 static constexpr int rate=44100;
 array<vector<int16_t>,2> tracks;
 atomic<int> selected{0};
 int playing=0;
 size_t cursor=0;

 bool loadTitle(const fs::path &path){
  tracks[0].clear();
  RWops *file=SDL_RWFromFile(path.string().c_str(),"rb");
  if(!file){cerr<<"Cannot open title music "<<path<<": "<<SDL_GetError()<<endl;return false;}
  Audio spec{};uint8_t *data=nullptr;U bytes=0;
  if(!SDL_LoadWAV_RW(file,1,&spec,&data,&bytes)){
   cerr<<"Cannot decode title music "<<path<<": "<<SDL_GetError()<<endl;return false;
  }
  if(spec.freq!=rate||spec.format!=0x8010||spec.channels!=2||bytes<4||bytes%4){
   cerr<<"Invalid title music format: "<<path<<endl;SDL_FreeWAV(data);return false;
  }
  auto *samples=reinterpret_cast<const int16_t*>(data);
  tracks[0].assign(samples,samples+bytes/sizeof(int16_t));
  SDL_FreeWAV(data);
  size_t frames=tracks[0].size()/2,fade=std::min<size_t>(rate*3/100,frames/2);
  for(size_t i=0;i<fade;i++)for(size_t channel=0;channel<2;channel++){
   tracks[0][i*2+channel]=int(tracks[0][i*2+channel])*int(i)/int(fade);
   size_t end=(frames-1-i)*2+channel;
   tracks[0][end]=int(tracks[0][end])*int(i)/int(fade);
  }
  return true;
 }
 bool prepare(){
  bool titleReady=loadTitle(fs::read_symlink("/proc/self/exe").parent_path()/"title.wav");
  constexpr int roots[4]={40,36,43,38};
  constexpr int driveLead[32]={76,79,83,86,83,79,76,79,72,76,79,83,79,76,74,76,
                               74,79,83,86,88,86,83,79,74,78,81,86,81,78,74,71};
  array<double,128> frequency{};
  for(int n=0;n<128;n++)frequency[n]=440.*pow(2.,(n-69)/12.);
  {
   double bpm=116.;
   int beats=64;
   size_t count=size_t(lround(beats*60./bpm*rate));
   auto &output=tracks[1];output.resize(count);
   unsigned noiseSeed=0x71245u;
   for(size_t i=0;i<count;i++){
    double t=double(i)/rate,beat=t*bpm/60.;
    int measure=int(beat/4)%4,quarter=int(beat),eighth=int(beat*2);
    double q=beat-floor(beat),e=beat*2-floor(beat*2);
    double beatSeconds=60./bpm;
    int root=roots[measure],arpNote=driveLead[eighth%32];
    if(int(beat/16)%2&&eighth%4==3)arpNote+=12;
    double bassPhase=2*PI*frequency[root]*t;
    double bass=(sin(bassPhase)+.3*sin(2*bassPhase))*exp(-2.2*q)*1050;
    double arpPhase=2*PI*frequency[arpNote]*t;
    double arp=(sin(arpPhase)+.28*sin(2*arpPhase)+.13*sin(3*arpPhase))*exp(-2.6*e)*750;
    int third=root+(measure==1||measure==2?4:3);
    double pad=0;
    for(int note:{root+12,third+12,root+19})
     pad+=sin(2*PI*frequency[note]*t)+.24*sin(2*PI*frequency[note]*1.003*t);
    double bar=beat/4-floor(beat/4);
    pad*=min(1.,bar*12)*min(1.,(1-bar)*12)*145;
    noiseSeed=noiseSeed*1664525u+1013904223u;
    double noise=(int(noiseSeed>>16)-32768)/32768.;
    double drumTime=q*beatSeconds;
    double kick=sin(2*PI*(48*drumTime+13*(1-exp(-28*drumTime))/28))*exp(-18*drumTime)*2100;
    double snare=(quarter%4==1||quarter%4==3)?noise*exp(-19*drumTime)*850:0;
    double hat=noise*exp(-65*(e*beatSeconds*.5))*180;
    double fade=min({1.,t/.03,(double(count-1-i)/rate)/.03});
    output[i]=int16_t(clamp(int((bass+arp+pad+kick+snare+hat)*fade),-12000,12000));
   }
  }
  return titleReady;
 }

 pair<int,int> sample(int selection){
  if(selection!=playing){playing=selection;cursor=0;}
  if(selection<1||selection>int(tracks.size())||tracks[selection-1].empty())return {};
  const auto &track=tracks[selection-1];
  if(selection==1){
   pair<int,int> result{int(track[cursor*2])*3/8,int(track[cursor*2+1])*3/8};
   if(++cursor==track.size()/2)cursor=0;
   return result;
  }
  int result=track[cursor++];
  if(cursor==track.size())cursor=0;
  return {result,result};
 }
} music;
