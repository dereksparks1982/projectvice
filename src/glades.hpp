#pragma once
void glades(V cam,double t){
 for(int y=max(shoreY,int(cam.y-290)/cell*cell);y<min(MY,int(cam.y)+290);y+=cell)
 for(int x=max(0,int(cam.x-500)/cell*cell);x<min(MX,int(cam.x)+500);x+=cell){
  auto a=terrain({x+4.,y+4.});if(!a.soil&&!a.street)continue;
  unsigned z=unsigned(x)*12345u+unsigned(y)*15378971u;z^=z>>13;
  if(a.street){
   int depth=a.street;
   b(x,y,8,8,depth<10?ink:depth<23?(a.soil?paper:0xb5b9b2):depth<30?cream:road);
  }else{
   V p{double(x),double(y)};
   bool bank=!southern(p,16,false);
   unsigned patch=terrainNoise(x/192,y/192);
   U colour=bank?(a.soil==Key?0xd8c18d:0x8ea76c):
    a.soil==Wetland?(patch%4?0x687e4e:0x7e8952):
    a.soil==Reed?(patch%3?0x4e7045:0x5a7e48):
    a.soil==Key?(patch%3?0xc0b47c:0xd0c28a):
    a.soil==Coastal?(patch%3?0x98a56c:0x859866):0x81a16d;
   b(x,y,8,8,colour);
   if(z%9==0)b(x+1,y,2,5,dim(colour,190));
  }
 }
 for(auto link:highway){
  V d=link.b-link.a,u=d.unit();
  double along=(cam-link.a).dot(u);
  if(abs((cam-link.a).dot(u.left()))>610)continue;
  for(int j=max(0,int((along-620)/52)*52);j<min(d.len(),along+620);j+=52){
   V p=link.a+u*j;
   line(p,p+u*min(29.,d.len()-j),4,gold);
   if(!terrain(p).soil)for(int s:{-1,1}){
    V q=p+u.left()*(s*86.);disk(q.x,q.y,6,cream);
   }
  }
 }
 for(int y=max(shoreY,int(cam.y-330)/52*52);y<cam.y+320;y+=52)for(int x=max(0,int(cam.x-550)/57*57);x<cam.x+535;x+=57){
  unsigned n=x*37u+y*1333u;n^=n>>8;
  V p{x+double(n%39),y+double(n%31)};auto z=terrain(p);
  if(z.street||!z.soil||p.y<11500||natureCleared(p))continue;
  if(z.soil==Wetland||z.soil==Reed){
   for(int j=0;j<7;j++){
    int a=p.x+int(n%13)-7+j*3;
    b(a,p.y-(n+j*7)%15,2,9,j%2?0xa5ad58:0x3b6842);
   }
   if(n%6==0)cypressCanopy(p.x,p.y,13+n%8);
  }else if(z.soil==Coastal&&n%6==0)mangroveCanopy(p.x,p.y,13+n%8);
  else if(z.soil==Key&&n%4==0)palmettoClump(p.x,p.y,13+n%7);
  else if(n%8==0)palm(p.x,p.y,24);
 }
 for(unsigned i=0;i<size(fuelStops);i++)if(visible(fuelStops[i],150)){
  auto p=fuelStops[i];box(p.x-24,p.y-15,48,30,red,ink);txt("GAS",p.x,p.y,2,cream);
  banner(keyNames[i],p.x,p.y-44,gold,2);
 }
 for(int i=12;i<docks;i++)if(visible(ports[i].quay())){
  V p=ports[i].quay();box(p.x-39,p.y-18,78,36,0x99552a);txt("DOCK",p.x,p.y,2,cream);
 }
 // A slow-moving wake among the reeds.
 for(int i=0;i<12;i++){
  V p{2600.+240*i+65*sin(t*.24+i),16800.-i*127+34*cos(t*.37+i)};
  if(!visible(p)||terrain(p).soil)continue;
  Stamp g(p,-.44);g.r(-36,-3,29,6,0x254933);g.r(-16,-7,39,14,0x3c5630);g.r(23,-4,13,8,0x243b25);g.r(17,-5,3,3,gold);
 }
}
