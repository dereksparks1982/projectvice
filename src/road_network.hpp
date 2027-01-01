#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct RoadPath { int kind=0; std::vector<V> nodes; };
inline std::vector<RoadPath> roadPaths;
inline std::unordered_map<int,unsigned char> networkSurface;
// (heading << 2) | type: heading E/S/W/N; type mask/yellow/white = 0/1/2.
inline std::unordered_map<int,int> roadMarks;

inline int roadWidth(int kind){
 constexpr int widths[]={64,96,192,288};
 return widths[std::clamp(kind,0,3)];
}
inline U networkRoadColor(int kind){
 if(kind==0)return 0x985635;
 return terrainOnly&&countyBase==CountyBase::Reference&&!imageGround.pixels.empty()?U(0x393e3d):road;
}

namespace vice_road_detail {
struct Stroke { V a,b; U color; };
struct Centerline { V a,b; int kind; std::size_t road; };
inline std::vector<Stroke> strokes;
inline std::unordered_map<std::uint64_t,std::vector<std::size_t>> buckets;
inline std::vector<Centerline> centerlines;
inline std::unordered_map<std::uint64_t,std::vector<std::size_t>> centerBuckets;
inline unsigned roadGeneration=0;
constexpr double bucketSize=512,markWidth=3,dashPeriod=64,dashLength=32;
inline double dot(V a,V b){return a.x*b.x+a.y*b.y;}
inline double length(V a){return std::hypot(a.x,a.y);}
inline bool finite(V p){return std::isfinite(p.x)&&std::isfinite(p.y);}
inline std::uint64_t bucket(int x,int y){
 return (std::uint64_t(std::uint32_t(x))<<32)|std::uint32_t(y);
}
inline bool clip(V a,V b,double left,double top,double right,double bottom,
                 double &lo,double &hi){
 lo=0;hi=1;
 V d=b-a;
 auto axis=[&](double p,double delta,double low,double high){
  if(delta==0)return p>=low&&p<=high;
  double u=(low-p)/delta,v=(high-p)/delta;
  if(u>v)std::swap(u,v);
  lo=std::max(lo,u);hi=std::min(hi,v);
  return lo<=hi;
 };
 return axis(a.x,d.x,left,right)&&axis(a.y,d.y,top,bottom);
}
inline double pointSegment2(V p,V a,V b){
 V d=b-a;double n=dot(d,d);
 V q=a+d*(n>0?std::clamp(dot(p-a,d)/n,0.,1.):0.);
 return dot(p-q,p-q);
}
inline double pointBox2(V p,double x,double y,double r,double s){
 double dx=std::max({x-p.x,0.,p.x-r}),dy=std::max({y-p.y,0.,p.y-s});
 return dx*dx+dy*dy;
}
inline void drawSurfaceSegment(V from,V to,double width,V camera,double scale,U color){
 V a=(from-camera)*scale+V{480,270},z=(to-camera)*scale+V{480,270};
 double radius=std::max(.5,width*scale*.5),lo,hi;
 int left=std::clamp(int(std::ceil(480-camera.x*scale-.5)),0,960);
 int right=std::clamp(int(std::ceil(480+(MX-camera.x)*scale-.5)),0,960);
 int top=std::clamp(int(std::ceil(270-camera.y*scale-.5)),0,540);
 int bottom=std::clamp(int(std::ceil(270+(MY-camera.y)*scale-.5)),0,540);
 if(left>=right||top>=bottom||!clip(a,z,left-radius-1,top-radius-1,right+radius+1,bottom+radius+1,lo,hi))return;
 V delta=z-a;z=a+delta*hi;a=a+delta*lo;
 V d=z-a;double n=length(d);
 V normal=n>1e-9?V{-d.y*radius/n,d.x*radius/n}:V{};
 V polygon[]={a+normal,z+normal,z-normal,a-normal};
 int y0=std::max(top,int(std::floor(std::min(a.y,z.y)-radius)));
 int y1=std::min(bottom-1,int(std::ceil(std::max(a.y,z.y)+radius)));
 for(int y=y0;y<=y1;++y){
  double scan=y+.5,l=1e100,r=-1e100;
  auto interval=[&](double x0,double x1){l=std::min(l,x0);r=std::max(r,x1);};
  for(V p:{a,z}){
   double dy=scan-p.y,inside=radius*radius-dy*dy;
   if(inside>=0){double dx=std::sqrt(inside);interval(p.x-dx,p.x+dx);}
  }
  if(n>1e-9){
   double pl=1e100,pr=-1e100;
   for(int i=0;i<4;++i){
    V p=polygon[i],q=polygon[(i+1)%4];
    if((p.y<=scan&&q.y>scan)||(q.y<=scan&&p.y>scan)){
     double x=p.x+(q.x-p.x)*(scan-p.y)/(q.y-p.y);
     pl=std::min(pl,x);pr=std::max(pr,x);
    }
   }
   if(pl<=pr)interval(pl,pr);
  }
  if(l>r)continue;
  int x0=std::max(left,int(std::ceil(l-.5))),x1=std::min(right-1,int(std::floor(r-.5)));
  if(x0<=x1)std::fill_n(buf.data()+y*W+x0,x1-x0+1,color);
 }
}
inline void raster(V a,V b,int kind,std::unordered_set<int> &cells,
                   std::unordered_map<int,unsigned char> &surfaces){
 double radius=roadWidth(kind)*.5,lo,hi;
 if(!clip(a,b,-radius,-radius,MX+radius,MY+radius,lo,hi))return;
 V d=b-a;b=a+d*hi;a=a+d*lo;
 int cols=MX/TerrainCell,rows=(MY+TerrainCell-1)/TerrainCell;
 if(cols<=0||rows<=0)return;
 int x0=std::max(0,int(std::floor((std::min(a.x,b.x)-radius)/TerrainCell)));
 int x1=std::min(cols-1,int(std::floor((std::max(a.x,b.x)+radius)/TerrainCell)));
 int y0=std::max(0,int(std::floor((std::min(a.y,b.y)-radius)/TerrainCell)));
 int y1=std::min(rows-1,int(std::floor((std::max(a.y,b.y)+radius)/TerrainCell)));
 for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x){
  double l=x*TerrainCell,t=y*TerrainCell;
  double r=std::min(double(MX),l+TerrainCell),s=std::min(double(MY),t+TerrainCell);
  double u,v;
  double distance=0;
  if(!clip(a,b,l,t,r,s,u,v)){
   distance=std::min(pointBox2(a,l,t,r,s),pointBox2(b,l,t,r,s));
   for(V p:{V{l,t},V{r,t},V{l,s},V{r,s}})
    distance=std::min(distance,pointSegment2(p,a,b));
  }
  if(distance>radius*radius+1e-8)continue;
  int key=terrainKey({l+.5,t+.5});
  cells.insert(key);
  auto [i,inserted]=surfaces.emplace(key,static_cast<unsigned char>(kind));
  if(!inserted)i->second=std::max(i->second,static_cast<unsigned char>(kind));
 }
}
inline void raster(V a,V b,int kind){raster(a,b,kind,roadEdits,networkSurface);}
inline void addStroke(V a,V b,U color){
 double lo,hi;
 if(!clip(a,b,0,0,MX,MY,lo,hi))return;
 V d=b-a;b=a+d*hi;a=a+d*lo;
 if(length(b-a)<1e-8)return;
 std::size_t id=strokes.size();strokes.push_back({a,b,color});
 int x0=int(std::floor((std::min(a.x,b.x)-markWidth)/bucketSize));
 int x1=int(std::floor((std::max(a.x,b.x)+markWidth)/bucketSize));
 int y0=int(std::floor((std::min(a.y,b.y)-markWidth)/bucketSize));
 int y1=int(std::floor((std::max(a.y,b.y)+markWidth)/bucketSize));
 for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x)
  buckets[bucket(x,y)].push_back(id);
}
inline void segment(V a,V b,int kind,double &travel,std::size_t road){
 double n=length(b-a);
 if(!std::isfinite(n))return;
 raster(a,b,kind);
 if(n<1e-8)return;
 {
  double radius=roadWidth(kind)*.5+TerrainCell,lo,hi;
  if(clip(a,b,-radius,-radius,MX+radius,MY+radius,lo,hi)){
   V start=a+(b-a)*lo,end=a+(b-a)*hi;
   if(length(end-start)>1e-8){
    std::size_t id=centerlines.size();centerlines.push_back({start,end,kind,road});
    int x0=int(std::floor((std::min(start.x,end.x)-radius)/bucketSize));
    int x1=int(std::floor((std::max(start.x,end.x)+radius)/bucketSize));
    int y0=int(std::floor((std::min(start.y,end.y)-radius)/bucketSize));
    int y1=int(std::floor((std::max(start.y,end.y)+radius)/bucketSize));
    for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x)
     centerBuckets[bucket(x,y)].push_back(id);
   }
  }
 }
 if(kind){
  V direction=(b-a)*(1/n),normal{-direction.y,direction.x};
  // Every asphalt lane is 48 units wide. Only the center divider is yellow.
  int halfLanes=kind;
  double lo,hi;
  double margin=roadWidth(kind)*.5;
  if(!clip(a,b,-margin,-margin,MX+margin,MY+margin,lo,hi)){
   travel+=n;return;
  }
  double at=n*lo,end=n*hi;
  while(at<end){
   double phase=std::fmod(travel+at,dashPeriod);
   double step=std::min(end-at,(phase<dashLength?dashLength:dashPeriod)-phase);
   if(step<1e-8){at=std::min(end,at+1e-7);continue;}
   if(phase<dashLength){
    for(int lane=1-halfLanes;lane<halfLanes;++lane){
     V shift=normal*(lane*48.);
     addStroke(a+direction*at+shift,a+direction*(at+step)+shift,lane?white:gold);
    }
   }
   at+=step;
  }
 }
 travel=std::fmod(travel+n,dashPeriod);
}
// Streaming cubic subdivision avoids a dense, intermediate world-sized curve.
template<class Emit>
inline void flatten(V a,V b,V c,V d,int depth,Emit &emit){
 double chord=length(d-a);
 bool flat=pointSegment2(b,a,d)<=1&&pointSegment2(c,a,d)<=1;
 if(depth==18||(flat&&chord<=16)){emit(a,d);return;}
 V ab=(a+b)*.5,bc=(b+c)*.5,cd=(c+d)*.5;
 V abc=(ab+bc)*.5,bcd=(bc+cd)*.5,m=(abc+bcd)*.5;
 // An entirely off-map flat piece need not be subdivided to cell resolution.
 double margin=160;
 if(flat&&(std::max({a.x,b.x,c.x,d.x})<-margin||
           std::min({a.x,b.x,c.x,d.x})>MX+margin||
           std::max({a.y,b.y,c.y,d.y})<-margin||
           std::min({a.y,b.y,c.y,d.y})>MY+margin)){
  emit(a,d);return;
 }
 flatten(a,ab,abc,m,depth+1,emit);
 flatten(m,bcd,cd,d,depth+1,emit);
}
template<class Emit>
inline void pathSegments(const RoadPath &path,Emit &emit){
 for(std::size_t i=0;i<path.nodes.size();++i){
  if(!finite(path.nodes[i]))continue;
  if(i+1==path.nodes.size()||!finite(path.nodes[i+1])){
   emit(path.nodes[i],path.nodes[i]);continue;
  }
  V a=path.nodes[i],d=path.nodes[i+1];
  V prev=i&&finite(path.nodes[i-1])?path.nodes[i-1]:a;
  V next=i+2<path.nodes.size()&&finite(path.nodes[i+2])?path.nodes[i+2]:d;
  V c1=a+(d-prev)*(1./6),c2=d-(next-a)*(1./6);
  if(!finite(c1)||!finite(c2))continue;
  flatten(a,c1,c2,d,0,emit);
 }
}
inline bool allowed(V p,bool automatic,int manualKey){
 if(p.x<0||p.y<0||p.x>=MX||p.y>=MY)return false;
 int key=terrainKey(p);
 if(!roadEdits.count(key))return false;
 auto surface=networkSurface.find(key);
 if(automatic)return surface!=networkSurface.end()&&surface->second!=0&&!roadMarks.count(key);
 return key==manualKey;
}
// Use the nearest world-stroke sample for masks: a low-zoom pixel's center
// can lie several cells away from the road it represents.
inline void drawStroke(const Stroke &stroke,V camera,double scale,bool automatic,int key=-1){
 V center{480,270};
 V a=(stroke.a-camera)*scale+center,b=(stroke.b-camera)*scale+center;
 V screenStart=a,screenDelta=b-a;
 double screenLength2=dot(screenDelta,screenDelta);
 double lo,hi,r=std::max(.5,markWidth*.5*scale);
 if(!clip(a,b,-r,-r,960+r,540+r,lo,hi))return;
 V delta=b-a;b=a+delta*hi;a=a+delta*lo;
 double n=length(b-a);if(n<1e-8)return;
 V u=(b-a)*(1/n),v{-u.y*r,u.x*r};
 V polygon[]={a-u*r+v,b+u*r+v,b+u*r-v,a-u*r-v};
 int y0=int(std::clamp(std::floor(std::min({polygon[0].y,polygon[1].y,polygon[2].y,polygon[3].y})),0.,540.));
 int y1=int(std::clamp(std::ceil(std::max({polygon[0].y,polygon[1].y,polygon[2].y,polygon[3].y})),-1.,539.));
 for(int y=y0;y<=y1;++y){
  double scan=y+.5,left=960,right=0;
  for(int i=0;i<4;++i){
   V p=polygon[i],q=polygon[(i+1)%4];
   if((p.y<=scan&&q.y>scan)||(q.y<=scan&&p.y>scan)){
    double x=p.x+(q.x-p.x)*(scan-p.y)/(q.y-p.y);
    left=std::min(left,x);right=std::max(right,x);
   }
  }
  int start=-1;
  int x0=int(std::clamp(std::ceil(left-.5),0.,960.));
  int x1=int(std::clamp(std::floor(right-.5),-1.,959.));
  for(int x=x0;x<=x1;++x){
   double t=std::clamp(dot(V{x+.5,y+.5}-screenStart,screenDelta)/screenLength2,0.,1.);
   V sample=stroke.a+(stroke.b-stroke.a)*t;
   bool ok=allowed(sample,automatic,key);
   if(ok&&start<0)start=x;
   if(!ok&&start>=0){::b(start,y,x-start,1,stroke.color);start=-1;}
  }
  if(start>=0)::b(start,y,x1-start+1,1,stroke.color);
 }
}
}

