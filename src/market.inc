int page=0;
int year(int i){return 1960+(s.motors.title[i].serial*7u+s.seed)%17;}
int mileage(int i){
 auto &t=s.motors.title[i];
 return (1976-year(i))*5100+(t.serial*13u%4221)+int(t.travel/8000);
}
int asking(int i){
 int base=model(i).price;
 if(i<7)return base;
 return max(55,base*(100-mileage(i)/3200)/100);
}
bool listing(int i){
 auto &a=s.cars[i];
 return i>=2&&a.owner<0&&!a.traffic&&!a.stolen&&!occupied(i)&&s.fight.body[i].hp>0&&!s.fight.body[i].burn;
}
vector<int> adverts(){
 vector<int> list;
 for(int i=2;i<s.count;i++)if(listing(i))list.push_back(i);
 sort(list.begin(),list.end(),[&](int a,int b){return asking(a)==asking(b)?a<b:asking(a)<asking(b);});
 return list;
}
int wantedModel(){return 1+int(s.time/180)%9;}
int collector(int i){
 int amount=asking(i)*s.fight.body[i].hp/145;
 return amount*(s.motors.title[i].model==wantedModel()?135:70)/100;
}
void paperKey(int key){
 if(key==27||key=='l'){view=0;return;}
 auto a=adverts();
 if(key=='d'||key=='a'){page=clamp(page+(key=='d'?1:-1),0,max(0,(int(a.size())-1)/7));return;}
 int row=page*7+key-'1';
 if(key<'1'||key>'7'||row>=int(a.size()))return;
 int i=a[row];trip().pin=s.cars[i].p;view=0;
 note(string("OWNER SALE   /   ")+model(i).name+"   "+money(asking(i))+"   K TO BUY");
}
void coastTraffic(int i,double dt){
 auto &a=s.cars[i];auto &r=s.coast.route[i];auto &v=s.motors.title[i];
 int j=int(r.t);int sign=a.traffic>0?1:-1;
 V dst=mile[j];
 if(samePlace(a.p,dst,49)){
  if(j==0||j==int(size(mile))-1){sign=-sign;a.traffic=sign*2;}
  j+=sign;r.t=j;dst=mile[j];
 }
 V u=(dst-mile[j-sign]).unit(),dirn=(dst+u.left()*33-a.p).unit();
 double ang=atan2(dirn.y,dirn.x);V q=a.p+dirn*(a.v*grip(i)*dt);
 if(space(q,i,ang,true)&&!samePlace(q,me().p,38)&&!samePlace(q,other().p,38)){
  v.travel+=(q-a.p).len();a.p=q;a.a=ang;r.wait=0;
 }else if((r.wait+=dt)>2.5){r.wait=0;a.traffic=-sign*2;r.t=j-sign;}
}
