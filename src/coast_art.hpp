#pragma once
void shoreline(V cam){
 for(int id=0;id<int(size(zones));id++){
  auto r=zones[id].r;
  if(!r.covers(cam,550))continue;
  for(int j=max(0,int(cam.y)-r.y-282);j<min(r.h,int(cam.y)-r.y+282);j++){
   for(int k:{0,1}){
    int cut=trimEdge(id,j,k);if(!cut)continue;
    int edge=k?r.x+r.w-cut:r.x+cut;
    int y=r.y+j;
    b(k?edge:r.x-21,y,cut+22,1,0x158aa6);
    b(k?edge:edge-25,y,25,1,0x41c5b9);
    b(k?edge-9:edge-7,y,16,1,cream);
    b(k?edge-24:edge+9,y,15,1,0xf2c883);
   }
  }
 }
}
void coastArt(V cam,double t,double night){
 for(int id=0;id<int(size(zones));id++){
  auto [r,title,turf,roof]=zones[id];
  if(!r.covers(cam,680))continue;
  auto [x,y,w,h]=r;
  b(x-20,y-20,w+40,h+40,0x4fd4c0);b(x-9,y-9,w+18,h+18,cream);
  b(x,y,w,h,turf);
  for(int i=x+12;i<x+w;i+=46)if(abs(i-cam.x)<540)
   for(int j=y+9;j<y+h;j+=38)if(abs(j-cam.y)<320)b(i+(j%19),j+(i%13),9,4,mix(turf,cream,40));
  if(id==2||id==4||id==8){
   b(x+w-154,y,154,h,0xf0ce91);
   for(int j=y+20;j<y+h;j+=47){
    b(x+w-32-int(13*sin(j)),j,48,45,0xf8dfaa);
    b(x+w+11,j+3,5,34,cream);
   }
  }
  int end=id==5?13960:x+w;
  for(int a:cols)if(a>x&&a<end&&junction(a,id==1?960:(y/640)*640+320)){
   b(a-108,y+4,216,h-8,paper);b(a-76,y+6,152,h-12,ink);b(a-72,y+8,144,h-16,road);
   for(int k=-1;k<=1;k+=2)b(a+k*63,y+19,2,h-38,0xa6a7b5);
   for(int j=y+30;j<y+h-30;j+=44)b(a-2,j,4,23,gold);
  }
  for(int a:rows)if(a>y&&a<y+h&&id<9&&abs(a-cam.y)<410)street(x+5,a,end-x-10,h<1400);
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
   }else if(id==7||id>=9||(id==2&&j>3800)||(id==0&&j>3800)){
    for(int k=0;k<12;k++)palm(a-57+(k*41)%138,j-18+k*13,20+k%11);
   }else if(id==4||id==8){
    box(a-48,j-10,102,134,0x44c6ce,cream,8);
    for(int k=0;k<4;k++)b(a-38,j+12+k*28,78,2,ice);
    for(int k:{-1,1})box(a+k*68-7,j+16,15,62,k==1?pink:gold,cream);
   }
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
  box(14040,4340,2450,280,road,cream,5);
  for(int i=14150;i<16400;i+=95)b(i,4474,51,12,white);
  for(int x:{14070,16340})for(int i=-3;i<=3;i++)b(x,4476+30*i,115,9,white);
  for(int i=0;i<5;i++)box(14150+i*420,4040,324,170,0x5d7275,ink,6);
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
