#include "platform.hpp"
#include "paint.hpp"
#include "world.hpp"
#include <clipper2/clipper.core.h>
string worldName(CountyBase base=countyBase);
#include "game.hpp"
#include "ui.hpp"
#include "../vendor/tracy/public/tracy/Tracy.hpp"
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
 if(dir&&*dir)return string(dir)+"/projectvice/sunshine13.pv";
 return (home?string(home)+"/.local/share/":string("./"))+"projectvice/sunshine13.pv";
}
string worldName(CountyBase base){
 fs::path p(pathName());
 return (p.parent_path()/(base==CountyBase::Reference?"terrain.large.world":"terrain.classic.world")).string();
}
bool preservePreviousWorld(){
 fs::path directory=fs::path(pathName()).parent_path();
 fs::path old=directory/"terrain.world",classic=directory/"terrain.classic.world";
 error_code ec;
 if(!fs::exists(old,ec)||ec||fs::exists(classic,ec))return !ec;
 fs::create_directories(directory,ec);if(ec)return false;
 fs::copy_file(old,classic,fs::copy_options::none,ec);
 return !ec;
}
template<class T> U fingerprint(const T &s,size_t n=sizeof(T)){
 auto ptr=reinterpret_cast<const unsigned char*>(&s);U a=2166136261u;
 for(size_t i=0;i<n;i++)a=(a^ptr[i])*16777619u;
 return a;
}
bool save(const Game &g,string path){
 const State &state=g.held?*g.held:g.s;
 error_code ec;fs::create_directories(fs::path(path).parent_path(),ec);if(ec)return false;
 if(fs::exists(path,ec)){
  fs::copy_file(path,path+".bak",fs::copy_options::overwrite_existing,ec);
  if(ec)return false;
 }
 ofstream f(path+".new",ios::binary|ios::trunc);U hash=fingerprint(state),size=sizeof(state);
 f.write("PEN7711",8);f.write((const char*)&size,sizeof(size));f.write((const char*)&hash,sizeof(hash));f.write((const char*)&state,sizeof(state));f.close();
 if(!f)return false;
 fs::rename(path+".new",path,ec);return !ec;
}
#include "slots.hpp"
bool loadSave(Game &g,string path){
 State s{};char version[8];U sum=0;ifstream f(path,ios::binary);
 f.read(version,8);if(!f)return false;
 bool packed=!memcmp(version,"PEN7711",8);
 U stateSize=0;
 if(packed){
  f.read((char*)&stateSize,sizeof stateSize);f.read((char*)&sum,sizeof sum);
 }else{
  if(memcmp(version,"PEN7710",8))return false;
  f.read((char*)&sum,sizeof sum);
 }
 if(!f)return false;
 // Saves from before the opening story end where the story data now begins.
 constexpr size_t plain=sizeof(State)-sizeof(Tale);
 if(packed&&stateSize!=sizeof(State)&&stateSize!=plain)return false;
 size_t bytes=packed?stateSize:plain;
 f.read(reinterpret_cast<char*>(&s),bytes);
 if(!f||fingerprint(s,bytes)!=sum)return false;
 if(!validCounty(s)||s.count!=g.s.count||s.active<0||s.active>1||s.coast.stage<0||s.coast.stage>4)return false;
 for(int id=0;id<2;id++){
  auto &h=s.h[id];auto &a=s.coast.trip[id];
  if(h.car>=s.count||h.car< -1||h.job< -1||h.job>=stops||a.boat< -1||a.boat>=docks)return false;
  if(a.rob< -1||a.rob>=pumps||a.race<0||a.race>=int(size(racePath)))return false;
  if(a.boat>=0&&h.car>=0)return false;
  if(!(h.p.x>=0&&h.p.x<MX&&h.p.y>=0&&h.p.y<MY))return false;
  // A blank map says nothing about where a campaign hero may stand.
  if(!worldWiped&&(a.boat<0?(!land(h.p)&&s.fight.heroes[id].dead<=0):!navigable(h.p)))return false;
 }
 for(auto &n:s.coast.local)if(n.target< -1||n.target>1||n.gun<0||n.gun>=Arms)return false;
 if((s.guest>=0&&s.fare<0)||s.fare< -1||s.fare>=stops||s.rider>1||s.guest>1||(s.tow==2&&s.rider<0))return false;
 for(auto &a:s.fight.heroes)if(a.weapon<0||a.weapon>=Arms||a.hp<0||a.hp>100)return false;
 if(s.fight.nextDrop<0||s.fight.nextFx<0)return false;
 for(auto &d:s.fight.drops)if(d.item<0||d.item>=Arms)return false;
 g.mouse.cancel();g.s=s;g.held.reset();g.tires={};g.rack=g.power=0;g.visit=0;g.flight={};g.answer=-1;g.speech={};g.route.clear();g.routeGoal={};g.camera=g.focus();g.view=0;return true;
}
#include "audio.hpp"
#include "music.hpp"
#include "radio.hpp"
#include "title.hpp"
#include "vehicle_audio.hpp"
struct PistolAudio {
 vector<int16_t> pcm;
 array<size_t,8> cursors{};
 size_t next=0;
 bool prepare(const fs::path &dir){return vehicleAudio.load(pcm,dir/"pistol-9mm.wav");}
 void trigger(){cursors[next]=1;next=(next+1)%cursors.size();}
 int sample(){
  int mixed=0;
  for(auto &cursor:cursors)if(cursor){
   mixed+=pcm[cursor-1];
   if(++cursor>pcm.size())cursor=0;
  }
  return mixed;
 }
} pistolAudio;
atomic<int> fx{};atomic<bool> silent{};
void tuneEntryRadio(Game &g){
 int entry=g.radioEntry;g.radioEntry=0;
 if(!entry)return;
 if(entry==2){g.radioStation=g.hotrodStation;g.radioOn=g.hotrodRadioOn;return;}
 if(radio.stations.empty()){g.radioOn=false;return;}
 if(g.cityRoll()<.1){g.radioOn=false;return;}
 int station=min(int(g.cityRoll()*radio.stations.size()),int(radio.stations.size())-1);
 if(!radio.start(size_t(station))){g.radioOn=false;g.note(radio.error,5);return;}
 g.radioStation=radio.stations[station].name;g.radioOn=true;g.showRadioBanner();
}
void sound(void*,uint8_t* data,int n){
 static int tick=0,kind=0;static unsigned rand=387;
 if(int t=fx.exchange(0)){
  if(t==PistolTone&&!pistolAudio.pcm.empty())pistolAudio.trigger();
  else{tick=0;kind=t==PistolTone?5:t;}
 }
 auto* dest=(int16_t*)data;bool mute=silent;
 static int voice=-1;static size_t cursor=0;
 int line=voices.request.exchange(-1);
 if(line>=0){voice=line;cursor=0;}
 int left=voices.left,right=voices.right,track=music.selected;
 for(int i=0;i<n/4;i++){
 auto [musicLeft,musicRight]=music.sample(track);
 auto [radioLeft,radioRight]=radio.sample();musicLeft+=radioLeft;musicRight+=radioRight;
 double sample=vehicleAudio.sample()+pistolAudio.sample()*.35;
 rand=rand*1664525u+1013904223u;
 double noise=(int(rand>>16)-32768)/32768.;
 if(kind&&tick<9500){
 double t=tick/44100.;tick++;
 double freq=kind==1?780:kind==2?132:kind==3?(tick<4200?440:660):78;
 if(kind>=5)sample+=(noise*.69+sin(t*2*PI*(kind==7?75:154))*.5)*(kind==6?2450:5600)*exp(-(kind==7?13:26)*t);
 else sample+=(kind==4?noise:sin(t*2*PI*freq))*2550*exp(-14*t);}
 int clip=0;
 if(voice>=0&&cursor/4<voices.pcm[voice].size())clip=voices.pcm[voice][cursor++/4];
 dest[i*2]=mute?0:int16_t(clamp(int(sample)+musicLeft+clip*left/256,-32768,32767));
 dest[i*2+1]=mute?0:int16_t(clamp(int(sample)+musicRight+clip*right/256,-32768,32767));
 }
}
void action(Game&g,int key){
 if(terrainOnly&&!g.view&&g.mounted>=0&&(key==1073741906||key==1073741905)){
  g.radioVolume=clamp(g.radioVolume+(key==1073741906?10:-10),0,100);radio.volume=g.radioVolume;g.showRadioBanner();
  if(g.writeSettings())g.note("RADIO VOLUME / "+to_string(g.radioVolume)+"%");
  return;
 }
 if(terrainOnly&&!g.view&&g.mounted>=0&&(key=='r'||key==1073741903||key==1073741904)){
  if(key=='r'&&g.radioOn){g.radioOn=false;radio.enabled=false;
   if(g.parking[g.mounted].color==Game::camaroBlue){g.hotrodStation=g.radioStation;g.hotrodRadioOn=false;}
   if(g.writeSettings())g.note("RADIO OFF");return;}
  int station=radio.find(g.radioStation);
  if(key!= 'r')station=radio.stations.empty()?-1:
   (station<0?(key==1073741903?0:int(radio.stations.size())-1):
    (station+(key==1073741903?1:-1)+int(radio.stations.size()))%int(radio.stations.size()));
  else if(g.radioStation.empty())station=radio.stations.empty()?-1:0;
  if(station<0||!radio.start(size_t(station))){g.radioOn=false;g.note(radio.error.empty()?"NO STATIONS IN ~/Music/Radio Stations":radio.error,5);return;}
  g.radioOn=true;g.radioStation=radio.stations[station].name;g.showRadioBanner();
  if(g.parking[g.mounted].color==Game::camaroBlue){g.hotrodStation=g.radioStation;g.hotrodRadioOn=true;}
  if(g.writeSettings())g.note("RADIO / "+g.radioName(),4);
  return;
 }
 if(g.visit>0)return;
 if(terrainOnly&&g.view==17){
  if(key==13||key=='e'||key=='f'||key==' ')g.advanceHomeConversation();
  return;
 }
 if(terrainOnly&&g.view==15){g.propertyOfferKey(key);return;}
 if(g.view>=13){if(key==27||key==13||key=='p')g.view=0;return;}
 if(g.view==12){g.paperKey(key);return;}
 if(g.view==11){g.homeAction(key);return;}
 if(g.view==10){if(key=='1')g.spendNight();else if(key==27)g.view=0;return;}
 if(g.flight.kind){if(key=='e')g.landFlight();if(key=='m')g.view=g.view?0:3;return;}
 if(g.view==8){g.editKey(key);return;}
 if(builderWorld()&&g.view!=5){g.blankKey(key);return;}
 if(g.view==9){g.trade(key);return;}
 if(key==27||key=='e'||key=='m'||key=='p'||key=='g'||key=='f')g.mouse.cancel();
 if(key==27){g.rack=0;g.view=g.view?0:1;return;}
 if(g.view==1&&key=='n'){g.view=5;return;}
 if(g.view==5){
  if(key==13||key=='s'){
   bool film=g.film;
   g.init(time(nullptr));
   g.film=film;
   if(key=='s'){g.s.county.arcade=true;for(auto &k:g.s.county.kit)k.owned=k.carried=allArms;}
   g.intro();
  }
  return;
 }
 if(g.view==7){g.purchase(key);return;}
 if((g.belt().dead>0||g.file().busted>0)&&g.view==0)return;
 if(g.view==6){if(key=='q'||key==13)g.wheel();return;}
 if(key=='v'){g.muted=!g.muted;g.note(g.muted?"SOUND OFF":"SOUND ON");return;}
 if(!g.view&&g.s.motors.inviting>=0&&(key=='j'||key=='n')&&(!g.s.motors.accepted||key=='n')){g.invitation(key=='j'?'y':key);return;}
 if(key=='y'){g.quietVoices=!g.quietVoices;g.note(g.quietVoices?"VOICES OFF":"VOICES ON");return;}
 if(g.view==4){if(key==' ')g.activity();return;}
 if(key=='m'){g.view=g.view==3?0:3;g.mapPan={};g.mapDrag=false;return;}
 if(key=='p'){g.view=g.view==2?0:2;g.tone=1;return;}
 if(g.view==3){
  if(key=='+'||key=='='||key=='-')g.mapScale=clamp(g.mapScale+(key=='-'?-1:1),0,3);
  if(key=='h'){g.trip().pin=g.nearestFuel();g.view=0;}
  if(key=='c')g.trip().pin={};
  if(key=='e'||key=='s'){g.trip().pin=key=='e'?ports[13].quay():parrotCoveCenter;g.view=0;}
  return;
 }
 if(g.view==2){
  if(key=='0'){g.roadside();return;}
  if(key=='5'){g.dispatch();return;}
  if(key=='6'){g.recoverCar();return;}
  if(key=='7'||key=='8'){g.bank(key=='7');return;}
  if(key=='9'){g.view=14;return;}
  switch(key){
   case '1':g.takeDelivery();break;case '2':g.taxi();break;case '3':g.view=3;g.mapPan={};break;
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
 if(g.file().yielded)return;
 if(key>='1'&&key<='5'){g.answerCop(key);return;}
 if(key=='o'&&g.nightOut()){g.mouse.cancel();g.view=10;return;}
 if(key=='u'){g.mouse.cancel();g.view=11;return;}
 if(key=='k')g.desk();
 if(key==1073741893)g.startEdit();
 if(key=='x')g.giveUp();
 if(key=='l')g.cabinet(1);
 if(key=='c')g.wardrobe();
 if(key=='z')g.ability(1);
 if(key=='j')g.ability(2);
 if(key==9&&!g.swapSeats())g.switchTo();
 if(key=='i'&&g.partnerWithRay()){
  g.s.tale.holdFire=!g.s.tale.holdFire;
  g.note(g.s.tale.holdFire?"KIT   /   HOLDING FIRE":"KIT   /   WEAPONS FREE");
 }
 if(key=='e')g.enter();
 if(key=='g')g.throwGrenade(g.mouseWorld());
 if(key=='h')g.toggleLights();
 if(key=='b')g.repair();
 if(key=='t')g.raceAction();
 if(key=='f'){
  if(g.canYield())g.giveUp();
  else if(!g.machineryAction())g.secondaryAction();
 }
 if(key=='q')g.wheel();
 if(key=='r')g.reload();
 if(key==' '&&g.me().car<0&&g.belt().evade<=-.55)g.belt().evade=.18;
 if(key==' ')g.tone=2;
}
void captureBuffer(string name){
 ofstream f(name+".ppm",ios::binary);f<<"P6\n960 540\n255\n";for(auto x:buf){f.put(x>>16);f.put(x>>8);f.put(x);}
}
void capture(Game&g,string name){
 draw(g);captureBuffer(name);
}
void pointerEvent(Game&g,const Event& ev){
 if(terrainOnly&&g.view!=8&&g.cityLive){
  if(!g.view&&ev.type==0x401&&(ev.scan&255)==1){
   int y=0;memcpy(&y,ev.tail,4);
   if(streetGpsBox().covers({double(ev.key),double(y)})){g.openRouteMap();g.mouse.held=false;return;}
  }
  if(g.view==7&&ev.type>=0x400&&ev.type<=0x402){
   int y=0;memcpy(&y,ev.tail,4);g.mouse.at={double(ev.key),double(y)};
   if(ev.type==0x401&&(ev.scan&255)==1)g.storageClick(g.mouse.at);
   return;
  }
  if(ev.type>=0x400&&ev.type<=0x402){
   int y=0;memcpy(&y,ev.tail,4);g.mouse.at={double(ev.key),double(y)};
   if((ev.type==0x401||ev.type==0x402)&&(ev.scan&255)==2){
    if(ev.type==0x401)g.clickWheel();
    return;
   }
   if(g.view==6){
    g.selectWheel();if(ev.type==0x401&&(ev.scan&255)==1)g.clickWheel();
    return;
   }
  }
  if(ev.type==0x403&&g.view==6){g.scrollWheel(ev.key);return;}
  if(ev.type==0x403&&g.view==7){g.storageKey(ev.key>0?'w':'s');return;}
  if(ev.type==0x403&&!g.view){if(g.mounted>=0)g.cycleVehicleWeapon();else g.cycle(ev.key>0?-1:1);return;}
 }
 if(terrainOnly&&g.view==3&&ev.type>=0x400&&ev.type<=0x403){
  int y=0;memcpy(&y,ev.tail,4);
  if(ev.type==0x403)g.mapPointerEvent(ev.type,0,g.mouse.at,ev.tail[0]?-ev.key:ev.key);
  else g.mapPointerEvent(ev.type,ev.scan&255,{double(ev.key),double(y)},0);
  return;
 }
 if(builderWorld()&&g.view!=8&&g.cityLive&&(ev.type==0x401||ev.type==0x402)&&(ev.scan&255)==1){
  int y=0;memcpy(&y,ev.tail,4);g.mouse.at={double(ev.key),double(y)};
  g.mouse.held=!g.view&&ev.type==0x401;
  if(g.mouse.held)g.shoot(g.mouseWorld());
  else if(g.view==1&&ev.type==0x401)g.menuClick(g.mouse.at);
  return;
 }
 if(g.visit>0||g.flight.kind||g.view==9||(builderWorld()&&g.view!=8))return;
 if(g.view==8){
  if(g.vehicleBrowser){
   if(ev.type>=0x400&&ev.type<=0x402){
    int y=0;memcpy(&y,ev.tail,4);g.mouse.at={double(ev.key),double(y)};
    if(ev.type==0x401&&(ev.scan&255)==1)g.paint(false);
   }
   g.panHeld=g.editDragging=g.roadDragActive=false;return;
  }
  if(g.paintPrompt()){
   g.panHeld=g.editDragging=false;
   if(ev.type>=0x400&&ev.type<=0x402){
    int y=0;memcpy(&y,ev.tail,4);g.mouse.at={double(ev.key),double(y)};
    if(ev.type==0x401&&(ev.scan&255)==1)g.paintPromptClick(g.mouse.at);
   }
   return;
  }
  if(g.wipeConfirm&&ev.type>=0x400&&ev.type<=0x402){
   int y=0;memcpy(&y,ev.tail,4);g.mouse.at={double(ev.key),double(y)};
   if(ev.type==0x401&&(ev.scan&255)==1){
    if(g.confirmWipeButton.covers(g.mouse.at))g.editKey('y');
    else if(g.cancelWipeButton.covers(g.mouse.at))g.editKey('n');
   }
   g.panHeld=g.editDragging=false;return;
  }
  if(g.importConfirm||g.wipeConfirm||g.cityConfirm){
   g.panHeld=g.editDragging=false;return;
  }
  if(ev.type>=0x400&&ev.type<=0x402){
   int y=0;memcpy(&y,ev.tail,4);g.mouse.at={double(ev.key),double(y)};
   int button=ev.scan&255;
   if(ev.type==0x401&&button==3&&g.editCanvas()){
    g.editDragging=g.roadDragActive=false;g.panHeld=true;
    g.panStart=g.mouse.at;g.panCamera=g.camera;
   }else if(g.panHeld){
    if(ev.type==0x400||(ev.type==0x402&&button==3)){
     V delta=g.mouse.at-g.panStart;
     V target=g.panCamera-delta*(1/g.editorScale());
     g.camera=clampToMap(target);
     if(ev.type==0x402)g.panHeld=false;
    }
   }else if(ev.type==0x401&&button==1){
    g.editDragging=!g.placingStart&&!g.bucket&&(!networkTool(g.brush)||(g.editMode!=EditPaint&&g.editMode!=EditErase))&&g.editCanvas()&&(!terrainOnly||g.streetKey(g.spot())>=0)&&
      (g.editMode==EditErase||g.editMode==EditPaint);
    g.editDragRecorded=false;g.erasedCells.clear();g.editDragLast=g.spot();
    g.paint(false);
    g.roadDragActive=!g.placingStart&&networkTool(g.brush)&&g.editMode==EditPaint&&g.editCanvas()&&g.layerShown(RoadPaint)&&
      !g.roadDraftNodes.empty()&&samePlace(g.roadDraftNodes.back(),g.snapRoadPoint(g.spot()),1);
    g.roadDragStart=g.mouse.at;
   }else if(g.roadDragActive&&ev.type==0x402&&button==1){
    g.roadDragActive=false;
    if((g.mouse.at-g.roadDragStart).len()>5&&!g.roadDraftNodes.empty()){
     if(!g.editCanvas()||g.streetKey(g.spot())<0)g.editStatus="RELEASE INSIDE THE MAP";
     else{
      V end=g.snapRoadPoint(g.spot());
      if(samePlace(g.roadDraftNodes.back(),end,1))g.editStatus="DRAG TO A DIFFERENT POINT";
      else{g.roadDraftNodes.push_back(end);g.finishRoad();}
     }
    }
   }else if(g.roadNodeDragging&&(ev.type==0x400||(ev.type==0x402&&button==1))){
    if(g.editCanvas())g.moveRoadNode(g.spot());
    if(ev.type==0x402)g.roadNodeDragging=false;
   }else if((ev.type==0x400||(ev.type==0x402&&button==1))&&g.editDragging&&g.editCanvas()){
    V q=g.spot();
    if((q-g.editDragLast).len()>=32){
     vector<V> cells=g.expandedStroke(g.editDragLast,q,true);
     if(g.editMode==EditErase)g.eraseStroke(cells);
     else g.editCells(move(cells));
     g.editDragLast=q;
    }
   }
   if(ev.type==0x402&&button==1){g.editDragging=false;g.editDragRecorded=false;}
   if(g.editCanvas()&&!g.panHeld&&g.streetKey(g.spot())>=0){g.brushPreview=g.spot();g.brushPreviewSet=true;}
  }
  if(ev.type==0x403&&!g.panHeld){
   if(g.mouse.at.x<184)g.scrollPalette(ev.key<0?1:-1);
   else{
    double before=1/g.editorScale();
    g.editZoom=clamp(g.editZoom+(ev.key<0?1:-1),0,g.maxZoom());
    if(terrainOnly&&g.editCanvas()){
     g.camera=g.camera+(g.mouse.at-center)*(before-1/g.editorScale());
     g.camera=clampToMap(g.camera);
    }
   }
  }
  return;
 }
 if(ev.type==0x403){
  int n=clamp<int>(ev.key,-Arms,Arms);
  if(ev.tail[0])n=-n;
  if(g.view==3)g.mapScale=clamp(g.mapScale+n,0,3);
  else if(n)g.cycle(-n);
  return;
 }
 if(ev.type<0x400||ev.type>0x402)return;
 int y=0;memcpy(&y,ev.tail,4);g.mouse.at={double(ev.key),double(y)};
 if(g.view==3){mapPointer(g,ev.type,ev.scan&255);return;}
 if(g.view==6){chooseUnder(g,ev.type==0x401&&ev.scan%256==1);return;}
 if(ev.type!=0x400){
  int button=ev.scan&255;
  if(button==1||button==3){
   if(g.me().car>=0&&machine(g.car().type)){if(ev.type==0x401)g.machineryPointer(button==3,true);return;}
   g.press(button==3,ev.type==0x401);
  }
 }
}
#include "tests.hpp"
int run(bool smoke){
 if(SDL_Init(0x20|0x4000)!=0){cerr<<SDL_GetError()<<endl;return 1;}
 Window *window=SDL_CreateWindow("Race and Chase 9  /  Peninsula County  /  1980s",0x2fff0000,0x2fff0000,1152,648,0x20|(smoke?8:4));
 if(!window){cerr<<SDL_GetError()<<endl;SDL_Quit();return 2;}
 SDL_SetWindowMinimumSize(window,768,432);
 auto renderer=SDL_CreateRenderer(window,-1,6);if(!renderer)renderer=SDL_CreateRenderer(window,-1,1);
 if(!renderer){cerr<<SDL_GetError()<<endl;SDL_Quit();return 3;}
 SDL_RenderSetLogicalSize(renderer,W,H);
 auto tex=SDL_CreateTexture(renderer,0x16161804,1,W,H);
 if(!tex){cerr<<SDL_GetError()<<endl;SDL_Quit();return 4;}
 if(!voices.load())cerr<<"Missing speech bank. Captions enabled."<<endl;
 bool titleMusicReady=music.prepare();
 vehicleAudio.prepare(fs::read_symlink("/proc/self/exe").parent_path()/"assets"/"sounds");
 pistolAudio.prepare(fs::read_symlink("/proc/self/exe").parent_path()/"assets"/"sounds");
 fs::path radioRoot;
 if(const char *home=getenv("HOME"))radioRoot=fs::path(home)/"Music"/"Radio Stations";
 if(const char *custom=getenv("RC9_RADIO_DIR"))radioRoot=custom;
 if(radioRoot.empty())cerr<<"HOME IS NOT SET / SET RC9_RADIO_DIR FOR CUSTOM RADIO\n";
 else radio.scan(radioRoot);
 SDL_ShowCursor(0);Audio spec{44100,0x8010,2,0,1024,0,0,sound,nullptr};
 bool audio=!SDL_InitSubSystem(0x10)&&!SDL_OpenAudio(&spec,nullptr);if(audio)SDL_PauseAudio(0);
 Game g;g.init(time(nullptr));
 if(!smoke){g.saveDir=(fs::path(pathName()).parent_path()/"saves").string();g.readSettings();}
 if(smoke){world.objects=referenceTemplate.objects;world.roads=referenceTemplate.roads;}
 else if(!preservePreviousWorld()||!readEditorWorld(world,worldName())){
  cerr<<"Cannot read "<<worldName()<<". Saving disabled."<<endl;world.path.clear();
 }
 g.startEdit();g.workingView();
 if(!smoke&&world.path.empty())g.editStatus="INVALID LAYER / SAVE DISABLED";
 bool loop=true,full=false,title=true,musicEnabled=true;int frames=0,manualMusic=0,missingMusic=0;
 auto started=steady_clock::now(),before=started;double lag=0;
 int result=0;
 while(loop){
  auto t=steady_clock::now();lag+=min(.1,duration<double>(t-before).count());before=t;
  int rawx=0,rawy=0;float mx=0,my=0;
  SDL_GetMouseState(&rawx,&rawy);SDL_RenderWindowToLogical(renderer,rawx,rawy,&mx,&my);
  g.mouse.at={mx,my};
  if(!g.fillJob.seeds.empty())g.advanceBucket();
  if(smoke&&(frames==1||frames==2||frames==3)){
   Event key{};key.type=0x300;
   if(frames==3)key.key=13;else key.scan=65;
   if(SDL_PushEvent(&key)!=1)result=7;
  }
  if(smoke&&((frames>=4&&frames<=7)||frames==9)){
   Event key{};key.type=0x300;key.scan=66;
   if(SDL_PushEvent(&key)!=1)result=7;
  }
  if(smoke&&frames==8){
   // Feed window pixels through SDL's own logical scaling and event queue.
   Event wheel{};wheel.type=0x403;wheel.key=-1;
   Event click{};click.type=0x401;click.window=SDL_GetWindowID(window);click.scan=1;click.key=900;int y=420;memcpy(click.tail,&y,4);
   if(SDL_PushEvent(&wheel)!=1||SDL_PushEvent(&click)!=1)result=7;
   // The event filter scales queued coordinates in place. Release is a
   // second raw event at the same window position, not a re-scaled press.
   click.type=0x402;click.key=900;memcpy(click.tail,&y,4);
   if(SDL_PushEvent(&click)!=1)result=7;
  }
  if(smoke&&(frames==10||frames==11)){
   Event key{};key.type=0x300;key.scan=67;
   if(SDL_PushEvent(&key)!=1)result=7;
  }
  Event ev{};
  while(SDL_PollEvent(&ev)){
   if(ev.type==0x100)loop=false;
   if(ev.type==0x200&&ev.state==13&&g.view==8)g.panHeld=g.editDragging=g.roadDragActive=false;
   if(ev.type==0x200&&ev.state==13&&!title&&!smoke&&!g.flight.kind&&g.view!=8){g.view=1;g.mouse.cancel();}
   if(ev.type>=0x400&&ev.type<=0x403){
    if(title){
     if(ev.type==0x401&&(ev.scan&255)==1)title=false;
     continue;
    }
    pointerEvent(g,ev);
    // Dense motion streams must yield to redraw even while new events arrive.
    if(g.view==8&&ev.type==0x400&&steady_clock::now()-t>=milliseconds(8))break;
    continue;
   }
   if(terrainOnly&&!title&&ev.type==0x301&&ev.key==9){g.holdWheel(false);continue;}
   // Held keys keep panning and zooming the GPS map.
   if(terrainOnly&&!title&&ev.type==0x300&&ev.repeat&&g.view==3){g.routeMapKey(ev.key);continue;}
   if(ev.type!=0x300||ev.repeat)continue;
   if(ev.scan==65){
    musicEnabled=!musicEnabled;
    if(!title){if(g.view==8)g.editStatus=musicEnabled?"MUSIC ON":"MUSIC OFF";else g.note(musicEnabled?"MUSIC ON":"MUSIC OFF");}
    continue;
   }
   if(ev.scan==66&&!title){
    manualMusic=nextMusicOverride(manualMusic);
    const char* names[]={"MUSIC AUTO","","MUSIC CITY","MUSIC COUNTRY","MUSIC SWAMP","MUSIC ISLAND"};
    if(g.view==8)g.editStatus=names[manualMusic];else g.note(names[manualMusic]);
    continue;
   }
   if(ev.scan==67){g.film=!g.film;g.note(g.film?"FILM EFFECT ON":"FILM EFFECT OFF");continue;}
   if(ev.scan==68){full=!full;SDL_SetWindowFullscreen(window,full?0x1001:0);continue;}
   if(title){if(ev.key==13||ev.key==' ')title=false;else if(ev.key==27||ev.key=='q')loop=false;continue;}
   if((g.flight.kind||g.view==8)&&(ev.scan==62||ev.scan==66))continue;
   if(ev.scan==62||ev.scan==66)continue;
   if(g.view==1&&ev.key=='q'){loop=false;break;}
   action(g,ev.key);
  }
  if(smoke&&frames==8){
   float x,y;SDL_RenderWindowToLogical(renderer,900,420,&x,&y);
   if(g.view!=8||g.s.count||g.editDragging||g.belt().shots||(g.mouse.at-V{x,y}).len()>2){
    cerr<<"SDL mouse check failed: "<<g.mouse.at.x<<","<<g.mouse.at.y<<" expected "<<x<<","<<y<<endl;
    result=7;
   }else cout<<"SDL wheel, click, release and scaled aim passed"<<endl;
  }
  if(smoke&&(frames==10||frames==11)&&g.film!=(frames==11)){
   cerr<<"SDL film toggle check failed"<<endl;result=7;
  }
  if(smoke&&((frames>=4&&frames<=7)||frames==9)&&
     manualMusic!=(frames==9?0:frames-2)){
   cerr<<"SDL music selection check failed"<<endl;result=7;
  }
  if(smoke&&frames<=3&&(title!=(frames<3)||musicEnabled!=(frames!=1))){
   cerr<<"SDL title or music toggle check failed"<<endl;result=7;
  }
  const uint8_t*k=SDL_GetKeyboardState(nullptr);
  bool radioArrows=terrainOnly&&g.view!=8;
  Controls c{(k[7]||(!radioArrows&&k[79]))-(k[4]||(!radioArrows&&k[80])),
   (k[22]||(!radioArrows&&k[81]))-(k[26]||(!radioArrows&&k[82])),
   (k[225]||k[229]||((g.me().car>=0||g.afloat())&&k[44])),
   bool(terrainOnly&&!g.view&&g.mounted>=0&&k[44])};
  if(smoke){lag=step;if(frames==40)action(g,'v');if(frames==90)action(g,1073741893);}
  {ZoneScopedN("Simulation");while(lag>=step){if(!title)g.update(c,step);lag-=step;}}
  tuneEntryRadio(g);
  if(g.tone){fx=g.tone;g.tone=0;}
  silent=g.muted||g.view==1;
  auto vehicleSound=vehicleSoundState(g,!title&&g.view!=8);
  vehicleAudio.engineSpeed=vehicleSound.speed;vehicleAudio.engineLevel=vehicleSound.engine;
  vehicleAudio.sirenLevel=vehicleSound.siren;
  int chosen=title?Music::Title:manualMusic?manualMusic:regionalMusic(g.view==8?g.camera:g.me().p);
  if(g.radioOn&&!title&&g.view!=8&&g.mounted>=0){
   int station=radio.find(g.radioStation);
   if(station<0){g.radioOn=false;g.note("SAVED RADIO STATION NOT FOUND / CHECK ~/Music/Radio Stations",5);}
   else if((radio.station>=radio.stations.size()||radio.stations[radio.station].name!=g.radioStation||radio.kind==0||
     (musicEnabled&&!radio.enabled))&&
    !radio.start(size_t(station))){g.radioOn=false;g.note(radio.error,5);}
  }
  // The radio is the car's: it cuts out on foot.
  bool customRadio=!title&&g.view!=8&&g.radioOn&&musicEnabled&&g.mounted>=0;
  radio.volume=g.radioVolume;
  radio.enabled=customRadio;
  if(customRadio&&!radio.service()){g.radioOn=false;radio.enabled=false;g.note(radio.error,5);customRadio=false;}
  static AmbientMusic ambient;
  bool heard=title||manualMusic||g.view==8||ambient.plays(chosen,g.s.time);
  music.selected=musicEnabled&&!customRadio&&heard?chosen:Music::Off;
  if(!title&&musicEnabled&&!music.available(chosen)){
   if(missingMusic!=chosen){
    if(g.view==8)g.editStatus="MUSIC FILE MISSING";else g.note("MUSIC FILE MISSING");
    missingMusic=chosen;
   }
  }else missingMusic=0;
  {ZoneScopedN("Draw");if(title)titleScreen(duration<double>(t-started).count(),musicEnabled,g.mouse.at,titleMusicReady);else draw(g);}
  {ZoneScopedN("Present");
   if(SDL_UpdateTexture(tex,nullptr,buf.data(),W*4)||SDL_RenderClear(renderer)||SDL_RenderCopy(renderer,tex,nullptr,nullptr)){cerr<<SDL_GetError()<<endl;result=5;break;}
   SDL_RenderPresent(renderer);
  }
  FrameMark;
  if(smoke){if(++frames>=120)loop=false;}
  else this_thread::sleep_until(t+microseconds(16000));
 }
 if(!smoke&&g.view!=8)g.autosave();
 if(audio)SDL_CloseAudio();
 SDL_DestroyTexture(tex);SDL_DestroyRenderer(renderer);SDL_DestroyWindow(window);SDL_Quit();
 if(smoke)cout<<frames<<" frames, audio "<<audio<<endl;
 return result;
}
int main(int argc,char**argv){
 if(!loadCounty()){cerr<<"Missing or invalid county.map beside executable"<<endl;return 8;}
 string cmd=argc>1?argv[1]:"";
 terrainOnly=cmd!="--test";
 setup();
 if(cmd=="--version"){cout<<"Race and Chase 9 v0.0.13"<<endl;return 0;}
 auto carAtlas=countyFile(CountyBase::Reference).parent_path()/"assets"/"cars.bmp";
 if(!readReferenceBmp(carAtlas.string(),vehicleAtlas)||vehicleAtlas.width!=160||vehicleAtlas.height!=80){
  cerr<<"Missing or invalid vehicle atlas: "<<carAtlas<<endl;return 9;
 }
 auto cityCarAtlas=carAtlas.parent_path()/"city-cars.bmp";
 if(!readReferenceBmp(cityCarAtlas.string(),cityVehicleAtlas)||cityVehicleAtlas.width!=512||cityVehicleAtlas.height!=128){
  cerr<<"Missing or invalid vehicle atlas: "<<cityCarAtlas<<endl;return 9;
 }
 auto buildings=carAtlas.parent_path()/"city-buildings.bmp";
 if(!readReferenceBmp(buildings.string(),buildingAtlas)||buildingAtlas.width!=768||buildingAtlas.height!=576){
  cerr<<"Missing or invalid building atlas: "<<buildings<<endl;return 9;
 }
 if(cmd=="--test")return tests(false);
 auto imagePath=countyFile(CountyBase::Reference).parent_path()/"assets"/"reference-layout.bmp";
 if(!readReferenceBmp(imagePath.string(),imageMap)){cerr<<"Missing or invalid map layout: "<<imagePath<<endl;return 9;}
 if(!prepareReferenceTemplate()){cerr<<"Cannot prepare editable reference map."<<endl;return 9;}
 if(cmd=="--screens"){titleScreen(0,true,{-100,-100},true);captureBuffer("title");world.objects=referenceTemplate.objects;world.roads=referenceTemplate.roads;Game g;g.init(); g.startEdit();g.workingView();capture(g,"terrain");g.playDraft();g.view=3;capture(g,"map");return 0;}
 if(cmd=="--smoke"){setenv("SDL_VIDEODRIVER","dummy",1);setenv("SDL_AUDIODRIVER","dummy",1);return run(true);}
 if(!cmd.empty()){cerr<<"Options: --version --test --smoke --screens\n";return 1;}
 return run(false);
}
