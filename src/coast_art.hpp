#pragma once
void shoreline(V cam){
 auto paint=[&](V inside,V outside,V p){
  if(!inland(inside)||inland(outside))return;
  b(p.x,p.y,1,1,0x158aa6);
  b(p.x,p.y+1,1,1,0x41c5b9);
  b(p.x,p.y+2,1,1,cream);
 };
 for(int id=0;id<int(size(zones));id++){
  auto r=zones[id].r;
  if(!r.covers(cam,550))continue;
  for(int j=max(0,int(cam.y)-r.y-282);j<min(r.h,int(cam.y)-r.y+282);j++){
   for(int k:{0,1}){
    int cut=trimEdge(id,j,k);if(!cut)continue;
    int edge=k?r.x+r.w-cut:r.x+cut;
    int y=r.y+j;
    for(int d=-2;d<=2;d++){
     int x=edge+d;
     paint({double(x+(k?-1:1)),double(y)},{double(x+(k?1:-1)),double(y)},{double(x),double(y)});
    }
   }
  }
  for(int x=max(0,int(cam.x)-540);x<min(MX,int(cam.x)+540);x++){
   if(x<r.x||x>=r.x+r.w)continue;
   paint({double(x),double(r.y+1)},{double(x),double(r.y-1)},{double(x),double(r.y)});
   paint({double(x),double(r.y+r.h-1)},{double(x),double(r.y+r.h+1)},{double(x),double(r.y+r.h)});
  }
 }
 for(auto r:spans){
  auto c=channelAround(r);
  if(!c.covers(cam,550))continue;
  for(int x=max(c.x,int(cam.x)-540);x<min(c.x+c.w,int(cam.x)+540);x++){
   paint({double(x),double(c.y+1)},{double(x),double(c.y-1)},{double(x),double(c.y)});
   paint({double(x),double(c.y+c.h-1)},{double(x),double(c.y+c.h+1)},{double(x),double(c.y+c.h)});
  }
  for(int y=max(c.y,int(cam.y)-280);y<min(c.y+c.h,int(cam.y)+280);y++){
   paint({double(c.x+1),double(y)},{double(c.x-1),double(y)},{double(c.x),double(y)});
   paint({double(c.x+c.w-1),double(y)},{double(c.x+c.w+1),double(y)},{double(c.x+c.w),double(y)});
  }
 }
}
void townStreet(const Street &s,V cam){
 if(!s.strip(110).covers(cam,550))return;
 auto band=[&](int r,U color){
  auto [x,y,w,h]=s.strip(r);b(x,y,w,h,color);
 };
 int r=s.radius();
 if(s.kind==Farm){band(r,0xa08056);band(r-6,0xb79869);}
 else{band(r+18,paper);band(r+4,ink);band(r,road);}
 auto stripe=[&](int offset,int start,int length,int width,U c){
  if(s.vertical)b(s.x+offset,start,width,length,c);
  else b(start,s.y+offset,length,width,c);
 };
 int start=s.vertical?s.y:s.x;
 if(s.kind==Farm){
  for(int k:{-1,1})stripe(k*29,start,s.end-start,9,0xa48861);
 }else if(s.kind==Boulevard){
  for(int k:{-1,1})stripe(k*4-1,start,s.end-start,3,gold);
 }else for(int j=start;j<s.end;j+=48)stripe(-2,j,22,4,cream);
}
void townArt(V cam){
 if(penCity.covers(cam,600)){
  b(7280,320,4800,4800,0x817b75);
  b(10500,146,680,124,0x827e77);
  for(int x:{10520,10632,10950,11062}){
   box(x,168,98,47,x<10800?0xb67746:0x468584,ink,3);
   for(int i=9;i<95;i+=12)b(x+i,173,3,37,cream);
  }
  b(10560,1600,1520,1920,0x809057);
  b(7360,2240,640,1280,0x63844f);
  b(7360,3520,4720,1600,0x68676a);
  for(int x:{10880,11520})for(int y:{1920,2560,3200})for(int k:{-1,1}){
   b(x+k*102-24,y==1920?y:y-280,48,250,0xc1ac92);
   palm(x+k*164,y+145,23);
  }
  for(int x:{8320,8960,9600}){
   b(x-15,2960,72,480,road);
   for(int y=3030;y<3380;y+=46)b(x+14,y,43,3,cream);
  }
  for(int x=7490;x<7890;x+=85)for(int y=3020;y<3400;y+=88)palm(x,y,26);
  for(int x=7510;x<7860;x+=105)for(int y=3680;y<4630;y+=70){
   if(abs(y-4160)<155)continue;
   box(x,y,99,48,(x+y)%3?0xb36a42:0x558492,ink,3);
   for(int i=9;i<95;i+=12)b(x+i,y+5,3,38,cream);
  }
 }
 if(ruralTown.covers(cam,650)){
  for(int y=4830;y<7490;y+=28)if(y<5250||y>6430)b(5000,y,500,12,0x958949);
  for(int x:{3120,3370,3710,3950})b(x,6120,38,200,0xb1976f);
  for(int k:{-1,1})line({4650.+k*48,5230},{4650.+k*28,5100},7,ink);
  disk(4650,5090,65,ink);disk(4650,5090,60,0xb6bdb6);disk(4640,5080,42,cream);
  txt("WATER",4650,5090,2,ink);
 }
 auto network=[&](const auto &streets,bool crossings){
  for(auto &s:streets)townStreet(s,cam);
  for(auto &s:streets)if(s.vertical)for(auto &h:streets)
   if(!h.vertical&&h.x<=s.x&&h.end>=s.x&&s.y<=h.y&&s.end>=h.y){
    int x=s.x,y=h.y,w=s.radius(),r=h.radius();
    b(x-w,y-r,2*w,2*r,h.kind==Farm?0xb79869:road);
    if(!crossings)continue;
    for(int k:{-1,1})for(int j=-48;j<=48;j+=12){
     b(x+j,y+k*(r+10)-8,6,16,cream);b(x+k*(w+10)-8,y+j,16,6,cream);
    }
   }
 };
 network(countryStreets,false);
 network(cityStreets,true);
}
void coastArt(V cam,double t,double night){
 for(int pass=0;pass<int(size(zones));pass++){
  int id=pass==0?int(size(zones))-1:pass-1;
  auto [r,title,turf,roof]=zones[id];
  if(!r.covers(cam,680))continue;
  auto [x,y,w,h]=r;
  if(id==int(size(zones))-1){
   constexpr int tile=80;
   for(int j=max(y,int(cam.y-420)/tile*tile);j<min(y+h,int(cam.y+420)+tile);j+=tile)
   for(int i=max(x,int(cam.x-600)/tile*tile);i<min(x+w,int(cam.x+600)+tile);i+=tile){
    V p{i+tile*.5,j+tile*.5};if(!mainIslandLand(p))continue;
    U color=mainlandGround(p);b(i,j,tile,tile,color);
    unsigned n=terrainNoise(i/160,j/160);
    if((n&3)==0)b(i+12+(n%42),j+10+((n>>6)%44),9+n%17,5,mix(color,cream,30));
   }
  }else{
   b(x,y,w,h,turf);
   for(int i=x+12;i<x+w;i+=46)if(abs(i-cam.x)<540)
    for(int j=y+9;j<y+h;j+=38)if(abs(j-cam.y)<320)b(i+(j%19),j+(i%13),9,4,mix(turf,cream,40));
  }
  if(id==2||id==4||id==8){
   b(x+w-154,y,154,h,0xf0ce91);
   for(int j=y+20;j<y+h;j+=47){
    b(x+w-32-int(13*sin(j)),j,48,45,0xf8dfaa);
    b(x+w+11,j+3,5,34,cream);
   }
  }
  if(title=="PEN CITY"||title=="CYPRESS CROSSING"||title=="CYPRESS CREEK")continue;
  int end=id==5?13960:x+w;
  for(int a:cols)if(id<int(size(zones))-1&&a>x&&a<end&&junction(a,id==1?960:(y/640)*640+320)){
   b(a-108,y+4,216,h-8,paper);b(a-76,y+6,152,h-12,ink);b(a-72,y+8,144,h-16,road);
   for(int k=-1;k<=1;k+=2)b(a+k*63,y+19,2,h-38,0xa6a7b5);
   for(int j=y+30;j<y+h-30;j+=44)b(a-2,j,4,23,gold);
  }
  for(int a:rows)if(a>y&&a<y+h&&id<9&&abs(a-cam.y)<410)
   street(x+5,a,end-x-10,h<1400);
  for(int a:cols)if(a>x&&a<end)for(int j:rows)if(j>y&&j<y+h&&junction(a,j)&&visible({a*1.,j*1.},250)){
   for(int k:{-1,1})for(int l:{-1,1})palm(a+k*132,j+l*135,26+(a%7));
   if(night>.01)for(int k:{-1,1})lamp(a+k*86,j-k*85,night);
  }
  for(int a:{x+35,x+w-35})for(int j=y+38;j<y+h;j+=77)
   if(abs(j%640-320)>121)palm(a,j,22);
  for(int a=x+100;a<x+w;a+=640)for(int j=y+55;j<y+h;j+=640){
   if(!visible({a*1.,j*1.},310)||id==1||id==5)continue;
   if(id==3){
    for(int k=0;k<3;k++){
     int u=a+20,v=j+68+k*42;
     box(u-80,v-18,162,36,k%2?red:blue);
     for(int f=-73;f<80;f+=13)b(u+f,v-15,3,29,cream);
    }
    for(int k:{-60,60}){disk(a+k,j+284,52,ink);disk(a+k,j+284,48,cream);disk(a+k,j+284,37,0x9bacbc);disk(a+k,j+284,8,ink);}
   }else if(id==7||id>=9||
     (id==2&&j>3800)||(id==0&&j>3800)){
    for(int k=0;k<12;k++)palm(a-57+(k*41)%138,j-18+k*13,20+k%11);
   }else if(id==4||id==8){
    box(a-48,j-10,102,134,0x44c6ce,cream,8);
    for(int k=0;k<4;k++)b(a-38,j+12+k*28,78,2,ice);
    for(int k:{-1,1})box(a+k*68-7,j+16,15,62,k==1?pink:gold,cream);
   }
  }
 }
 mainlandFlora(cam);
 townArt(cam);
 for(auto r:spans){
  auto c=channelAround(r);
  if(c.covers(cam,550)){
   b(c.x,c.y,c.w,c.h,0x10536a);
   b(c.x,c.y,c.w,3,0x41c5b9);b(c.x,c.y+c.h-3,c.w,3,0x41c5b9);
   b(c.x,c.y,3,c.h,0x41c5b9);b(c.x+c.w-3,c.y,3,c.h,0x41c5b9);
  }
 }
 for(int i=2;i<int(size(spans));i++){
  auto [x,y,w,h]=spans[i];if(!spans[i].covers(cam,560))continue;
  bool vert=h>w;
  auto strip=[&](int l,int d,int a,int c,U color){if(vert)b(x+d,y+l,c,a,color);else b(x+l,y+d,a,c,color);};
  int length=max(w,h);
  strip(0,-12,length,156,ink);strip(0,-8,length,148,0xb4b5ab);strip(0,0,length,132,road);
  for(int k:{61,68})strip(0,k,length,3,gold);
  for(int k:{3,127})strip(0,k,length,2,cream);
  for(int j=12;j<length;j+=35)for(int k:{-10,133})strip(j,k,10,9,ink);
  for(int j=70;j<length;j+=185)for(int k:{-9,132})strip(j,k,14,10,cream);
 }
 if(cam.x>13400&&abs(cam.y-4480)<980){
  b(13960,3860,2660,1240,0x989a96);
  b(13760,4157,2520,6,gold);
  for(int x:{14200,15200,16200})b(x,4160,6,180,gold);
  box(14040,4340,2450,280,road,cream,5);
  for(int i=14150;i<16400;i+=95)b(i,4474,51,12,white);
  for(int x:{14070,16340})for(int i=-3;i<=3;i++)b(x,4476+30*i,115,9,white);
  for(int i=0;i<5;i++){
   int x=14150+i*420;
   box(x,3970,324,170,0x5d7275,ink,6);
   for(int j=12;j<314;j+=18)b(x+j,3976,4,136,0x849799);
   box(x+30,4112,264,26,0x344559,cream,3);
   txt("H"+to_string(i+1),x+162,4050,3,cream);
  }
 }
 V plane{11600+fmod(t*352,6000.),4480};
 if(visible(plane,145)){
  for(int i=-95;i<96;i++)b(plane.x-36,plane.y+i,98-abs(i),1,cream);
  box(plane.x-88,plane.y-14,196,28,0xbfcbd1);box(plane.x+57,plane.y-10,24,20,blue);
  b(plane.x-89,plane.y-37,28,74,red);
 }
 for(auto &port:ports){
  if(!visible(port.quay(),220))continue;
  int x=port.x,y=port.y;
  box(x-46,y-45,92,90,0xb8754d);
  for(int k=-38;k<44;k+=11)b(x+k,y-41,3,82,0xeab379);
  for(int k:{-1,1})box(x-10,y+k*42-5,20,10,cream);
  box(x-24,y-11,48,22,blue);txt("DOCK",x,y,1,cream);
 }
 for(V p:wrecks)if(visible(p)){
  disk(p.x,p.y,40,0x14899a);Stamp deck(p,.6);
  deck.r(-34,-14,70,28,0x22677c);deck.r(-16,-9,22,18,0x5796a1);
  box(p.x-9,p.y-8+int(3*sin(t*3)),18,16,gold);
 }
 for(V p:{fort,signalBox})if(visible(p)){
  for(int k:{-1,1})line(p+V{0,-75},p+V{k*27.,0},5,ink);
  for(int j=0;j<6;j++)b(p.x-4*j,p.y-74+12*j,8*j,4,j%2?white:red);
  disk(p.x,p.y-76,6,int(t*3)%2?red:gold);
 }
}
