// Included inside Game. The classic side jobs: taxi fares, vigilante and fire calls.
enum JobKind{NoJob,TaxiJob,VigilanteJob,FireJob};
static constexpr U taxiYellow=0xf2c230,fireRed=0xd8262f;
struct Job{int kind=NoJob,stage=0,done=0,hits=0,node=-1;V p;double angle=0,until=0,work=0,bumped=0;} job;

int jobVehicle()const{
 if(mounted<0)return NoJob;
 auto &v=parking[mounted];
 if(v.police)return VigilanteJob;
 if(v.color==fireRed)return FireJob;
 if(v.associate)return TaxiJob;
 return v.cab||v.color==taxiYellow?TaxiJob:NoJob;
}
// A random stretch of ordinary road at least some way off.
int jobNode(double nearest,double furthest){
 auto found=nodesNear(me().p,furthest);
 for(int tries=0;tries<40&&!found.empty();tries++){
  int n=found[size_t(cityRoll()*found.size())%found.size()];
  auto &line=lines[nodes[n].road];
  if(line.kind&&!line.track&&(nodes[n].p-me().p).len()>nearest)return n;
 }
 return nearestNode(me().p,furthest);
}
void endJob(const char *why){
 for(auto &car:parking)if(car.associate)car.recovery=worldClock+30;
 note(string(why)+" / "+to_string(job.done)+" COMPLETED",5);job={};
}
void jobTarget(double nearest,double furthest){
 job.node=jobNode(nearest,furthest);
 if(job.node<0){endJob("NO CALLS OUT HERE");return;}
 job.p=nodes[job.node].p;job.hits=0;job.work=0;
 job.until=s.time+45+(job.p-me().p).len()/90;
}
void toggleJob(){
 if(job.kind){endJob("JOB OVER");return;}
 int kind=jobVehicle();
 if(!kind&&taxiCompany>=0&&mounted>=0&&
    (parking[mounted].type==ParkedCar||parking[mounted].type==ParkedVan)&&!parking[mounted].mine)
  kind=TaxiJob;
 if(!kind){note("GET IN A TAXI, COP CAR OR FIRE TRUCK");return;}
 if((chapter>=Chase&&chapter<=HeadHome)||race.track>=0){note("NOT RIGHT NOW");return;}
 if(kind==TaxiJob&&taxiCompany>=0&&!parking[mounted].cab&&parking[mounted].color!=taxiYellow){
  parking[mounted].associate=true;parking[mounted].recovery=0;parking[mounted].company=taxiCompany;
 }
 job={};job.kind=kind;
 jobTarget(400,1500);
 if(job.kind)note(kind==TaxiJob?"TAXI / PICK UP THE FARE":kind==FireJob?"FIRE CALL / PULL UP AND HOLD STILL":
  "VIGILANTE / RAM THE SUSPECT THREE TIMES",5);
}
void recoverTaxiCars(){
 for(auto &car:parking)if(car.associate&&car.recovery>0&&worldClock>=car.recovery){
  if(mounted>=0&&&car==&parking[mounted])continue;
  if((car.p-me().p).len()<160)continue;
  if(car.company<0||car.company>=int(taxiDepots.size()))continue;
  V p=taxiDepots[car.company]+V{64,0};
  if(!openAt(p,14)||any_of(parking.begin(),parking.end(),[&](const StreetVehicle &other){
    return &car!=&other&&carsTouch(p,car.angle,other.p,other.angle);
   }))continue;
  car.p=p;car.speed=car.lateral=0;car.associate=false;car.recovery=0;car.mine=false;car.company=-1;
  note("TAXI COMPANY RECOVERED THE BORROWED CAR",5);
 }
}
string jobTask()const{
 if(job.kind==TaxiJob)return job.stage?"DROP OFF FARE":"PICK UP FARE";
 return job.kind==FireJob?"PUT OUT FIRE":"STOP SUSPECT";
}
void jobPaid(int pay){
 me().money+=pay;job.done++;job.stage=0;
 note("JOB DONE / $"+to_string(pay),4);jobTarget(500,1800);
}
void jobTick(double dt){
 if(!job.kind)return;
 if(jobVehicle()!=job.kind){endJob("YOU LEFT THE VEHICLE");return;}
 if(s.time>job.until){endJob("TOO SLOW");return;}
 auto &car=parking[mounted];
 double away=(car.p-job.p).len();
 bool stopped=abs(car.speed)<15;
 if(job.kind==TaxiJob){
  if(away>80||!stopped)return;
  if(job.stage){jobPaid(20+job.work);return;}
  V from=job.p;job.stage=1;jobTarget(900,3500);
  job.work=(job.p-from).len()/40;
  note("FARE ABOARD / STEP ON IT",4);
 }else if(job.kind==FireJob){
  if(away>130||!stopped){job.work=0;return;}
  job.work+=dt;
  if(int(job.work*10)%2)shots.push_back({car.p,job.p,s.time+.05});
  if(job.work>=4)jobPaid(100*(job.done+1));
 }else{
  // The suspect runs from junction to junction, always away from you.
  V to=nodes[job.node].p-job.p;
  if(to.len()<12){
   int next=job.node;double far=0;
   for(int n:nodes[job.node].links){
    double d=(nodes[n].p-car.p).len();
    if(d>far){far=d;next=n;}
   }
   job.node=next;
  }else{
   job.angle=atan2(to.y,to.x);job.p=job.p+to.unit()*min(to.len(),170*dt);
  }
  if(away<48&&abs(car.speed)>60&&s.time>job.bumped+1){
   job.bumped=s.time;car.speed*=.4;
   if(++job.hits>=3)jobPaid(150*(job.done+1));
   else note("HIT "+to_string(job.hits)+" OF 3",2);
  }
 }
}
void placeJobCars(){
 if(!referenceCanvas())return;
 const StreetVehicle fleet[]={{ParkedCar,coveAt+V{-128,96},0,0,0,false,taxiYellow},
  {ParkedCar,coveAt+V{128,96},0,0,0,false,0x24293d,6,false,true},{ParkedVan,coveAt+V{0,176},0,0,0,false,fireRed}};
 for(auto car:fleet){
  if(any_of(parking.begin(),parking.end(),[&](const StreetVehicle &v){
   return v.color==car.color&&v.police==car.police&&!v.barricade&&(v.p-coveAt).len()<600;}))continue;
  car.p=dryGround(car.p);parking.push_back(car);
 }
}