// Preview points use the same streaming subdivision as the road cache.
inline std::vector<V> roadCurve(const RoadPath &path){
 std::vector<V> curve;
 auto emit=[&](V a,V b){
  if(curve.empty()||curve.back().x!=a.x||curve.back().y!=a.y)curve.push_back(a);
  if(a.x!=b.x||a.y!=b.y)curve.push_back(b);
 };
 vice_road_detail::pathSegments(path,emit);
 return curve;
}

// Call after restoring legacy painted roads. This never clears roadEdits.
// Rebuild again after changing paths or map dimensions; marks need no rebuild.
inline void rebuildNetworkRoads(){
 using namespace vice_road_detail;
 static std::vector<RoadPath> cachedPaths;
 static int cachedWidth=-1,cachedHeight=-1;
 bool unchanged=cachedWidth==MX&&cachedHeight==MY&&cachedPaths.size()==roadPaths.size();
 if(unchanged)for(std::size_t i=0;i<roadPaths.size()&&unchanged;i++){
  const auto &a=cachedPaths[i],&b=roadPaths[i];
  if(a.kind!=b.kind||a.nodes.size()!=b.nodes.size()){unchanged=false;break;}
  for(std::size_t j=0;j<a.nodes.size();j++)
   if(a.nodes[j].x!=b.nodes[j].x||a.nodes[j].y!=b.nodes[j].y){unchanged=false;break;}
 }
 if(unchanged){
  for(const auto &[key,kind]:networkSurface){(void)kind;roadEdits.insert(key);}
  return;
 }
 cachedPaths=roadPaths;cachedWidth=MX;cachedHeight=MY;
 ++roadGeneration;
 networkSurface.clear();strokes.clear();buckets.clear();
 centerlines.clear();centerBuckets.clear();
 if(MX<TerrainCell||MY<=0)return;
 for(std::size_t i=0;i<roadPaths.size();++i){
  const auto &path=roadPaths[i];
  int kind=std::clamp(path.kind,0,3);
  double travel=0;
  auto emit=[&](V a,V b){segment(a,b,kind,travel,i);};
  pathSegments(path,emit);
 }
}

