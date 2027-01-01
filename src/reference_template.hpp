#pragma once
#include "tracks.hpp"

struct ReferenceTemplate {
 vector<Prop> objects;
 vector<RoadPath> roads;
} referenceTemplate;
vector<V> fishingPiers;

// The reference picture's name and shield text, which hides the ground under it.
constexpr int referenceLabels[][4]={{187,188,255,236},{670,285,780,318},{400,370,516,398},
 {450,692,540,726},{436,186,464,213},{643,86,671,113},{644,340,671,367}};

// Rebuild the hidden ground by mirroring what lies just above and below each label.
ReferenceImage referenceLayout(){
 ReferenceImage layout=imageMap;
 const int w=layout.width;
 for(auto [l,t,r,bottom]:referenceLabels)for(int y=t;y<=bottom;y++)for(int x=l;x<=r;x++){
  int from=y<(t+bottom)/2?2*t-1-y:2*bottom+1-y;
  layout.pixels[size_t(y)*w+x]=imageMap.pixels[size_t(from)*w+x];
 }
 // Level the race sites and build up the last island for the old base.
 for(int t=0;t<trackCount;t++){
  auto course=trackCourse(t);double reach=t==dragTrack?8:3.5;
  vector<V> lane={course[0],trackGate(t)};
  for(int y=0;y<layout.height;y++)for(int x=0;x<w;x++)
   if(trackGap({x+.5,y+.5},course)<reach||trackGap({x+.5,y+.5},lane)<3)layout.pixels[size_t(y)*w+x]=0x000040;
 }
 return layout;
}

bool onTrack(V q,double reach){
 for(int t=0;t<trackCount;t++)if(trackGap(q,trackCourse(t))<reach)return true;
 return false;
}

// Join every stranded group of roads to the network with a dry dirt link, or drop
// its streets when none can be built. Returns the new end of the street range.
size_t connectRoads(size_t firstStreet,const ReferenceImage &layout){
 auto &roads=referenceTemplate.roads;
 const size_t count=roads.size();
 vector<vector<V>> samples(count);
 unordered_map<int,vector<pair<V,int>>> grid;
 auto key=[](int x,int y){return y*4096+x;};
 for(size_t r=0;r<count;r++){
  auto curve=roadCurve(roads[r]);
  for(size_t i=1;i<curve.size();i++){
   V d=curve[i]-curve[i-1];int steps=max(1,int(ceil(d.len()/32)));
   for(int j=0;j<=steps;j++){
    V p=curve[i-1]+d*(j/double(steps));samples[r].push_back(p);
    grid[key(int(floor(p.x/128)),int(floor(p.y/128)))].push_back({p,int(r)});
   }
  }
 }
 vector<int> parent(count);
 for(size_t r=0;r<count;r++)parent[r]=int(r);
 auto root=[&](int r){while(parent[r]!=r)r=parent[r]=parent[parent[r]];return r;};
 for(size_t r=0;r<count;r++)for(V p:samples[r]){
  int cx=int(floor(p.x/128)),cy=int(floor(p.y/128));
  for(int y=cy-3;y<=cy+3;y++)for(int x=cx-3;x<=cx+3;x++){
   auto cell=grid.find(key(x,y));if(cell==grid.end())continue;
   for(auto &[q,other]:cell->second)
    if(root(other)!=root(int(r))&&(q-p).len()<(roadWidth(roads[r].kind)+roadWidth(roads[other].kind))*.5+8)
     parent[root(other)]=root(int(r));
  }
 }
 auto dry=[&](V a,V b){
  int steps=max(1,int(ceil((b-a).len()/32)));
  for(int i=0;i<=steps;i++){
   V q=(a+(b-a)*(i/double(steps))-imageMapOrigin())*(1./imageScale);
   int x=int(q.x),y=int(q.y);
   if(x<0||y<0||x>=layout.width||y>=layout.height||
      (layout.pixels[size_t(y)*layout.width+x]&0xff0000))return false;
  }
  return true;
 };
 vector<bool> dropped(count);
 for(size_t r=0;r<count;r++){
  int group=root(int(r));
  if(group==root(0)||dropped[r])continue;
  double best=40*imageScale;V from,to;bool found=false;
  for(size_t m=0;m<count;m++)if(root(int(m))==group)
   for(size_t i=0;i<samples[m].size();i+=4){
    V p=samples[m][i];
    int cx=int(floor(p.x/128)),cy=int(floor(p.y/128));
    for(int ring=0;(ring-1)*128<best;ring++)
     for(int y=cy-ring;y<=cy+ring;y++)for(int x=cx-ring;x<=cx+ring;x+=(abs(y-cy)==ring?1:max(1,ring*2))){
      auto cell=grid.find(key(x,y));if(cell==grid.end())continue;
      for(auto &[q,other]:cell->second)
       if((q-p).len()<best&&root(other)==root(0)&&dry(p,q)){best=(q-p).len();from=p;to=q;found=true;}
     }
   }
  if(found){
   RoadPath link;link.kind=0;link.nodes={from,to};roads.push_back(link);
   parent[group]=root(0);
  }else for(size_t m=0;m<count;m++)if(root(int(m))==group)dropped[m]=true;
 }
 vector<RoadPath> kept;
 size_t streets=0;
 for(size_t r=0;r<roads.size();r++){
  if(r<count&&dropped[r]&&r>=firstStreet)continue;
  kept.push_back(roads[r]);
  if(r<count)streets=kept.size();
 }
 roads=move(kept);
 return streets;
}

