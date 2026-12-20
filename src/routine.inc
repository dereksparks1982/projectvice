const Stop& nextStop(int id)const{return routines[id][unsigned(s.h[id].errand)%5];}
string occupation(int id)const{
 auto &h=s.h[id];
 if(s.county.file[id].busted>0)return "BOOKED";
 if(s.fight.heroes[id].dead>0)return "AT CLINIC";
 if(s.motors.inviting==id)return "SCOUTING A LEAD";
 if(h.heat)return "IN TROUBLE";
 if(s.coast.trip[id].boat>=0)return "AT SEA";
 if(h.car>=0)return "PARKED";
 if(h.job>=0)return "ON A JOB";
 if(h.idle<8)return "ON FOOT";
 if(h.breakTime>0)return nextStop(id).name;
 return samePlace(h.p,nextStop(id).p,1250)?"ON THE MOVE":"LAYING LOW";
}
// Find a short walk around a parked car, bounded to this block.
V around(V p,V goal){
 constexpr int w=15,n=w*w;
 int queue[n]={n/2},parent[n]={},tail=1,best=n/2;
 auto at=[&](int i){return p+V{double(i%w-7),double(i/w-7)}*14;};
 double cost=(goal-p).len();
 parent[best]=-1;
 for(int j=0;j<tail;j++){
  int k=queue[j];
  for(int i:{k-1,k+1,k-w,k+w}){
   if(i<0||i>=n||abs(i%w-k%w)>1||parent[i]||!walk(at(i)))continue;
   queue[tail++]=i;parent[i]=k+1;
   double d=(goal-at(i)).len();
   if(d<cost){cost=d;best=i;}
  }
 }
 while(best!=n/2&&parent[best]-1!=n/2)best=parent[best]-1;
 return at(best);
}
void background(int who,double dt){
 if(s.motors.inviting==who)return;
 auto &o=s.h[who];auto &life=s.motors.driver[who];
 if(s.coast.trip[who].boat>=0||s.fight.heroes[who].dead>0||o.car>=0||o.heat>0||o.job>=0||
    s.guest==who||(s.rider==who&&s.tow==2)||s.county.file[who].busted>0)return;
 o.idle+=dt;if(o.idle<8)return;
 const auto &stop=nextStop(who);
 if(!samePlace(o.p,stop.p,1250))return;
 if(samePlace(o.p,stop.p,36)&&clear(o.p,stop.p)){
  if(o.breakTime<=0)o.breakTime=stop.seconds;
  o.breakTime-=dt;
  if(o.breakTime<=0){
   o.money+=stop.pay;o.wage+=stop.pay;o.errand=(unsigned(o.errand)+1)%5;o.breakTime=0;
  }
  life.route=life.stall=0;return;
 }
 o.breakTime=0;
 V dst=stop.p;
 if(!clear(o.p,dst))dst=grid().waypoint(o.p,dst,true);
 life.route-=dt;
 if(life.route>0&&!samePlace(o.p,life.detour,1.1))dst=life.detour;
 V v=(dst-o.p).unit(),q=o.p+v*(dt*58);
 if(!walk(q)||samePlace(q,o.p,.01)){
  life.stall+=dt;
  if(life.route<=0||!walk(life.detour)){
   life.detour=around(o.p,stop.p);life.route=.28;
  }
  v=(life.detour-o.p).unit();q=o.p+v*(dt*58);
 }else if(life.route<=0)life.stall=0;
 if(walk(q)){o.p=q;o.a=atan2(v.y,v.x);o.steps+=dt*7;}
 if(life.stall>5){life.stall=0;o.errand=(unsigned(o.errand)+1)%5;}
}