inline int roadPathAt(V p,double tolerance){
 using namespace vice_road_detail;
 if(!finite(p)||!std::isfinite(tolerance)||tolerance<0||p.x<0||p.y<0||p.x>=MX||p.y>=MY)return -1;
 int x0=int(std::floor((p.x-tolerance)/bucketSize)),x1=int(std::floor((p.x+tolerance)/bucketSize));
 int y0=int(std::floor((p.y-tolerance)/bucketSize)),y1=int(std::floor((p.y+tolerance)/bucketSize));
 std::unordered_set<std::size_t> seen;
 double best=1e100;int result=-1;
 auto scan=[&](const std::vector<std::size_t> &ids){
  for(auto id:ids)if(seen.insert(id).second){
   const auto &s=centerlines[id];
   double distance=pointSegment2(p,s.a,s.b);
   double radius=std::max(tolerance,roadWidth(s.kind)*.5+TerrainCell*.5);
   if(distance<=radius*radius&&(distance<best||(distance==best&&int(s.road)>result))){
    best=distance;result=int(s.road);
   }
  }
 };
 std::uint64_t count=std::uint64_t(x1-x0+1)*std::uint64_t(y1-y0+1);
 if(count>centerBuckets.size()){
  for(const auto &[encoded,ids]:centerBuckets){
   int x=std::int32_t(encoded>>32),y=std::int32_t(encoded&0xffffffffu);
   if(x>=x0&&x<=x1&&y>=y0&&y<=y1)scan(ids);
  }
 }else{
  for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x){
   auto i=centerBuckets.find(bucket(x,y));
   if(i!=centerBuckets.end())scan(i->second);
  }
 }
 return result;
}

