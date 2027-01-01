#pragma once

struct ReferenceTemplate {
 vector<Prop> objects;
 vector<RoadPath> roads;
} referenceTemplate;
vector<V> fishingPiers;

bool referenceLabel(int x,int y){
 auto within=[&](int l,int t,int r,int b){return x>=l&&x<=r&&y>=t&&y<=b;};
 return within(187,188,255,236)||within(670,285,780,318)||within(400,370,516,398)||
  within(450,692,540,726)||within(436,186,464,213)||within(643,86,671,113)||
  within(644,340,671,367);
}

bool prepareReferenceTemplate(){
 if(imageMap.width!=920||imageMap.height!=822||imageMap.pixels.size()!=size_t(920*822))return false;
 referenceTemplate={};imageGround=imageMap;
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
 size_t firstStreet=referenceTemplate.roads.size();
 // Town streets stop at the shore instead of running into the sea.
 auto street=[&](int kind,V a,V b){
  auto wet=[&](V p){
   for(int dy=-2;dy<=2;dy++)for(int dx=-2;dx<=2;dx++){
    int x=int(p.x)+dx,y=int(p.y)+dy;
    if(x>=0&&y>=0&&x<w&&y<h&&!referenceLabel(x,y)&&(imageMap.pixels[size_t(y)*w+x]&0xff0000))return true;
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
      if(!referenceLabel(x,y)&&hypot(x+.5-p.x,y+.5-p.y)<=radius)mask[size_t(y)*w+x]=1;
   }
  }
 }

 auto roof=[&](int x,int y){
  size_t i=size_t(y)*w+x;
  if(mask[i]||referenceLabel(x,y))return false;
  return (imageMap.pixels[i]&0x00ff00)!=0;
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
  U cell=imageMap.pixels[mask[i]?nearest[i]:i];
  referenceWater[i]=x<12||x>=w-10||(!referenceLabel(x,y)&&(cell&0xff0000)!=0);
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
  bool glades=false;
  for(size_t i=0;i<pond.size();i++){
   int q=pond[i],qx=q%w,qy=q/w;
   glades|=qx>230&&qx<610&&qy>275&&qy<610;
   for(auto [dx,dy]:array<pair<int,int>,4>{{{1,0},{-1,0},{0,1},{0,-1}}}){
    int nx=qx+dx,ny=qy+dy;if(nx<0||nx>=w||ny<0||ny>=h)continue;
    int n=ny*w+nx;
    if(referenceWater[n]&&!ocean[n]&&!checked[n]){checked[n]=1;pond.push_back(n);}
   }
  }
  if(pond.size()<size_t(glades?5:24))for(int q:pond)referenceWater[q]=0;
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
   (((imageMap.pixels[size_t(y)*w+x]&0x00ff00)!=0&&!referenceLabel(x,y))?1:0);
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
 for(const auto &road:referenceTemplate.roads){
  auto curve=roadCurve(road);
  double reach=roadWidth(road.kind)*.5+16;
  for(size_t i=1;i<curve.size();i++){
   V d=curve[i]-curve[i-1];int steps=max(1,int(ceil(d.len()/16)));
   for(int j=0;j<=steps;j++){
    V p=curve[i-1]+d*(j/double(steps));
    for(double y=floor((p.y-reach)/32)*32+16;y<p.y+reach;y+=32)
     for(double x=floor((p.x-reach)/32)*32+16;x<p.x+reach;x+=32)
      if((V{x,y}-p).len()<reach)pavement.insert(terrainKey({x,y}));
   }
  }
 }
 auto lot=[&](V p,V inward){
  V q=(p-imageMapOrigin())*(1./imageScale);
  int x=int(q.x),y=int(q.y);
  if(x<0||y<0||x>=w||y>=h||referenceWater[y*w+x]||distance[y*w+x]<2||referenceLabel(x,y)||
      swampPocket(x,y)||(urbanDensity(x,y)<=30&&!village(q))||pier[y*w+x]||pavement.count(terrainKey(p)))return;
  // Leave the Mangrove Cove and Cayo Vista tow yards open.
  if((q-V{232,250}).len()<1.5||(q-V{481,711}).len()<1.5)return;
  if((p-safe).len()<180)return;
  for(int dy=-32;dy<=32;dy+=32)for(int dx=-32;dx<=32;dx+=32)
   if(built.count(terrainKey(p+V{double(dx),double(dy)})))return;
  built.insert(terrainKey(p));
  int finish=1+terrainNoise(int(p.x)/32,int(p.y)/32)%9;
  unsigned roll=terrainNoise(int(p.x)/64,int(p.y)/64);
  int type=TownBuilding;
  if(roll%12==0){
   if(q.x<300)type=q.x<170?array<int,3>{FishHouse,BaitShop,BoatWorks}[(roll/12)%3]:array<int,4>{GeneralStore,Diner,BaitShop,Gunsmith}[(roll/12)%4];
   else if(q.y>635)type=array<int,5>{Motel,Diner,BaitShop,BoatWorks,GunStore}[(roll/12)%5];
   else type=q.x>730?WarehouseLot:array<int,5>{Bank,GeneralStore,Diner,Motel,GunStore}[(roll/12)%5];
  }
  referenceTemplate.objects.push_back({type,p,0,finish});
  if(businessTool(type)){
   V across={-inward.y,inward.x};
   vector<V> footprint;
   int width=type==WarehouseLot||type==Motel?4:2;
   for(int row=0;row<2;row++)for(int col=0;col<width;col++){
    V cell=p+inward*(row*32.)+across*(col*32.);
    if((cell-p).len()<1)continue;
    V map=(cell-imageMapOrigin())*(1./imageScale);
    int cx=int(map.x),cy=int(map.y);
    if(cx<0||cy<0||cx>=w||cy>=h||referenceWater[cy*w+cx]||pavement.count(terrainKey(cell))||built.count(terrainKey(cell))){
     footprint.clear();row=2;break;
    }
    footprint.push_back(cell);
   }
   for(V cell:footprint){built.insert(terrainKey(cell));referenceTemplate.objects.push_back({type,cell,0,finish});}
   int region=q.x<300?0:q.y>635?2:1;V vehicle=p-inward*32.;
   if(deliveryVehicles[region]<2&&!built.count(terrainKey(vehicle))){
    referenceTemplate.objects.push_back({region==0?ParkedPickup:ParkedVan,vehicle,abs(inward.x)>.5?1:0,5});
    built.insert(terrainKey(vehicle));deliveryVehicles[region]++;
   }
  }
  // Plenty of blue public telephones, but never in the carriageway.
  if(roll%8==0){
   V phone=p-inward*32.;
   if(!built.count(terrainKey(phone))&&!pavement.count(terrainKey(phone))){
    referenceTemplate.objects.push_back({PhoneBooth,phone,0,6});built.insert(terrainKey(phone));
   }
  }
 };
 for(size_t r=firstStreet;r<referenceTemplate.roads.size();r++){
  V a=referenceTemplate.roads[r].nodes.front(),b=referenceTemplate.roads[r].nodes.back();
  V along=(b-a)*(1./(b-a).len()),side={-along.y,along.x};
  for(double t=80;t<=(b-a).len()-80;t+=64){
   lot(a+along*t+side*80,side);lot(a+along*t-side*80,side*-1);
  }
 }
 for(int y=2;y<h-2;y+=2)for(int x=12;x<w-10;x+=2){
  int i=y*w+x;U cell=imageMap.pixels[i];
  if(referenceWater[i]||mask[i]||pier[i]||referenceLabel(x,y)||(cell&0x80)==0)continue;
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
