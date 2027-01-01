#pragma once
#include <cmath>
#include <vector>
#include <algorithm>
#include <string>
#include <fstream>
#include <array>
#include <iostream>
#include <cstring>
#include <cstdio>
#include <filesystem>
#include <memory>
using namespace std;
constexpr int W=960,H=540;
constexpr double PI=3.141592653589793;
struct V {
 double x=0,y=0;
 V operator+(V q)const{return{x+q.x,y+q.y};}
 V operator-(V q)const{return{x-q.x,y-q.y};}
 V operator*(double s)const{return{x*s,y*s};}
 double len()const{return hypot(x,y);}
 V unit()const{double n=len();return n>0?*this*(1/n):V{};}
 V left()const{return{-y,x};}
 double dot(V v)const{return x*v.x+y*v.y;}
};
V dir(double a){return {cos(a),sin(a)};}
constexpr U ink=0x181933,deep=0x28213e,cream=0xfff1d6,gold=0xffd23f,pink=0xff3fa4,mint=0x3df5d0,
 ice=0x45e6ff,red=0xf04c4b,paper=0xe6c8ab,blue=0x366b94,road=0x41435d,white=0xfff8ed;
U dim(U f,int n){return (((f&0xff00ff)*n>>8)&0xff00ff)|(((f&0xff00)*n>>8)&0xff00);}
U mix(U a,U b,int n){return dim(a,256-n)+dim(b,n);}
vector<U> buf(W*H);
V offset;int ox,oy;
void origin(V o={}){offset=o;ox=lround(o.x);oy=lround(o.y);}
bool visible(V p,int margin=100){return abs(p.x+ox-W/2)<W/2+margin&&abs(p.y+oy-H/2)<H/2+margin;}
void b(int x,int y,int w,int h,U col){
 x+=ox;y+=oy;int r=min(x+w,W),end=min(y+h,H);x=max(x,0);
 if(x>=r)return;
 for(int j=max(0,y);j<end;j++)fill_n(buf.data()+j*W+x,r-x,col);
}
void box(int x,int y,int w,int h,U c,U edge=ink,int k=2){b(x,y,w,h,edge);b(x+k,y+k,w-k*2,h-k*2,c);}
void disk(int x,int y,int r,U color){for(int k=-r;k<=r;k++){int w=sqrt(r*r-k*k);b(x-w,y+k,w*2+1,1,color);}}
void line(V p,V q,int sz,U f){V d=q-p;int n=int(max(abs(d.x),abs(d.y)))+1;
 for(int i=0;i<=n;i++){V t=p+d*(i*1./n);b(round(t.x)-sz/2,round(t.y)-sz/2,sz,sz,f);}}