// Stateless initial/explicit alignment lookup, including dirt; no following.
// Tangents face the vehicle (modulo PI); heading agreement resolves intersections.
inline bool roadAngleAt(V p,double vehicleAngle,double &angle){
 using namespace vice_road_detail;
 if(!finite(p)||!std::isfinite(vehicleAngle)||p.x<0||p.y<0||p.x>=MX||p.y>=MY)return false;
 auto found=centerBuckets.find(bucket(int(p.x/bucketSize),int(p.y/bucketSize)));
 if(found==centerBuckets.end())return false;
 constexpr double pi=3.14159265358979323846;
 double best=1e100,result=vehicleAngle;
 bool hit=false;
 for(auto id:found->second){
  const auto &s=centerlines[id];
  V d=s.b-s.a;
  double distance=std::sqrt(pointSegment2(p,s.a,s.b));
  double radius=roadWidth(s.kind)*.5+TerrainCell;
  if(distance>radius)continue;
  double delta=std::remainder(std::atan2(d.y,d.x)-std::remainder(vehicleAngle,2*pi),pi);
  double score=distance/radius+std::abs(delta)*.75;
  if(score<best){best=score;result=vehicleAngle+delta;hit=true;}
 }
 if(hit)angle=result;
 return hit;
}

inline void drawNetworkRoads(V camera,double scale){
 using namespace vice_road_detail;
 if(!finite(camera)||!std::isfinite(scale)||scale<=0||MX<TerrainCell||MY<=0)return;
 double margin=std::max(roadWidth(3)*.5,.5/scale);
 double left=std::max(0.,camera.x-480/scale-margin);
 double right=std::min(double(MX),camera.x+480/scale+margin);
 double top=std::max(0.,camera.y-270/scale-margin);
 double bottom=std::min(double(MY),camera.y+270/scale+margin);
 if(left>right||top>bottom)return;
 if(scale<=1./32){
  struct OverviewCache{unsigned generation=0;std::vector<Centerline> segments;};
  static std::array<OverviewCache,3> caches;
  int level=scale<=1./512?2:scale<=1./128?1:0;
  double tolerance=level==2?128:level==1?32:8;
  auto &cache=caches[level];
  if(cache.generation!=roadGeneration){
   cache.segments.clear();
   for(std::size_t first=0;first<centerlines.size();){
    std::size_t end=first+1;
    while(end<centerlines.size()&&centerlines[end].road==centerlines[first].road&&
          centerlines[end-1].b.x==centerlines[end].a.x&&centerlines[end-1].b.y==centerlines[end].a.y)end++;
    std::vector<V> points;points.reserve(end-first+1);points.push_back(centerlines[first].a);
    for(std::size_t i=first;i<end;i++)points.push_back(centerlines[i].b);
    std::vector<unsigned char> keep(points.size());keep.front()=keep.back()=1;
    std::vector<std::pair<std::size_t,std::size_t>> pending{{0,points.size()-1}};
    while(!pending.empty()){
     auto [a,b]=pending.back();pending.pop_back();
     double greatest=tolerance*tolerance;std::size_t split=0;
     for(std::size_t i=a+1;i<b;i++){
      double distance=pointSegment2(points[i],points[a],points[b]);
      if(distance>greatest){greatest=distance;split=i;}
     }
     if(split){keep[split]=1;pending.push_back({a,split});pending.push_back({split,b});}
    }
    std::size_t previous=0;
    for(std::size_t i=1;i<points.size();i++)if(keep[i]){
     cache.segments.push_back({points[previous],points[i],centerlines[first].kind,centerlines[first].road});previous=i;
    }
    first=end;
   }
   cache.generation=roadGeneration;
  }
  for(int dirt=1;dirt>=0;dirt--)for(const auto &s:cache.segments){
   if((s.kind==0)!=bool(dirt)||std::max(s.a.x,s.b.x)<left||std::min(s.a.x,s.b.x)>right||
      std::max(s.a.y,s.b.y)<top||std::min(s.a.y,s.b.y)>bottom)continue;
   drawSurfaceSegment(s.a,s.b,roadWidth(s.kind),camera,scale,networkRoadColor(s.kind));
  }
  return;
 }
 std::unordered_set<std::size_t> seen;
 int x0=int(left/bucketSize),x1=int(right/bucketSize);
 int y0=int(top/bucketSize),y1=int(bottom/bucketSize);
 std::uint64_t count=std::uint64_t(x1-x0+1)*std::uint64_t(y1-y0+1);
 if(count>centerlines.size()){
  for(std::size_t i=0;i<centerlines.size();i++){
   const auto &s=centerlines[i];
   if(std::max(s.a.x,s.b.x)>=left&&std::min(s.a.x,s.b.x)<=right&&
      std::max(s.a.y,s.b.y)>=top&&std::min(s.a.y,s.b.y)<=bottom)seen.insert(i);
  }
 }else if(count>centerBuckets.size()){
  for(const auto &[encoded,ids]:centerBuckets){
   int x=std::int32_t(encoded>>32),y=std::int32_t(encoded&0xffffffffu);
   if(x>=x0&&x<=x1&&y>=y0&&y<=y1)seen.insert(ids.begin(),ids.end());
  }
 }else{
  for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x){
   auto i=centerBuckets.find(bucket(x,y));
   if(i!=centerBuckets.end())seen.insert(i->second.begin(),i->second.end());
  }
 }
 std::vector<std::size_t> visible(seen.begin(),seen.end());
 std::sort(visible.begin(),visible.end(),[](std::size_t a,std::size_t b){
  bool dirtA=centerlines[a].kind==0,dirtB=centerlines[b].kind==0;
  return dirtA!=dirtB?dirtA:a<b;
 });
 for(auto id:visible){
  const auto &s=centerlines[id];
  drawSurfaceSegment(s.a,s.b,roadWidth(s.kind),camera,scale,networkRoadColor(s.kind));
 }
}

