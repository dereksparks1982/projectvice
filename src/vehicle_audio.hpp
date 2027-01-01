#pragma once

struct VehicleAudio {
 vector<int16_t> engine,police;
 double engineCursor=0,sirenCursor=0,engineGain=0,sirenGain=0;
 atomic<int> engineSpeed{0},engineLevel{0},sirenLevel{0};

 bool load(vector<int16_t> &samples,const fs::path &path){
  RWops *file=SDL_RWFromFile(path.string().c_str(),"rb");
  if(!file){cerr<<"Cannot open vehicle sound "<<path<<": "<<SDL_GetError()<<endl;return false;}
  Audio spec{};uint8_t *data=nullptr;U bytes=0;
  if(!SDL_LoadWAV_RW(file,1,&spec,&data,&bytes)){
   cerr<<"Cannot decode vehicle sound "<<path<<": "<<SDL_GetError()<<endl;return false;
  }
  bool valid=spec.freq==44100&&spec.format==0x8010&&spec.channels==1&&bytes>=4&&bytes%2==0;
  if(valid){auto *pcm=reinterpret_cast<const int16_t*>(data);samples.assign(pcm,pcm+bytes/2);}
  else cerr<<"Invalid vehicle sound format: "<<path<<endl;
  SDL_FreeWAV(data);return valid;
 }
 bool prepare(const fs::path &dir){
  bool motor=load(engine,dir/"engine-v8.wav");
  bool siren=load(police,dir/"police-siren.wav");
  return motor&&siren;
 }
 static double loop(const vector<int16_t> &samples,double &cursor,double rate){
  if(samples.empty())return 0;
  size_t i=size_t(cursor),next=(i+1)%samples.size();
  double sample=samples[i]+(samples[next]-samples[i])*(cursor-i);
  cursor+=rate;
  if(cursor>=samples.size())cursor=fmod(cursor,double(samples.size()));
  return sample;
 }
 int sample(){
  double targetEngine=engineLevel.load()/1000.,targetSiren=sirenLevel.load()/1000.;
  engineGain+=(targetEngine-engineGain)*.001;
  sirenGain+=(targetSiren-sirenGain)*.001;
  double rate=.85+clamp(engineSpeed.load(),0,300)*1.5/300.;
  return int(loop(engine,engineCursor,rate)*engineGain*.19+
             loop(police,sirenCursor,1)*sirenGain*.16);
 }
} vehicleAudio;

struct VehicleSoundState {int speed=0,engine=0,siren=0;};
VehicleSoundState vehicleSoundState(Game &g,bool gameplay){
 VehicleSoundState result;
 if(!gameplay)return result;
 V listener=g.me().p;
 auto level=[&](V p,double radius){return int(clamp(1.-(p-listener).len()/radius,0.,1.)*1000);};
 auto hearEngine=[&](V p,double speed){
  int strength=level(p,650);
  if(strength>result.engine){result.engine=strength;result.speed=int(clamp(abs(speed),0.,300.));}
 };
 if(terrainOnly){
  if(g.mounted>=0&&g.mounted<int(g.parking.size())&&g.parking[g.mounted].hp>0)
   hearEngine(g.parking[g.mounted].p,g.parking[g.mounted].speed);
  for(auto &car:g.traffic)if(car.hp>0)hearEngine(car.p,car.v);
  for(auto &cop:g.cops)if(!cop.foot&&cop.hp>0){
   hearEngine(cop.p,120);
   result.siren=max(result.siren,level(cop.p,1600));
  }
  if(g.chapter==Game::Chase||g.chapter==Game::Roadblock)
   for(auto &car:g.parking)if(car.barricade&&car.hp>0)
    result.siren=max(result.siren,level(car.p,1600));
 }else{
  if(g.me().car>=0&&g.me().car<g.s.count)hearEngine(g.car().p,g.car().v);
  for(int i=0;i<g.s.count;i++)if(g.s.cars[i].traffic)hearEngine(g.s.cars[i].p,g.s.cars[i].v);
  for(auto &cop:g.s.county.unit)if(cop.absent<=0&&!cop.walking&&cop.who>=0){
   hearEngine(cop.car,120);
   result.siren=max(result.siren,level(cop.car,1600));
  }
 }
 return result;
}
