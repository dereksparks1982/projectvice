#pragma once
// Voices are pre-rendered. The callback only reads immutable PCM buffers
// and atomics, never Game, the filesystem or the synthesizer.
struct Voices {
 array<vector<int16_t>,LineCount> pcm;
 atomic<int> request{-1},left{0},right{0};
 unsigned previous=0;
 bool ready=false;
 bool load(){
  auto folder=fs::read_symlink("/proc/self/exe").parent_path();
  ifstream input(folder/"voices.pvs",ios::binary);
  char magic[4];if(!input.read(magic,4)||memcmp(magic,"PVS1",4))return false;
  for(auto &clip:pcm){
   uint32_t len=0;
   if(!input.read((char*)&len,4)||len<1000||len>140000)return false;
   clip.resize(len);if(!input.read((char*)clip.data(),len*2))return false;
  }
  return ready=true;
 }
 void mix(Game &g){
  if(!ready)return;
  auto &line=g.speech;V d=line.from-g.me().p;
  double volume=line.radio?.83:clamp(1.-d.len()/365.,0.,1.);
  if(!line.radio&&!g.clear(line.from,g.me().p))volume*=.24;
  if(g.quietVoices||line.left<=0||g.view)volume=0;
  double pan=line.radio?0:clamp(d.x/270.,-.85,.85);
  left=int(220*volume*min(1.,1.-pan));right=int(220*volume*min(1.,1.+pan));
  if(previous!=line.serial){previous=line.serial;request=line.id;}
 }
} voices;
