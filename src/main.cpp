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
template<class T> U fingerprint(const T &s,size_t n=sizeof(T)){
 auto ptr=reinterpret_cast<const unsigned char*>(&s);U a=2166136261u;
 for(size_t i=0;i<n;i++)a=(a^ptr[i])*16777619u;
 return a;
}
bool save(const Game &g,string path){
 error_code ec;fs::create_directories(fs::path(path).parent_path(),ec);if(ec)return false;
 ofstream f(path+".new",ios::binary|ios::trunc);U hash=fingerprint(g.s);
 f.write("VICE003",8);f.write((const char*)&hash,sizeof(hash));f.write((const char*)&g.s,sizeof(g.s));f.close();
 if(!f)return false;
 fs::rename(path+".new",path,ec);return !ec;
}
// The two previous Linux builds wrote their fixed arrays directly. Read
// into the old layout, verify its checksum, then extend the population.
bool migrate(ifstream &f,State &out,bool first,U sum){
 OldState a{};
 size_t bytes=first?offsetof(OldState,fight):offsetof(OldState,coast);
 f.read(reinterpret_cast<char*>(&a),bytes);
 if(!f||fingerprint(a,bytes)!=sum||a.count!=54)return false;
 Game g;auto &b=g.s;
 copy_n(a.h,2,b.h);copy_n(a.cars,a.count,b.cars);
 b.active=a.active;b.time=a.time;b.count=a.count;
 b.tow=a.tow;b.rider=a.rider;b.start=a.start;b.fare=a.fare;b.guest=a.guest;
 b.rides=a.rides;b.next=a.next;b.seed=a.seed;b.bell=a.bell;b.towAccel=a.towAccel;
 b.mystery=a.mystery;b.caller=a.caller;b.ringAt=a.ringAt;b.rumor=a.rumor;
 auto &v=b.fight;auto &o=a.fight;
 copy_n(o.heroes,2,v.heroes);copy_n(o.people,50,v.people);copy_n(o.body,64,v.body);
 copy_n(o.effects,128,v.effects);copy_n(o.drops,32,v.drops);copy_n(o.patrolHp,2,v.patrolHp);
 v.nextFx=o.nextFx;v.nextDrop=o.nextDrop;v.seed=o.seed;
 if(first)for(int i=0;i<50;i++)v.people[i].p=pedestrianPos(i,b.time);
 g.populate();b.coast.squall=b.time+155;
 out=b;return true;
}
bool loadSave(Game &g,string path){
 State s{};char version[8];U sum=0;ifstream f(path,ios::binary);
 f.read(version,8);f.read((char*)&sum,sizeof sum);if(!f)return false;
 bool first=!memcmp(version,"VICE001",8),old=first||!memcmp(version,"VICE002",8);
 if(old){
  if(!migrate(f,s,first,sum))return false;
 }else{
  if(memcmp(version,"VICE003",8))return false;
  f.read(reinterpret_cast<char*>(&s),sizeof s);
  if(!f||fingerprint(s)!=sum)return false;
 }
 if(s.count!=g.s.count||s.active<0||s.active>1||s.coast.stage<0||s.coast.stage>4)return false;
 for(int id=0;id<2;id++){
  auto &h=s.h[id];auto &a=s.coast.trip[id];
  if(h.car>=s.count||h.car< -1||h.job< -1||h.job>=stops||a.boat< -1||a.boat>=docks)return false;
  if(a.rob< -1||a.rob>=pumps||a.race<0||a.race>=int(size(racePath)))return false;
  if(a.boat<0?(!land(h.p)&&s.fight.heroes[id].dead<=0):(h.car>=0||!navigable(h.p)))return false;
 }
 for(auto &n:s.coast.local)if(n.target< -1||n.target>1||n.gun<0||n.gun>=Arms)return false;
 if((s.guest>=0&&s.fare<0)||s.fare< -1||s.fare>=stops||s.rider>1||s.guest>1||(s.tow==2&&s.rider<0))return false;
 for(auto &a:s.fight.heroes)if(a.weapon<0||a.weapon>=Arms||a.hp<0||a.hp>100)return false;
 if(s.fight.nextDrop<0||s.fight.nextFx<0)return false;
 for(auto &d:s.fight.drops)if(d.item<0||d.item>=Arms)return false;
 g.mouse.cancel();g.s=s;g.camera=g.focus();g.view=0;return true;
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
 if(kind>=5)sample+=(noise*.69+sin(t*2*PI*(kind==7?75:154))*.5)*(kind==6?2450:5600)*exp(-(kind==7?13:26)*t);
 else sample+=(kind==4?noise:sin(t*2*PI*freq))*2550*exp(-14*t);}
 dest[i]=mute?0:int16_t(sample);
 }
}
void action(Game&g,int key){
 if(key==27||key=='e'||key=='m'||key=='p'||key=='g'||key=='f')g.mouse.cancel();
 if(key==27){g.view=g.view?0:1;return;}
 if(g.view==1&&key=='n'){g.view=5;return;}
 if(g.view==5){if(key==13)g.init(time(nullptr));return;}
 if(g.view==7){g.purchase(key);return;}
 if(g.belt().dead>0&&g.view==0)return;
 if(g.view==6){if(key=='q'||key==13)g.wheel();return;}
 if(key=='v'){g.muted=!g.muted;g.note(g.muted?"SOUND OFF":"SOUND ON");return;}
 if(g.view==4){if(key==' ')g.activity();return;}
 if(key=='m'){g.view=g.view==3?0:3;return;}
 if(key=='p'){g.view=g.view==2?0:2;g.tone=1;return;}
 if(g.view==3){
  if(key=='+'||key=='='||key=='-')g.mapScale=clamp(g.mapScale+(key=='-'?-1:1),0,3);
  if(key=='h'){g.trip().pin=stations[g.closestPump()].pump();g.view=0;}
  if(key=='c')g.trip().pin={};
  return;
 }
 if(g.view==2){
  if(key=='5'){g.dispatch();return;}
  switch(key){
   case '1':g.job();break;case '2':g.taxi();break;case '3':g.view=3;break;
   case '4':{auto &h=g.other();g.view=0;g.note(names[1-g.s.active]+"   /   "+region(h.p)+"   /   "+g.occupation(1-g.s.active));break;}
  }return;
 }
 if(g.view==1&&key=='r'){
  if(g.me().car>=0)g.car().v=0;
  if(g.afloat()){g.boat().v=0;g.trip().boat=-1;}
  g.cancelHold();g.trip().race=0;
  g.me().car=-1;g.me().p=g.s.active?V{6330,878}:V{1200,870};g.camera=g.focus();g.view=0;
  g.note("BACK HOME");return;
 }
 if(g.view!=0)return;
 if(key==9)g.switchTo();
 if(key=='e')g.enter();
 if(key=='g'&&!g.afloat())g.interact();
 if(key=='h')g.roadside();
 if(key=='b')g.repair();
 if(key=='t')g.raceAction();
 if(key=='f')g.secondaryAction();
 if(key=='q')g.wheel();
 if(key=='r')g.reload();
 if(key==' '&&g.me().car<0&&g.belt().evade<=-.55)g.belt().evade=.18;
 if(key==' ')g.tone=2;
}
void capture(Game&g,string name){
 draw(g);ofstream f(name+".ppm",ios::binary);f<<"P6\n960 540\n255\n";for(auto x:buf){f.put(x>>16);f.put(x>>8);f.put(x);}
}
void pointerEvent(Game&g,const Event& ev){
 if(ev.type==0x403){
  int n=clamp<int>(ev.key,-Arms,Arms);
  if(ev.tail[0])n=-n;
  if(g.view==3)g.mapScale=clamp(g.mapScale+n,0,3);
  else if(n)g.cycle(-n);
  return;
 }
 if(ev.type<0x400||ev.type>0x402)return;
 int y=0;memcpy(&y,ev.tail,4);g.mouse.at={double(ev.key),double(y)};
 if(g.view==3&&ev.type==0x401){pinMap(g,ev.scan&255);return;}
 if(g.view==6){chooseUnder(g,ev.type==0x401&&ev.scan%256==1);return;}
 if(ev.type!=0x400){
  int button=ev.scan&255;
  if(button==1||button==3)g.press(button==3,ev.type==0x401);
 }
}
#include "tests.hpp"
int run(bool smoke){
 if(SDL_Init(0x20|0x4000)!=0){cerr<<SDL_GetError()<<endl;return 1;}
 Window *window=SDL_CreateWindow("Project Vice  /  Pen City 1976  /  v0.0.3",0x2fff0000,0x2fff0000,1152,648,0x20|(smoke?8:4));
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
 if(!smoke&&fs::exists(pathName())){
  if(!loadSave(g,pathName())){
   cerr<<"Could not read "<<pathName()<<". Save left intact."<<endl;
   if(audio)SDL_CloseAudio();
   SDL_DestroyTexture(tex);SDL_DestroyRenderer(renderer);SDL_DestroyWindow(window);SDL_Quit();return 6;
  }
  ifstream slot(pathName(),ios::binary);char version[8]{};slot.read(version,8);
  if(memcmp(version,"VICE003",8)){
   error_code ec;fs::copy_file(pathName(),pathName()+".pre003",fs::copy_options::skip_existing,ec);
   if(ec){cerr<<"Unable to back up older slot"<<endl;return 6;}
  }
  g.note("WELCOME BACK   /   "+names[g.s.active],2);
 }
 bool loop=true,full=false;int frames=0;auto before=steady_clock::now();double lag=0;
 int result=0;
 while(loop){
  auto t=steady_clock::now();lag+=min(.1,duration<double>(t-before).count());before=t;
  int rawx=0,rawy=0;float mx=0,my=0;
  SDL_GetMouseState(&rawx,&rawy);SDL_RenderWindowToLogical(renderer,rawx,rawy,&mx,&my);
  g.mouse.at={mx,my};
  if(smoke&&frames==8){
   // Feed window pixels through SDL's own logical scaling and event queue.
   Event wheel{};wheel.type=0x403;wheel.key=-Pistol;
   Event click{};click.type=0x401;click.window=SDL_GetWindowID(window);click.scan=1;click.key=900;int y=420;memcpy(click.tail,&y,4);
   if(SDL_PushEvent(&wheel)!=1||SDL_PushEvent(&click)!=1)result=7;
   // The event filter scales queued coordinates in place. Release is a
   // second raw event at the same window position, not a re-scaled press.
   click.type=0x402;click.key=900;memcpy(click.tail,&y,4);
   if(SDL_PushEvent(&click)!=1)result=7;
  }
  Event ev{};
  while(SDL_PollEvent(&ev)){
   if(ev.type==0x100)loop=false;
   if(ev.type==0x200&&ev.state==13&&!smoke){g.view=1;g.mouse.cancel();}
   if(ev.type>=0x400&&ev.type<=0x403){pointerEvent(g,ev);continue;}
   if(ev.type!=0x300||ev.repeat)continue;
   if(ev.scan==68){full=!full;SDL_SetWindowFullscreen(window,full?0x1001:0);continue;}
   if(ev.scan==62&&!smoke){g.mouse.cancel();g.note(save(g,pathName())?"GAME SAVED":"SAVE FAILED");g.view=0;continue;}
   if(ev.scan==66&&!smoke){g.note(loadSave(g,pathName())?"GAME LOADED":"NO VALID SAVE");g.view=0;continue;}
   if(g.view==1&&ev.key=='q'){loop=false;break;}
   action(g,ev.key);
  }
  if(smoke&&frames==8){
   float x,y;SDL_RenderWindowToLogical(renderer,900,420,&x,&y);
   if(g.belt().weapon!=Pistol||g.belt().shots!=1||g.mouse.held||(g.mouse.at-V{x,y}).len()>2){
    cerr<<"SDL mouse check failed: "<<g.mouse.at.x<<","<<g.mouse.at.y<<" expected "<<x<<","<<y<<endl;
    result=7;
   }else cout<<"SDL wheel, click, release and scaled aim passed"<<endl;
  }
  const uint8_t*k=SDL_GetKeyboardState(nullptr);
  Controls c{(k[7]||k[79])-(k[4]||k[80]),(k[22]||k[81])-(k[26]||k[82]),(k[225]||k[229]||((g.me().car>=0||g.afloat())&&k[44]))};
  if(smoke){lag=step;if(frames==40)action(g,'e');if(frames==60)action(g,9);if(frames==90)action(g,'m');}
  while(lag>=step){g.update(c,step);lag-=step;}
  if(g.tone){fx=g.tone;g.tone=0;}
  silent=g.muted||g.view==1;siren=g.me().heat>0;motor=g.afloat()?int(abs(g.boat().v)+1):g.me().car<0||!g.s.coast.fuel[g.me().car]?0:int(abs(g.car().v)+1);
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
 if(cmd=="--version"){cout<<"Project Vice v0.0.3"<<endl;return 0;}
 if(cmd=="--test")return tests(false);
 if(cmd=="--screens")return tests(true);
 if(cmd=="--smoke"){setenv("SDL_VIDEODRIVER","dummy",1);setenv("SDL_AUDIODRIVER","dummy",1);return run(true);}
 if(!cmd.empty()){cerr<<"Options: --version --test --smoke --screens\n";return 1;}
 return run(false);
}
