#pragma once
#define DR_WAV_IMPLEMENTATION
#include "../vendor/dr_libs/dr_wav.h"
#define DR_MP3_IMPLEMENTATION
#include "../vendor/dr_libs/dr_mp3.h"
#define DR_FLAC_IMPLEMENTATION
#include "../vendor/dr_libs/dr_flac.h"

// Decoding and file access stay on the main thread; the callback consumes PCM.
struct Radio {
 struct Station{string name;vector<fs::path> files;vector<double> lengths={};};
 struct Chunk{vector<int16_t> samples;};
 vector<Station> stations;
 atomic<bool> enabled{false},needChunk{false};
 atomic<int> volume{70};
 atomic<unsigned> generation{0};
 atomic<shared_ptr<const Chunk>> next;
 shared_ptr<const Chunk> playing;
 unsigned playingGeneration=0;
 size_t cursor=0,station=0,track=0;
 int gain=0,kind=0,channels=0,rate=0;
 drwav wav{};drmp3 mp3{};drflac *flac=nullptr;
 string error;
 // Every station has been on air since the game launched.
 chrono::steady_clock::time_point onAir=chrono::steady_clock::now();
 double airtime()const{return chrono::duration<double>(chrono::steady_clock::now()-onAir).count();}

 ~Radio(){close();}
 void close(){
  if(kind==1)drwav_uninit(&wav);
  else if(kind==2)drmp3_uninit(&mp3);
  else if(kind==3)drflac_close(flac);
  kind=0;flac=nullptr;
 }
 static string extension(const fs::path &path){
  string name=path.extension().string();
  for(char &c:name)c=char(tolower(static_cast<unsigned char>(c)));
  return name;
 }
 bool scan(const fs::path &root){
  stations.clear();error.clear();error_code ec;
  if(!fs::exists(root,ec)){if(ec){error=ec.message();cerr<<"Radio: "<<error<<'\n';return false;}return true;}
  unordered_map<string,vector<fs::path>> groups;
  fs::recursive_directory_iterator files(root,ec),end;
  for(;!ec&&files!=end;files.increment(ec)){
   if(!files->is_regular_file(ec))continue;
   string ext=extension(files->path());
   if(ext!=".wav"&&ext!=".mp3"&&ext!=".flac")continue;
   string name=fs::relative(files->path().parent_path(),root,ec).generic_string();
   if(name==".")name=root.filename().string();
   groups[name].push_back(files->path());
  }
  if(ec){error="CANNOT READ RADIO FOLDER / "+ec.message();cerr<<error<<'\n';return false;}
  for(auto &[name,tracks]:groups){sort(tracks.begin(),tracks.end());stations.push_back({name,move(tracks)});}
  sort(stations.begin(),stations.end(),[](const Station &a,const Station &b){return a.name<b.name;});
  return true;
 }
 bool open(){
  const auto &path=stations[station].files[track];string ext=extension(path);
  if(ext==".wav"&&drwav_init_file(&wav,path.string().c_str(),nullptr)){kind=1;channels=wav.channels;rate=wav.sampleRate;}
  else if(ext==".mp3"&&drmp3_init_file(&mp3,path.string().c_str(),nullptr)){kind=2;channels=mp3.channels;rate=mp3.sampleRate;}
  else if(ext==".flac"&&(flac=drflac_open_file(path.string().c_str(),nullptr))){kind=3;channels=flac->channels;rate=flac->sampleRate;}
  if(!kind||channels<1||channels>2||rate<8000||rate>192000){
   error="CANNOT DECODE RADIO TRACK / "+path.filename().string();
   cerr<<error<<'\n';close();return false;
  }
  return true;
 }
 // Tune in wherever the looping playlist has got to, not at its beginning.
 void joinBroadcast(){
  Station &now=stations[station];
  if(now.lengths.size()!=now.files.size()){
   now.lengths.clear();
   for(track=0;track<now.files.size();track++){
    double seconds=0;
    if(open()){
     uint64_t frames=kind==1?wav.totalPCMFrameCount:kind==2?drmp3_get_pcm_frame_count(&mp3):flac->totalPCMFrameCount;
     seconds=double(frames)/rate;close();
    }
    now.lengths.push_back(seconds);
   }
  }
  track=0;
  double total=0;for(double seconds:now.lengths)total+=seconds;
  if(total<=0)return;
  double at=fmod(airtime(),total);
  while(track+1<now.files.size()&&at>=now.lengths[track])at-=now.lengths[track++];
  if(!open())return;
  uint64_t frame=uint64_t(at*rate);
  if(kind==1)drwav_seek_to_pcm_frame(&wav,frame);
  else if(kind==2)drmp3_seek_to_pcm_frame(&mp3,frame);
  else drflac_seek_to_pcm_frame(flac,frame);
 }
 bool fill(){
  size_t attempts=stations[station].files.size()+1;
  while(attempts--){
   if(!kind&&!open()){track=(track+1)%stations[station].files.size();continue;}
   uint64_t frames=uint64_t(rate)*2;
   vector<int16_t> input(size_t(frames)*channels);
   if(kind==1)frames=drwav_read_pcm_frames_s16(&wav,frames,input.data());
   else if(kind==2)frames=drmp3_read_pcm_frames_s16(&mp3,frames,input.data());
   else frames=drflac_read_pcm_frames_s16(flac,frames,input.data());
   if(!frames){close();track=(track+1)%stations[station].files.size();continue;}
   size_t count=size_t(frames*Music::rate/rate);
   auto output=make_shared<Chunk>();output->samples.resize(count*2);
   for(size_t i=0;i<count;i++){
    double position=i*double(rate)/Music::rate;size_t a=min(size_t(position),size_t(frames)-1),b=min(a+1,size_t(frames)-1);
    for(int side=0;side<2;side++){
     int channel=channels==1?0:side;
     double sample=input[a*channels+channel]+(input[b*channels+channel]-input[a*channels+channel])*(position-a);
     output->samples[i*2+side]=int16_t(sample);
    }
   }
   if(!count)continue;
   next.store(move(output));return true;
  }
  error="NO PLAYABLE TRACKS IN RADIO STATION";cerr<<error<<'\n';return false;
 }
 int find(const string &name)const{
  for(size_t i=0;i<stations.size();i++)if(stations[i].name==name)return int(i);
  return -1;
 }
 bool start(size_t index){
  if(index>=stations.size()){error="NO CUSTOM RADIO STATIONS / ADD TRACKS TO radio/";return false;}
  enabled=false;close();next.store(nullptr);generation++;needChunk=false;station=index;track=0;
  joinBroadcast();error.clear();bool ready=fill();enabled=ready;return ready;
 }
 bool service(){
  if(next.load())return true;
  if(!needChunk.exchange(false))return true;
  if(stations.empty()||station>=stations.size())return false;
  if(!fill()){enabled=false;return false;}
  return true;
 }
 pair<int,int> sample(){
  bool on=enabled;
  if(!on&&!gain)return {};
  unsigned version=generation;
  if(version!=playingGeneration){playing.reset();cursor=0;gain=0;playingGeneration=version;}
  if(!playing||cursor>=playing->samples.size()/2){
   playing=next.exchange(nullptr);cursor=0;needChunk=true;
   if(!playing)return {};
  }
  gain=clamp(gain+(on?1:-1),0,Music::fadeFrames);
  int level=volume;
  pair<int,int> result{int(int64_t(playing->samples[cursor*2])*3*gain*level/(800*Music::fadeFrames)),
    int(int64_t(playing->samples[cursor*2+1])*3*gain*level/(800*Music::fadeFrames))};
  cursor++;return result;
 }
} radio;