inline void drawNetworkMarkings(V camera,double scale){
 using namespace vice_road_detail;
 if(!finite(camera)||!std::isfinite(scale)||scale<=0||MX<TerrainCell||MY<=0)return;
 double margin=std::max(markWidth,.5/scale);
 double left=std::max(0.,camera.x-480/scale-margin);
 double right=std::min(double(MX),camera.x+480/scale+margin);
 double top=std::max(0.,camera.y-270/scale-margin);
 double bottom=std::min(double(MY),camera.y+270/scale+margin);
 if(left>right||top>bottom)return;
 origin();
 std::unordered_set<std::size_t> seen;
 int x0=int(left/bucketSize),x1=int(right/bucketSize);
 int y0=int(top/bucketSize),y1=int(bottom/bucketSize);
 std::uint64_t count=std::uint64_t(x1-x0+1)*std::uint64_t(y1-y0+1);
 if(count>buckets.size()){
  for(const auto &[encoded,ids]:buckets){
   int x=std::int32_t(encoded>>32),y=std::int32_t(encoded&0xffffffffu);
   if(x>=x0&&x<=x1&&y>=y0&&y<=y1)seen.insert(ids.begin(),ids.end());
  }
 }else{
  for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x){
   auto i=buckets.find(bucket(x,y));
   if(i!=buckets.end())seen.insert(i->second.begin(),i->second.end());
  }
 }
 std::vector<std::size_t> visible(seen.begin(),seen.end());
 std::sort(visible.begin(),visible.end());
 for(auto id:visible)drawStroke(strokes[id],camera,scale,true);
 int cols=MX/TerrainCell;
 for(const auto &[key,encoded]:roadMarks){
  int type=encoded&3;
  if(key<0||encoded<0||(type!=1&&type!=2))continue;
  double x=(key%cols+.5)*TerrainCell,y=(key/cols+.5)*TerrainCell;
  if(x<left-TerrainCell||x>right+TerrainCell||y<top-TerrainCell||y>bottom+TerrainCell)continue;
  V p{x,y},heading;
  switch((encoded>>2)&3){
   case 0:heading={1,0};break;
   case 1:heading={0,1};break;
   case 2:heading={-1,0};break;
   default:heading={0,-1};break;
  }
  drawStroke({p-heading*12,p+heading*12,type==1?gold:white},camera,scale,false,key);
 }
 // Rendering uses absolute screen coordinates and leaves the origin at zero.
}