void shade(int n=110){for(U &f:buf)f=mix(f,0x100e25,n);}
void filmGrade(double night,double time){
 int cool=int(clamp(night,0.,1.)*7);
 double minutes=fmod(1110.+max(0.,time)*1.5,1440.);
 int sunset=int(6*max(0.,1.-abs(minutes-1110.)/100.));
 unsigned frame=unsigned(max(0.,time)*8);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  U &p=buf[y*W+x];
  unsigned n=unsigned(x)*0x9e3779b9u^unsigned(y)*0x85ebca6bu^frame*0xc2b2ae35u;
  n^=n>>16;n*=0x7feb352du;n^=n>>15;
  int grain=int(n%5)-2;
  int r=clamp(int((p>>16)&255)+5+sunset-cool+grain,0,255);
  int g=clamp(int((p>>8)&255)+2-cool/2+grain,0,255);
  int blue=clamp(int(p&255)-3-sunset/2+cool/2+grain,0,255);
  p=U((r<<16)|(g<<8)|blue);
 }
}
void glow(V p,int r,U f,int power){
 int x=lround(p.x)+ox,y=lround(p.y)+oy;
 for(int j=max(0,y-r);j<min(H,y+r);j++)for(int i=max(0,x-r);i<min(W,x+r);i++){
 int a=r*r-(x-i)*(x-i)-(y-j)*(y-j);if(a>0){auto &k=buf[j*W+i];k=mix(k,f,int(power*pow(double(a)/(r*r),2)));}}
}
// Five columns per glyph, least significant bit at top.
const uint8_t chars[][5]={
{126,17,17,17,126},{127,73,73,73,54},{62,65,65,65,34},{127,65,65,34,28},
{127,73,73,73,65},{127,9,9,9,1},{62,65,73,73,122},{127,8,8,8,127},
{65,65,127,65,65},{32,64,65,63,1},{127,8,20,34,65},{127,64,64,64,64},
{127,2,12,2,127},{127,4,8,16,127},{62,65,65,65,62},{127,9,9,9,6},
{62,65,81,33,94},{127,9,25,41,70},{38,73,73,73,50},{1,1,127,1,1},
{63,64,64,64,63},{31,32,64,32,31},{127,32,24,32,127},{99,20,8,20,99},
{3,4,120,4,3},{97,81,73,69,67},
{62,81,73,69,62},{0,66,127,64,0},{98,81,73,73,70},{34,65,73,73,54},
{24,20,18,127,16},{39,69,69,69,57},{62,73,73,73,50},{1,1,113,9,7},{54,73,73,73,54},{38,73,73,73,62},
{0,0,0,0,0},{36,42,127,42,18},{0,0,95,0,0},{2,1,89,9,6},{0,96,96,0,0},{0,64,32,0,0},{0,0,3,0,0},{8,8,8,8,8},{0,0,54,0,0},{64,32,16,8,4},{8,8,62,8,8},{8,20,34,65,0},{65,34,20,8,0},{62,65,93,65,62},{127,65,65,0,0},{0,0,65,65,127},{48,73,85,34,80},{0,0,127,0,0}};
const string keys="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 $!?.,'-:/+<>@[]&|";
int width(const string &s,int z=2){return (int(s.size())*6-1)*z;}
void txt(string s,int x,int y,int z=2,U col=cream,int align=0,bool italic=false){
 x-=width(s,z)*(align+1)/2;y-=z*7/2;
 for(char t:s){auto k=keys.find(toupper(t));if(k!=string::npos)
 for(int i=0;i<5;i++)for(int j=0;j<7;j++)if(chars[k][i]&(1<<j))b(x+z*i+(italic?(6-j)*z/3:0),y+z*j,z+(italic?1:0),z,col);
 x+=z*6;}
}
void banner(string s,int x,int y,U color,int z=2){
 int w=width(s,z)+26,h=z*7+22;box(x-w/2-3,y-h/2-3,w+6,h+6,ink);box(x-w/2,y-h/2,w,h,deep,color);
 txt(s,x,y,z,color,0,true);
}
void label(string s,V p,U c=cream){
 int w=width(s)+24,x=clamp(int(p.x)+ox,w/2+6,W-6-w/2)-ox,y=clamp(int(p.y)+oy-54,48,H-70)-oy;
 box(x-w/2,y-17,w,34,c,ink,3);b(x-4,y+14,10,9,ink);b(x-2,y+12,6,9,c);txt(s,x,y,2,ink);
}
struct Stamp {
 V p,u,v;
 Stamp(V pos,double ang):p(pos),u(dir(ang)),v(u.left()){}
 void r(int x,int y,int w,int h,U col){
  if(abs(u.y)<.001){
   if(u.x>0)b(round(p.x)+x,round(p.y)+y,w,h,col);
   else b(round(p.x)-x-w,round(p.y)-y-h,w,h,col);
   return;
  }
  V m=p+u*(x+w*.5)+v*(y+h*.5)+offset;
  int rx=(abs(u.x)*w+abs(v.x)*h)*.5+2,ry=(abs(u.y)*w+abs(v.y)*h)*.5+2;
  for(int j=max(0,int(m.y)-ry);j<=min(H-1,int(m.y)+ry);j++)
  for(int i=max(0,int(m.x)-rx);i<=min(W-1,int(m.x)+rx);i++){
   V q=V{i+.5,j+.5}-m;
   if(abs(q.dot(u))<=w*.5&&abs(q.dot(v))<=h*.5)buf[j*W+i]=col;
  }
 }
};