bool prepareReferenceTemplate(){
 if(imageMap.width!=920||imageMap.height!=822||imageMap.pixels.size()!=size_t(920*822))return false;
 referenceTemplate={};imageGround=imageMap;
 const ReferenceImage layout=referenceLayout();
 int w=imageMap.width,h=imageMap.height;
 vector<unsigned char> mask(size_t(w)*h),visited(size_t(w)*h);
 auto point=[](double x,double y){return imageMapOrigin()+V{x*imageScale,y*imageScale};};
 auto path=[&](int kind,initializer_list<V> points){
  RoadPath road;road.kind=kind;
  for(V p:points)road.nodes.push_back(point(p.x,p.y));
  referenceTemplate.roads.push_back(move(road));
 };
 path(2,{{169,194},{193,194},{320,194},{450,195},{551,213},{653,213},{790,213}});
 path(2,{{655,0},{657,101},{675,181},{662,245},{658,355},{657,435},{638,511},{615,570},{589,591}});
 path(1,{{102,0},{110,61},{154,111},{197,165},{205,227},{224,305},{241,347},
  {286,395},{345,432},{379,477},{389,522},{411,572},{451,592},{526,599},{589,591}});
 path(1,{{615,570},{645,619},{658,644},{620,668},{560,685},{475,701},{381,713},
  {278,727},{187,736},{83,755},{48,781}});
 path(1,{{206,270},{311,270},{430,270},{537,270},{618,303}});
 path(1,{{224,305},{312,303},{430,303},{535,303},{617,347}});
 path(1,{{348,0},{347,112},{322,195}});
 path(1,{{557,0},{557,158},{619,158}});
 // Race tracks, each with a short access road from its start line.
 const size_t publicRoads=referenceTemplate.roads.size();
 for(int t=0;t<trackCount;t++){
  RoadPath road;road.kind=raceTracks[t].road;
  for(V p:trackCourse(t))road.nodes.push_back(point(p.x,p.y));
  referenceTemplate.roads.push_back(move(road));
  V gate=trackCourse(t)[0],best=trackGate(t);
  // Meet the public road where it really runs, curves and all.
  double near=1e18;V joint;
  for(size_t r=0;r<publicRoads;r++)for(V p:roadCurve(referenceTemplate.roads[r])){
   V q=(p-imageMapOrigin())*(1./imageScale);
   if((q-best).len()<near){near=(q-best).len();joint=q;}
  }
  path(raceTracks[t].road?1:0,{gate,near<20?joint:best});
 }
 // The Keys airfield shares the existing drag runway.
 for(int i=0;i<2;i++)path(3,{airportSites[i].a,airportSites[i].b});
 path(1,{{630,535},{638,511}});
 path(1,{{230,276},{224,270}});
 path(1,{{655,535},{655,539}});
 path(1,{{665,535},{665,539}});
 path(1,{{240,276},{240,279}});
 path(1,{{253,276},{253,279}});
 path(1,{{82,775.4},{82,778}});
 path(1,{{90,771.7},{90,774}});
 size_t firstStreet=referenceTemplate.roads.size();
 // Town streets stop at the shore instead of running into the sea.
 auto street=[&](int kind,V a,V b){
  auto wet=[&](V p){
   if(airportReserve(p))return true;
   for(int dy=-2;dy<=2;dy++)for(int dx=-2;dx<=2;dx++){
    int x=int(p.x)+dx,y=int(p.y)+dy;
    if(x>=0&&y>=0&&x<w&&y<h&&(layout.pixels[size_t(y)*w+x]&0xff0000))return true;
   }
   return false;
  };
  V along=(b-a)*(1./(b-a).len());
  double length=(b-a).len(),from=-1;
  for(double t=0;t<=length+1;t++){
   bool dry=t<=length&&!wet(a+along*t);
   if(dry&&from<0)from=t;
   if(!dry&&from>=0){
    V start=a+along*from,end=a+along*(t-1);
    if(t-1-from>=8)path(kind,{start,end});
    from=-1;
   }
  }
 };
 for(int x=625;x<=769;x+=12){
  int end=x<650?530:x<700?490:x<735?445:385;
  street(1,{double(x),18},{double(x),double(end)});
 }
 for(int y=30;y<=480;y+=13){
  int right=y<320?780:max(690,780-(y-320)/2);
  street(1,{620.,double(y)},{double(right),double(y)});
 }
 for(int x=169;x<=271;x+=17)street(1,{double(x),169},{double(x),292});
 for(int y=176;y<=286;y+=16)street(1,{160.,double(y)},{286.,double(y)});
 for(int x=397;x<=541;x+=16)street(1,{double(x),690},{double(x),735});
 for(int y=697;y<=729;y+=16)street(1,{385.,double(y)},{550.,double(y)});
 // The old fishing village reaches west from town down to the cove.
 for(int y:{208,224})street(1,{112,double(y)},{160,double(y)});
 for(int x:{122,137,152})street(1,{double(x),200},{double(x),238});
 street(0,{112,216},{169,216});
 // A dirt back road runs through the middle of every town block.
 for(int y=30;y+13<=480;y+=13){
  int right=y<320?780:max(690,780-(y-320)/2);
  street(0,{620.,y+6.5},{double(right),y+6.5});
 }
 for(int y=176;y+16<=286;y+=16)street(0,{160.,y+8.},{286.,y+8.});
 for(int y=697;y+16<=729;y+=16)street(0,{385.,y+8.},{550.,y+8.});
 const size_t streetsEnd=connectRoads(firstStreet,layout);

 for(const auto &road:referenceTemplate.roads){
  auto curve=roadCurve(road);
  double radius=roadWidth(road.kind)/(2*imageScale)+.5;
  for(size_t i=1;i<curve.size();i++){
   V a=(curve[i-1]-imageMapOrigin())*(1./imageScale),b=(curve[i]-imageMapOrigin())*(1./imageScale);
   V d=b-a;int steps=max(1,int(ceil(max(abs(d.x),abs(d.y))*2)));
   for(int j=0;j<=steps;j++){
    V p=a+d*(j/double(steps));
    for(int y=max(0,int(floor(p.y-radius)));y<=min(h-1,int(ceil(p.y+radius)));y++)
     for(int x=max(0,int(floor(p.x-radius)));x<=min(w-1,int(ceil(p.x+radius)));x++)
      if(hypot(x+.5-p.x,y+.5-p.y)<=radius)mask[size_t(y)*w+x]=1;
   }
  }
 }

 auto roof=[&](int x,int y){
  size_t i=size_t(y)*w+x;
  if(mask[i])return false;
  return (layout.pixels[i]&0x00ff00)!=0;
 };
 auto town=[&](int left,int top,int right,int bottom){
  vector<int> component;
  for(int y=top;y<bottom;y++)for(int x=left;x<right;x++){
   int start=y*w+x;
   if(visited[start]||!roof(x,y))continue;
   component.clear();component.push_back(start);visited[start]=1;
   int x0=x,x1=x,y0=y,y1=y;
   for(size_t i=0;i<component.size();i++){
    int q=component[i],qx=q%w,qy=q/w;
    x0=min(x0,qx);x1=max(x1,qx);y0=min(y0,qy);y1=max(y1,qy);
    for(auto [dx,dy]:array<pair<int,int>,4>{{{1,0},{-1,0},{0,1},{0,-1}}}){
     int nx=qx+dx,ny=qy+dy;
     if(nx<left||nx>=right||ny<top||ny>=bottom)continue;
     int n=ny*w+nx;
     if(!visited[n]&&roof(nx,ny)){visited[n]=1;component.push_back(n);}
    }
   }
   if(component.size()<2||component.size()>60||x1-x0>=14||y1-y0>=14)continue;
   for(int q:component)mask[q]=1;
  }
 };
 town(605,5,788,560);town(158,162,291,302);town(385,678,557,742);

 // Infer the ground underneath roads and buildings from neighboring layout cells.
 vector<int> nearest(size_t(w)*h,-1),queue;
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;if(mask[i])continue;
  if((x&&mask[i-1])||(x+1<w&&mask[i+1])||(y&&mask[i-w])||(y+1<h&&mask[i+w])){
   nearest[i]=i;queue.push_back(i);
  }
 }
 if(queue.empty())return false;
 for(size_t i=0;i<queue.size();i++){
  int q=queue[i],x=q%w,y=q/w;
  for(auto [dx,dy]:array<pair<int,int>,4>{{{1,0},{-1,0},{0,1},{0,-1}}}){
   int nx=x+dx,ny=y+dy;if(nx<0||nx>=w||ny<0||ny>=h)continue;
   int n=ny*w+nx;
   if(mask[n]&&nearest[n]<0){nearest[n]=nearest[q];queue.push_back(n);}
  }
 }
 referenceWater.assign(mask.size(),0);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;
  if(mask[i]&&nearest[i]<0)return false;
  U cell=layout.pixels[mask[i]?nearest[i]:i];
  referenceWater[i]=x<12||x>=w-10||(cell&0xff0000)!=0;
 }
 vector<unsigned char> ocean(mask.size()),distance(mask.size(),255);
 queue.clear();
 auto seedOcean=[&](int i){if(referenceWater[i]&&!ocean[i]){ocean[i]=1;queue.push_back(i);}};
 for(int x=0;x<w;x++){seedOcean(x);seedOcean((h-1)*w+x);}
 for(int y=0;y<h;y++){seedOcean(y*w);seedOcean(y*w+w-1);}
 for(size_t i=0;i<queue.size();i++){
  int q=queue[i],x=q%w,y=q/w;
  for(auto [dx,dy]:array<pair<int,int>,4>{{{1,0},{-1,0},{0,1},{0,-1}}}){
   int nx=x+dx,ny=y+dy;if(nx>=0&&nx<w&&ny>=0&&ny<h)seedOcean(ny*w+nx);
  }
 }
 vector<unsigned char> checked(mask.size());
 vector<int> pond;
 for(int y=1;y<h-1;y++)for(int x=1;x<w-1;x++){
  int start=y*w+x;
  if(!referenceWater[start]||ocean[start]||checked[start])continue;
  pond.clear();pond.push_back(start);checked[start]=1;
  bool glades=false,crossed=false;
  for(size_t i=0;i<pond.size();i++){
   int q=pond[i],qx=q%w,qy=q/w;
   crossed|=mask[q]!=0;
   glades|=qx>230&&qx<610&&qy>275&&qy<610;
   for(auto [dx,dy]:array<pair<int,int>,4>{{{1,0},{-1,0},{0,1},{0,-1}}}){
    int nx=qx+dx,ny=qy+dy;if(nx<0||nx>=w||ny<0||ny>=h)continue;
    int n=ny*w+nx;
    if(referenceWater[n]&&!ocean[n]&&!checked[n]){checked[n]=1;pond.push_back(n);}
   }
  }
  // Small ponds that a road would run through are filled in.
  if(pond.size()<size_t(crossed?80:glades?5:24))for(int q:pond)referenceWater[q]=0;
 }
 queue.clear();
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;
  if((x&&ocean[i]!=ocean[i-1])||(y&&ocean[i]!=ocean[i-w])){
   distance[i]=0;queue.push_back(i);
  }
 }
 for(size_t i=0;i<queue.size();i++){
  int q=queue[i],x=q%w,y=q/w;if(distance[q]>=12)continue;
  for(auto [dx,dy]:array<pair<int,int>,4>{{{1,0},{-1,0},{0,1},{0,-1}}}){
   int nx=x+dx,ny=y+dy;if(nx<0||nx>=w||ny<0||ny>=h)continue;
   int n=ny*w+nx;
   if(distance[n]>distance[q]+1){distance[n]=distance[q]+1;queue.push_back(n);}
  }
 }
 constexpr U fields[]={0x769546,0x829c50,0x6f9344,0x96a25a,0x698841,0x899f52};
 constexpr U grass[]={0x60843d,0x688d42,0x72954a,0x597f39,0x76964b};
 constexpr U marsh[]={0x3e6e32,0x487839,0x4e7e38,0x567d3b,0x477132};
 constexpr U urban[]={0x82907a,0x929988,0x858f7c,0x9a9c8b,0x778979};
 vector<int> density(size_t(w+1)*(h+1));
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=(y+1)*(w+1)+x+1;
  density[i]=density[i-1]+density[i-(w+1)]-density[i-(w+2)]+
   ((layout.pixels[size_t(y)*w+x]&0x00ff00)!=0?1:0);
 }
 auto urbanDensity=[&](int x,int y){
  int l=max(0,x-8),r=min(w,x+8),t=max(0,y-8),b=min(h,y+8);
  return density[b*(w+1)+r]-density[t*(w+1)+r]-density[b*(w+1)+l]+density[t*(w+1)+l];
 };
 // The hideout swamp beside I-75, an easy run from the roadblock.
 auto swampPocket=[](int x,int y){return hypot(x-470.,(y-214.)*1.4)<15;};
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;unsigned noise=terrainNoise(x/3,y/3);U color;
  if(referenceWater[i]){
   if(!ocean[i])color=noise%4?0x075d78:0x096982;
   else if(distance[i]<3)color=0x40b8a5;
   else if(distance[i]<6)color=0x168f9c;
   else if(distance[i]<12)color=0x08788d;
   else color=0x075572;
  }else if(distance[i]<2)color=0xe1cc8b;
  else if(swampPocket(x,y))color=noise%7<2?0x2f5a52:marsh[noise%5];
  else if(x>230&&x<610&&y>275&&y<610)color=marsh[noise%5];
  else if(((x>605&&x<788&&y<560)||(x>158&&x<291&&y>162&&y<302)||
           (x>385&&x<557&&y>678&&y<742))&&urbanDensity(x,y)>30)
   color=urban[noise%5];
  else if(x>100&&x<610&&y<190){
   unsigned field=terrainNoise(x/32,y/25);
   color=fields[field%6];
   if((x%32==0||y%25==0)&&(field&1))color=0x557c3a;
  }else color=grass[noise%5];
  imageGround.pixels[i]=color;
 }

 // The figure-8 is a dirt track and the swamp run is churned mud.
 for(int t:{0,mudTrack}){
  auto course=trackCourse(t);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++)if(trackGap({x+.5,y+.5},course)<(t?1.4:1.1))
   imageGround.pixels[y*w+x]=t?(terrainNoise(x,y)&1?0x4a3320:0x5a4028):(terrainNoise(x,y)&1?0x9a6a45:0x8b5e3c);
 }

 // Fishing piers run from the village's south shore out into the cove.
 vector<unsigned char> pier(mask.size());
 fishingPiers.clear();
 for(int x:{127,143,157}){
  int y=217;
  while(y<262&&!referenceWater[y*w+x])y++;
  if(y==262)continue;
  fishingPiers.push_back(point(x+.5,y));
  for(int end=y+5;y<end;y++){
   referenceWater[y*w+x]=0;pier[y*w+x]=1;imageGround.pixels[y*w+x]=0x8a6a45;
  }
 }
 auto village=[](V q){return q.x>=112&&q.x<169&&q.y>=200&&q.y<238;};

 // Buildings sit in tidy rows along both sides of every town street and back road.
 unordered_set<int> pavement,built;
 int deliveryVehicles[3]{};
 V safe=point(215,232);safe={floor(safe.x/32)*32+16,floor(safe.y/32)*32+16};
 for(int y=0;y<3;y++)for(int x=0;x<3;x++){
  V p=safe+V{x*32.,y*32.};
  referenceTemplate.objects.push_back({SafeHouse,p,0,1});built.insert(terrainKey(p));
 }
 unordered_map<int,unsigned char> roadSurfaces;
 for(const auto &road:referenceTemplate.roads){
  auto curve=roadCurve(road);
  for(size_t i=1;i<curve.size();i++)
   vice_road_detail::raster(curve[i-1],curve[i],road.kind,pavement,roadSurfaces);
 }
 unordered_set<int> sidewalks;
 for(size_t r=firstStreet;r<streetsEnd;r++){
  const auto &road=referenceTemplate.roads[r];
  if(road.kind!=1||r%3==0)continue;
  auto curve=roadCurve(road);
  for(size_t i=1;i<curve.size();i++){
   V d=curve[i]-curve[i-1];double length=d.len();if(length<1)continue;
   V along=d*(1./length),side=along.left();
   for(double t=0;t<=length;t+=16)for(int sign:{-1,1}){
    V p=curve[i-1]+along*t+side*(sign*(roadWidth(road.kind)*.5+48));
    p={floor(p.x/32)*32+16,floor(p.y/32)*32+16};
    V map=(p-imageMapOrigin())*(1./imageScale);
    int x=int(map.x),y=int(map.y),key=terrainKey(p);
    if(x<0||y<0||x>=w||y>=h||referenceWater[y*w+x]||pier[y*w+x]||
       pavement.count(key)||built.count(key)||(p-safe).len()<180||onTrack(map,5))continue;
    if(sidewalks.insert(key).second)referenceTemplate.objects.push_back({Sidewalk,p,0,1});
   }
  }
 }
 for(int i=0;i<int(size(airportSites));i++){
  const auto &site=airportSites[i];
  auto clearSpot=[&](V at){
   V p=point(at.x,at.y);
   p={floor(p.x/32)*32+16,floor(p.y/32)*32+16};
   for(int r=0;r<=512;r+=32)for(int y=-r;y<=r;y+=32)for(int x=-r;x<=r;x+=32){
    if(max(abs(x),abs(y))!=r)continue;
    V q=p+V{double(x),double(y)},m=(q-imageMapOrigin())*(1./imageScale);
    int mx=int(m.x),my=int(m.y),key=terrainKey(q);
    if(mx<0||my<0||mx>=w||my>=h||referenceWater[my*w+mx]||
       pavement.count(key)||built.count(key)||sidewalks.count(key))continue;
    built.insert(key);return q;
   }
   return V{-1,-1};
  };
  V pad=clearSpot(site.helipad),plane=clearSpot(site.plane);
  for(V apron:{pad,plane})if(apron.x>=0)
   for(int y=-3;y<=3;y++)for(int x=-3;x<=3;x++){
    V q=apron+V{x*32.,y*32.},m=(q-imageMapOrigin())*(1./imageScale);
    int mx=int(m.x),my=int(m.y),key=terrainKey(q);
    if(mx<0||my<0||mx>=w||my>=h||referenceWater[my*w+mx]||
       pavement.count(key)||(built.count(key)&&key!=terrainKey(apron)))continue;
    referenceTemplate.objects.push_back({Paving,q,0,5});
   }
  if(pad.x>=0){
   referenceTemplate.objects.push_back({Helipad,pad,0,5});
   referenceTemplate.objects.push_back({ParkedHelicopter,pad,0,5});
  }
  if(plane.x>=0)referenceTemplate.objects.push_back({ParkedPlane,plane,0,5});
  if(pad.x>=0){
   bool placed=false;
   for(int radius=160;radius<=512&&!placed;radius+=64)for(V direction:{V{0,1},V{0,-1},V{1,0},V{-1,0}}){
    V origin=pad+direction*radius;vector<V> cells;bool clear=true;
    for(int y=0;y<3;y++)for(int x=0;x<5;x++){
     V q=origin+V{x*32.,y*32.},m=(q-imageMapOrigin())*(1./imageScale);
     int mx=int(m.x),my=int(m.y);
     if(mx<0||my<0||mx>=w||my>=h||referenceWater[my*w+mx]||
        (q-pad).len()<96||(plane.x>=0&&(q-plane).len()<96))clear=false;
     for(int dy=-32;dy<=32;dy+=32)for(int dx=-32;dx<=32;dx+=32){
      int key=terrainKey(q+V{double(dx),double(dy)});
      if(pavement.count(key)||built.count(key)||sidewalks.count(key))clear=false;
     }
     cells.push_back(q);
    }
    if(!clear)continue;
    for(V q:cells){built.insert(terrainKey(q));referenceTemplate.objects.push_back({WarehouseLot,q,0,5});}
    placed=true;break;
   }
  }
  if(i<2)for(double t=.1;t<.95;t+=.1){
   V p=point(site.a.x+(site.b.x-site.a.x)*t,site.a.y);
   p={floor(p.x/32)*32+16,floor(p.y/32)*32+16};
   if(pavement.count(terrainKey(p)))referenceTemplate.objects.push_back({RunwayMarking,p,0,5});
  }
 }
 vector<V> phones;
 auto lot=[&](V p,V inward){
  p={floor(p.x/32)*32+16,floor(p.y/32)*32+16};
  V across={-inward.y,inward.x};
  // Buildings are several tiles across so they dwarf the cars beside them.
  auto footprint=[&](int width,int depth){
   vector<V> cells;
   for(int row=0;row<depth;row++)for(int col=0;col<width;col++){
    V cell=p+inward*(row*32.)+across*((col-(width-1)/2)*32.);
    V map=(cell-imageMapOrigin())*(1./imageScale);
    int x=int(map.x),y=int(map.y);
    if(x<0||y<0||x>=w||y>=h||referenceWater[y*w+x]||onTrack(map,5)||swampPocket(x,y)||pier[y*w+x]||
       pavement.count(terrainKey(cell))||sidewalks.count(terrainKey(cell))||airportReserve(map)||(cell-safe).len()<180)return vector<V>{};
    // Leave the Mangrove Cove and Cayo Vista tow yards open.
    if((map-V{232,250}).len()<1.5||(map-V{481,711}).len()<1.5)return vector<V>{};
    // Keep an alley between neighbours.
    for(int dy=-32;dy<=32;dy+=32)for(int dx=-32;dx<=32;dx+=32)
     if(built.count(terrainKey(cell+V{double(dx),double(dy)}))||
        pavement.count(terrainKey(cell+V{double(dx),double(dy)})))return vector<V>{};
    cells.push_back(cell);
   }
   return cells;
  };
  V q=(p-imageMapOrigin())*(1./imageScale);
  int x=int(q.x),y=int(q.y);
  if(x<0||y<0||x>=w||y>=h||distance[y*w+x]<2||(urbanDensity(x,y)<=30&&!village(q)))return;
  int finish=1+terrainNoise(int(p.x)/32,int(p.y)/32)%9;
  unsigned roll=terrainNoise(int(p.x)/64,int(p.y)/64);
  int type=TownBuilding;
  if(roll%12==0){
   if(q.x<300)type=q.x<170?array<int,3>{FishHouse,BaitShop,BoatWorks}[(roll/12)%3]:array<int,4>{GeneralStore,Diner,BaitShop,Gunsmith}[(roll/12)%4];
   else if(q.y>635)type=array<int,5>{Motel,Diner,BaitShop,BoatWorks,GunStore}[(roll/12)%5];
   else type=q.x>730?WarehouseLot:array<int,5>{Bank,GeneralStore,Diner,Motel,GunStore}[(roll/12)%5];
  }
  vector<V> cells;
  if(type==TownBuilding&&q.x>=605&&q.x<788&&q.y<560&&roll%5==0){
   cells=footprint(7,5);
   if(cells.empty())cells=footprint(5,5);
  }
  if(cells.empty())cells=footprint(type==WarehouseLot||type==Motel?5:3,3);
  if(cells.empty()&&!businessTool(type))cells=footprint(2,2);
  if(cells.empty())return;
  for(V cell:cells){built.insert(terrainKey(cell));referenceTemplate.objects.push_back({type,cell,0,finish});}
  if(businessTool(type)){
   int region=q.x<300?0:q.y>635?2:1;V vehicle=p-inward*32.;
   if(deliveryVehicles[region]<2&&!built.count(terrainKey(vehicle))){
    referenceTemplate.objects.push_back({region==0?ParkedPickup:ParkedVan,vehicle,abs(inward.x)>.5?1:0,5});
    built.insert(terrainKey(vehicle));deliveryVehicles[region]++;
   }
  }
  // A few blue public telephones, spread well apart and never in the carriageway.
  if(roll%8==0){
   V phone=p-inward*32.;
   if(!built.count(terrainKey(phone))&&!pavement.count(terrainKey(phone))&&
      none_of(phones.begin(),phones.end(),[&](V other){return (other-phone).len()<phoneSpacing;})){
    referenceTemplate.objects.push_back({PhoneBooth,phone,0,6});built.insert(terrainKey(phone));phones.push_back(phone);
   }
  }
 };
 for(size_t r=firstStreet;r<streetsEnd;r++){
  V a=referenceTemplate.roads[r].nodes.front(),b=referenceTemplate.roads[r].nodes.back();
  V along=(b-a)*(1./(b-a).len()),side={-along.y,along.x};
  for(double t=80;t<=(b-a).len()-80;t+=64){
   double setback=roadWidth(referenceTemplate.roads[r].kind)*.5+64;
   lot(a+along*t+side*setback,side);lot(a+along*t-side*setback,side*-1);
  }
 }
 // The closed military base: hangars and broken fencing beside the drag strip.
 {
  auto strip=trackCourse(dragTrack);
  V a=point(strip.front().x,strip.front().y),b=point(strip.back().x,strip.back().y);
  V along=(b-a)*(1./(b-a).len()),south={along.y,-along.x};
  auto place=[&](int type,V p){
   p={floor(p.x/32)*32+16,floor(p.y/32)*32+16};
   V q=(p-imageMapOrigin())*(1./imageScale);
   int x=int(q.x),y=int(q.y);
   if(x<0||y<0||x>=w||y>=h||referenceWater[y*w+x]||pavement.count(terrainKey(p))||built.count(terrainKey(p)))return;
   referenceTemplate.objects.push_back({type,p,0,5});built.insert(terrainKey(p));
  };
  for(double t:{.2,.5,.8})for(int row=0;row<3;row++)for(int col=0;col<5;col++)
   place(WarehouseLot,a+(b-a)*t+along*(col*32.)+south*(192+row*32.));
  for(double t=0;t<(b-a).len();t+=32)if(terrainNoise(int(t),7)%4)place(FencePanel,a+along*t+south*384);
  for(double t:{.35,.65})place(ParkedVan,a+(b-a)*t+south*192);
 }
 for(int y=2;y<h-2;y+=2)for(int x=12;x<w-10;x+=2){
  int i=y*w+x;U cell=layout.pixels[i];
  if(referenceWater[i]||mask[i]||pier[i]||(cell&0x80)==0||onTrack({x+.5,y+.5},4)||airportReserve({x+.5,y+.5}))continue;
  unsigned n=terrainNoise(x*7,y*7);
  bool glades=x>230&&x<610&&y>275&&y<610,city=x>600&&y<560;
  if(n%(glades?5:city?20:9))continue;
  int type=y>635||distance[i]<8?Palm:(n&1)?Bush:Pine;
  for(V cell:{V{1,1},V{7,3},V{3,8},V{9,10}}){
   V p=point(x+(cell.x+.5)/6,y+(cell.y+.5)/6);
   if(!built.count(terrainKey(p))&&!pavement.count(terrainKey(p)))
    referenceTemplate.objects.push_back({type,p,0,5});
  }
 }
 for(int y=200;y<230;y++)for(int x=450;x<490;x++){
  if(!swampPocket(x,y)||mask[y*w+x]||referenceWater[y*w+x])continue;
  unsigned n=terrainNoise(x*11,y*13);
  for(int j=0;j<2;j++,n/=37)
   referenceTemplate.objects.push_back({n&1?Bush:Pine,point(x+(n/2%6+.5)/6,y+(j*3+n/12%3+.5)/6),0,5});
 }
 return !referenceTemplate.objects.empty()&&!referenceTemplate.roads.empty();
}

bool readEditorWorld(Canvas &canvas,const string &path){
 error_code ec;bool exists=filesystem::exists(path,ec);
 if(ec||!canvas.read(path))return false;
 if(!exists&&terrainOnly&&countyBase==CountyBase::Reference&&!imageGround.pixels.empty()){
  canvas.objects=referenceTemplate.objects;canvas.roads=referenceTemplate.roads;
  terrainImage=canvas.image;roadPaths=canvas.roads;applyTerrain(canvas.objects);
 }
 return true;
}
