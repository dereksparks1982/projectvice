#include "platform.hpp"
#include "paint.hpp"
#include "world.hpp"
#include "game.hpp"
#include "ui.hpp"
#include <atomic>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <ctime>

using namespace std::chrono;
constexpr double step=1./60;
namespace fs=std::filesystem;
string pathName(){
 const char* dir=getenv("XDG_DATA_HOME"),*home=getenv("HOME");
 if(dir&&*dir)return string(dir)+"/projectvice/slot01.pv";
 return (home?string(home)+"/.local/share/":string("./"))+"projectvice/slot01.pv";
}
U fingerprint(const State &s){
 auto ptr=reinterpret_cast<const unsigned char*>(&s);U a=2166136261u;
 for(size_t i=0;i<sizeof(s);i++)a=(a^ptr[i])*16777619u;
 return a;
}
bool save(const Game &g,string path){
 error_code ec;fs::create_directories(fs::path(path).parent_path(),ec);if(ec)return false;
 ofstream f(path+".new",ios::binary|ios::trunc);U hash=fingerprint(g.s);
 f.write("VICE001",8);f.write((const char*)&hash,sizeof(hash));f.write((const char*)&g.s,sizeof(g.s));f.close();
 if(!f)return false;
 fs::rename(path+".new",path,ec);return !ec;
}
bool loadSave(Game &g,string path){
 State s{};char version[8];U sum=0;ifstream f(path,ios::binary);
 f.read(version,8);f.read((char*)&sum,sizeof sum);f.read((char*)&s,sizeof(s));
 if(!f||memcmp(version,"VICE001",8)||sum!=fingerprint(s)||s.count!=g.s.count||s.active<0||s.active>1)return false;
 for(auto &h:s.h)if(h.car>=s.count||h.car< -1||h.job< -1||h.job>4||!land(h.p))return false;
 if(s.fare< -1||s.fare>4||s.rider>1||s.guest>1||(s.tow==2&&s.rider<0))return false;
 g.s=s;g.camera=g.focus();g.view=0;return true;
}
atomic<int> fx{},motor{};atomic<bool> siren{},silent{};
void sound(void*,uint8_t* data,int n){
 static int tick=0,kind=0;static unsigned k=0,rand=387;static double phase=0;
 if(int t=fx.exchange(0)){tick=0;kind=t;}
 auto* dest=(int16_t*)data;int engine=motor;bool police=siren,mute=silent;
 for(int i=0;i<n/2;i++,k++){
 double sample=0;
 rand=rand*1664525u+1013904223u;
 double noise=(int(rand>>16)-32768)/32768.;
 if(engine){
 phase+=2*PI*(50+engine*.32)/44100.;
 sample+=810*sin(phase)+335*sin(phase*2)+135*noise;}
 if(police)sample+=480*sin(k*.102+240*sin(k*.00019));
 if(kind&&tick<9500){
 double t=tick/44100.;tick++;
 double freq=kind==1?780:kind==2?132:kind==3?(tick<4200?440:660):78;
 sample+=(kind==4?noise:sin(t*2*PI*freq))*2550*exp(-14*t);}
 dest[i]=mute?0:int16_t(sample);
 }
}
void action(Game&g,int key){
 if(key==27){g.view=g.view?0:1;return;}
 if(g.view==1&&key=='n'){g.view=5;return;}
 if(g.view==5){if(key==13)g.init(time(nullptr));return;}
 if(key=='v'){g.muted=!g.muted;g.note(g.muted?"SOUND OFF":"SOUND ON");return;}
 if(g.view==4){if(key==' ')g.activity();return;}
 if(key=='m'){g.view=g.view==3?0:3;return;}
 if(key=='p'){g.view=g.view==2?0:2;g.tone=1;return;}
 if(g.view==2){
  switch(key){
   case '1':g.job();break;case '2':g.taxi();break;case '3':g.view=3;break;
   case '4':{auto &h=g.other();g.view=0;g.note(names[1-g.s.active]+"   /   "+region(h.p)+"   /   "+g.occupation(1-g.s.active));break;}
  }return;
 }
 if(g.view==1&&key=='r'){
  if(g.me().car>=0)g.car().v=0;
  g.me().car=-1;g.me().p=g.s.active?V{6330,878}:V{1200,870};g.camera=g.focus();g.view=0;
  g.note("BACK HOME");return;
 }
 if(g.view!=0)return;
 if(key==9)g.switchTo();
 if(key=='e')g.enter();
 if(key=='g')g.interact();
 if(key==' ')g.tone=2;
}
void capture(Game&g,string name){
 draw(g);ofstream f(name+".ppm",ios::binary);f<<"P6\n960 540\n255\n";for(auto x:buf){f.put(x>>16);f.put(x>>8);f.put(x);}
}
#include "tests.hpp"
int run(bool smoke){
 if(SDL_Init(0x20|0x4000)!=0){cerr<<SDL_GetError()<<endl;return 1;}
 Window *window=SDL_CreateWindow("Project Vice  /  Pen City 1976  /  v0.0.1",0x2fff0000,0x2fff0000,1152,648,0x20|(smoke?8:4));
 if(!window){cerr<<SDL_GetError()<<endl;SDL_Quit();return 2;}
 SDL_SetWindowMinimumSize(window,768,432);
 auto renderer=SDL_CreateRenderer(window,-1,6);if(!renderer)renderer=SDL_CreateRenderer(window,-1,1);
 if(!renderer){cerr<<SDL_GetError()<<endl;SDL_Quit();return 3;}
 SDL_RenderSetLogicalSize(renderer,W,H);
 auto tex=SDL_CreateTexture(renderer,0x16161804,1,W,H);
 if(!tex){cerr<<SDL_GetError()<<endl;SDL_Quit();return 4;}
 SDL_ShowCursor(0);Audio spec{44100,0x8010,1,0,1024,0,0,sound,nullptr};
 bool audio=!SDL_InitSubSystem(0x10)&&!SDL_OpenAudio(&spec,nullptr);if(audio)SDL_PauseAudio(0);
 Game g;g.init(time(nullptr));
 if(!smoke&&loadSave(g,pathName()))g.note("WELCOME BACK   /   "+names[g.s.active],2);
 bool loop=true,full=false;int frames=0;auto before=steady_clock::now();double lag=0;
 int result=0;
 while(loop){
  auto t=steady_clock::now();lag+=min(.1,duration<double>(t-before).count());before=t;
  Event ev{};
  while(SDL_PollEvent(&ev)){
   if(ev.type==0x100)loop=false;
   if(ev.type==0x200&&ev.state==13&&!smoke)g.view=1;
   if(ev.type!=0x300||ev.repeat)continue;
   if(ev.scan==68){full=!full;SDL_SetWindowFullscreen(window,full?0x1001:0);continue;}
   if(ev.scan==62&&!smoke){g.note(save(g,pathName())?"GAME SAVED":"SAVE FAILED");g.view=0;continue;}
   if(ev.scan==66&&!smoke){g.note(loadSave(g,pathName())?"GAME LOADED":"NO VALID SAVE");g.view=0;continue;}
   if(g.view==1&&ev.key=='q'){loop=false;break;}
   action(g,ev.key);
  }
  const uint8_t*k=SDL_GetKeyboardState(nullptr);
  Controls c{(k[7]||k[79])-(k[4]||k[80]),(k[22]||k[81])-(k[26]||k[82]),(k[225]||k[229]||(g.me().car>=0&&k[44]))};
  if(smoke){lag=step;if(frames==40)action(g,'e');if(frames==60)action(g,9);if(frames==90)action(g,'m');}
  while(lag>=step){g.update(c,step);lag-=step;}
  if(g.tone){fx=g.tone;g.tone=0;}
  silent=g.muted||g.view==1;siren=g.me().heat>0;motor=g.me().car<0?0:int(abs(g.car().v)+1);
  draw(g);
  if(SDL_UpdateTexture(tex,nullptr,buf.data(),W*4)||SDL_RenderClear(renderer)||SDL_RenderCopy(renderer,tex,nullptr,nullptr)){cerr<<SDL_GetError()<<endl;result=5;break;}
  SDL_RenderPresent(renderer);
  if(smoke){if(++frames>=120)loop=false;}
  else this_thread::sleep_until(t+microseconds(16000));
 }
 if(!smoke&&!save(g,pathName())){cerr<<"Cannot save to "<<pathName()<<endl;result=6;}
 if(audio)SDL_CloseAudio();
 SDL_DestroyTexture(tex);SDL_DestroyRenderer(renderer);SDL_DestroyWindow(window);SDL_Quit();
 if(smoke)cout<<frames<<" frames, audio "<<audio<<endl;
 return result;
}
int main(int argc,char**argv){
 setup();
 string cmd=argc>1?argv[1]:"";
 if(cmd=="--version"){cout<<"Project Vice v0.0.1"<<endl;return 0;}
 if(cmd=="--test")return tests(false);
 if(cmd=="--screens")return tests(true);
 if(cmd=="--smoke"){setenv("SDL_VIDEODRIVER","dummy",1);setenv("SDL_AUDIODRIVER","dummy",1);return run(true);}
 if(!cmd.empty()){cerr<<"Options: --version --test --smoke --screens\n";return 1;}
 return run(false);
}
