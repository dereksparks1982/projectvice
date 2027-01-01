#pragma once
#include <cstdint>

constexpr int EarthSlots=8192,EarthMask=EarthSlots-1,EarthCellSize=32;
int earthWidth(){return (MX+EarthCellSize-1)/EarthCellSize;}
enum SurfaceKind:unsigned char{SurfaceHard=1,SurfaceGrass,SurfaceDirt,SurfaceGravel,SurfaceSand,SurfaceMud};

struct EarthCell {
 uint32_t key=0;
 int8_t level=0;
 uint8_t rut=0,loose=0,compact=0,material=0;
};
struct EarthState {EarthCell cell[EarthSlots]{};unsigned changes=0;};
struct MachineUse {int spoil=0;bool tool=false;double work=0;};

inline uint32_t earthKey(V p){
 int x=clamp(int(p.x)/EarthCellSize,0,(MX-1)/EarthCellSize);
 int y=clamp(int(p.y)/EarthCellSize,0,(MY-1)/EarthCellSize);
 return 1u+unsigned(x+y*earthWidth());
}
inline V earthPoint(uint32_t key){
 unsigned n=key-1,x=n%earthWidth(),y=n/earthWidth();
 return {x*EarthCellSize+EarthCellSize*.5,y*EarthCellSize+EarthCellSize*.5};
}
inline unsigned earthHash(uint32_t key){return (key*2654435761u)&EarthMask;}
inline EarthCell* earthCell(EarthState &e,V p,bool create=false){
 uint32_t key=earthKey(p);unsigned h=earthHash(key);
 for(int n=0;n<96;n++,h=(h+1)&EarthMask){
  auto &c=e.cell[h];
  if(c.key==key)return &c;
  if(!c.key){
   if(!create)return nullptr;
   c.key=key;e.changes++;return &c;
  }
 }
 return nullptr;
}
inline const EarthCell* earthCell(const EarthState &e,V p){
 uint32_t key=earthKey(p);unsigned h=earthHash(key);
 for(int n=0;n<96;n++,h=(h+1)&EarthMask){
  auto &c=e.cell[h];
  if(c.key==key)return &c;
  if(!c.key)return nullptr;
 }
 return nullptr;
}
inline int baseSurface(V p){
 if(editedRoad(p)){
  auto surface=networkSurface.find(terrainKey(p));
  return surface!=networkSurface.end()&&surface->second==0?SurfaceDirt:SurfaceHard;
 }
 if(terrainOnly&&p.x>=0&&p.y>=0&&p.x<MX&&p.y<MY){
  int color=terrainImage.get(terrainKey(p));
  if(color==GrassInk||color==LandInk)return SurfaceGrass;
  if(color==SandInk)return SurfaceSand;
  if(color==DirtInk)return SurfaceDirt;
  if(color==RockInk)return SurfaceGravel;
  if(color==SwampInk||color==MudInk||color==MarshInk)return SurfaceMud;
  if(color==ForestInk)return SurfaceGrass;
  if(color==ConcreteInk)return SurfaceHard;
 }
 if(worldWiped)return SurfaceGrass;
 if(terrainOnly&&countyBase==CountyBase::Reference&&!imageMap.pixels.empty()){
  V q=(p-imageMapOrigin())*(1./imageScale);
  return q.y>=275&&q.y<620&&q.x<610?SurfaceMud:SurfaceGrass;
 }
 if((terrainOnly?terrainSource(p).y:p.y)>=shoreY){
  auto t=terrain(p);
  if(t.street)return t.street>24?SurfaceHard:SurfaceGravel;
  if(t.soil==Wetland||t.soil==Reed)return SurfaceMud;
  if(t.soil==Coastal)return SurfaceDirt;
  if(t.soil==Key)return SurfaceSand;
  if(terrainOnly?land(p):inland(p))return SurfaceGrass;
  return SurfaceSand;
 }
 if(terrainOnly)return SurfaceGrass;
 if(auto s=plannedStreet(p))return s->kind==Farm?SurfaceDirt:SurfaceHard;
 return mainlandStreet(p,112)?SurfaceHard:SurfaceGrass;
}
inline int surfaceAt(const EarthState &e,V p){
 auto c=earthCell(e,p);return c&&c->material?c->material:baseSurface(p);
}
inline const char* surfaceName(int s){
 static const char* n[]={"","TARMAC","GRASS","DIRT","GRAVEL","SAND","MUD"};
 return n[clamp(s,1,6)];
}
inline double groundGrip(const EarthState &e,V p,bool rain){
 int s=surfaceAt(e,p);
 double factor[]={0,1.,.84,.76,.72,.61,.43};
 double grip=factor[s];
 auto c=earthCell(e,p);
 if(rain&&s!=SurfaceHard)grip*=s==SurfaceMud?.84:.72;
 if(c){
  grip*=1.-.42*(c->rut/255.0);
  grip*=1.-.27*(c->loose/255.0);
  if((s==SurfaceDirt||s==SurfaceGravel)&&c->compact>80)grip+=.08*(c->compact/255.0);
  if(c->level<=-5)grip*=.62;
  if(c->level>=5)grip*=.70;
 }
 return clamp(grip,.18,1.05);
}
inline bool earthPassable(const EarthState &e,V p,bool heavy=false){
 auto c=earthCell(e,p);if(!c)return true;
 int lo=heavy?-11:-7,hi=heavy?11:7;
 return c->level>=lo&&c->level<=hi;
}
inline bool earthFootPassable(const EarthState &e,V p){
 auto c=earthCell(e,p);return !c||(c->level>=-10&&c->level<=10);
}
inline void earthTrack(EarthState &e,V p,double slip,bool rain){
 int s=surfaceAt(e,p);if(s==SurfaceHard)return;
 auto c=earthCell(e,p,true);if(!c)return;
 int bite=1+int(clamp(slip,0.,1.)*7)+(rain?2:0)+(s==SurfaceMud?2:0);
 c->rut=min(255,int(c->rut)+bite);
 c->compact=min(255,int(c->compact)+2+(s==SurfaceDirt||s==SurfaceGravel?2:0));
 c->loose=max(0,int(c->loose)-2);
}
inline int earthDig(EarthState &e,V p,int radius=58,int amount=2,int limit=48){
 int moved=0;
 for(int y=-radius;y<=radius&&moved<limit;y+=EarthCellSize)
 for(int x=-radius;x<=radius&&moved<limit;x+=EarthCellSize){
  if(x*x+y*y>radius*radius)continue;
  V q=p+V{double(x),double(y)};int s=baseSurface(q);
  if(s==SurfaceHard||!openAt(q,8))continue;
  auto c=earthCell(e,q,true);if(!c)continue;
  int take=min({amount,limit-moved,int(c->level)+12});
  if(take<=0)continue;
  c->level-=take;c->material=s==SurfaceMud?SurfaceMud:SurfaceDirt;
  c->loose=min(255,int(c->loose)+48);c->rut=max<int>(c->rut,70);moved+=take;
 }
 return moved;
}
inline int earthFill(EarthState &e,V p,int volume,int radius=52){
 int placed=0;
 for(int y=-radius;y<=radius&&placed<volume;y+=EarthCellSize)
 for(int x=-radius;x<=radius&&placed<volume;x+=EarthCellSize){
  if(x*x+y*y>radius*radius)continue;
  V q=p+V{double(x),double(y)};
  if(baseSurface(q)==SurfaceHard||!openAt(q,8))continue;
  auto c=earthCell(e,q,true);if(!c)continue;
  int add=min({2,volume-placed,12-int(c->level)});
  if(add<=0)continue;
  c->level+=add;c->material=SurfaceDirt;c->loose=min(255,int(c->loose)+75);
  c->compact=max(0,int(c->compact)-30);placed+=add;
 }
 return placed;
}
inline int earthDoze(EarthState &e,V edge,double angle){
 V side=dir(angle).left();int moved=0;
 for(int w=-64;w<=64;w+=32){
  V q=edge+side*w;int s=baseSurface(q);
  if(s==SurfaceHard||!openAt(q,8))continue;
  auto c=earthCell(e,q,true);if(!c)continue;
  if(c->level>-2){c->level--;moved++;}
  c->material=SurfaceDirt;c->compact=min(255,int(c->compact)+45);
  c->rut=0;c->loose=min(255,int(c->loose)+18);
 }
 return moved;
}
inline void earthArt(const EarthState &e,V cam){
 (void)cam;
 for(auto &c:e.cell){
  if(!c.key)continue;
  V p=earthPoint(c.key);if(!visible(p,40))continue;
  int s=c.material?c.material:baseSurface(p);
  U base=s==SurfaceMud?0x5d5238:s==SurfaceSand?0xc9aa6b:s==SurfaceGravel?0x77736b:0x815b3f;
  if(c.level<0){disk(p.x,p.y,14,dim(base,145));if(c.level<-4)disk(p.x,p.y,8,0x4a463f);}
  if(c.level>0){disk(p.x,p.y,12,mix(base,cream,min(120,int(c.level)*12)));b(p.x-8,p.y-2,16,4,dim(base,205));}
  if(c.rut>12){
   int d=6+int(c.rut)/40;
   b(p.x-11,p.y-d/2,22,max(2,d/3),0x493f35);
   b(p.x-11,p.y+d/2,22,max(2,d/3),0x493f35);
  }
 }
}
