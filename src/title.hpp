#pragma once

void titleScreen(double time,bool musicEnabled,V mouse,bool titleMusicReady){
 origin();
 for(int y=0;y<H;y++){
  int fade=clamp(y*150/340,0,150);
  b(0,y,W,1,mix(0x100d2e,0x6a285f,fade));
 }
 constexpr int sunX=480,sunY=205,radius=140;
 for(int y=-radius;y<=radius;y++){
  int sy=sunY+y;
  if(y>25&&((y-25)/8)%3==1)continue;
  int half=int(sqrt(double(radius*radius-y*y)));
  U color=mix(0xffda73,0xff548c,clamp((y+radius)*220/(2*radius),0,220));
  b(sunX-half,sy,half*2+1,1,color);
 }
 b(0,320,W,220,0x100e28);
 for(int x=0;x<W;x+=48){
  int height=35+((x*37+53)%93);
  b(x,320-height,43,height,0x17152e);
  for(int y=330-height;y<310;y+=14)for(int wx=x+7;wx<x+38;wx+=13)
   if(((wx*17+y*11)/7)%4==0)b(wx,y,3,5,0xf189a4);
 }
 b(0,320,W,3,pink);
 for(int x=-960;x<=1920;x+=120)line({480,323},{double(x),540},1,0x853c85);
 for(int y:{334,350,370,396,430,474,530})b(0,y,W,1,0x853c85);
 txt("RACE AND",484,133,8,0x3f234b,0,true);
 txt("RACE AND",480,128,8,cream,0,true);
 txt("CHASE 9",484,210,10,0x3f234b,0,true);
 txt("CHASE 9",480,204,10,pink,0,true);
 txt("PENINSULA COUNTY  /  THE 1980S",480,277,2,cream);
 if(int(time*2)%2==0){
  txt("INSERT COIN",483,405,5,0x3f234b);
  txt("INSERT COIN",480,402,5,gold);
 }
 txt(musicEnabled?"F8  MUSIC ON":"F8  MUSIC OFF",480,456,2,cream);
 if(!titleMusicReady)txt("TITLE MUSIC UNAVAILABLE",480,474,1,pink);
 txt("NO LICENSE. NO PLATES. NO PROBLEM.",480,493,2,ice);
 line(mouse,mouse+V{0,15},2,ink);line(mouse,mouse+V{10,10},2,ink);
 line(mouse+V{1,1},mouse+V{1,12},1,cream);line(mouse+V{1,1},mouse+V{8,8},1,cream);
}
