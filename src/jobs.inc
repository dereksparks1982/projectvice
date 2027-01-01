// Included inside Game. The classic side jobs: taxi fares, vigilante and fire calls.
enum JobKind{NoJob,TaxiJob,VigilanteJob,FireJob,ChopJob};
static constexpr U taxiYellow=0xf2c230,fireRed=0xd8262f;
struct Job{int kind=NoJob,stage=0,done=0,hits=0,node=-1;V p;double angle=0,until=0,work=0,bumped=0;int paint=0,type=0;string paintName;} job;
static constexpr const char *chopColors[]={"BLACK","BLUE","GREEN","RED","YELLOW"};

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
 for(auto &car:parking)car.chopTarget=false;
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
 if(mounted<0&&referenceCanvas()&&(me().p-coveAt).len()<150){
  if((chapter>=Chase&&chapter<=HeadHome)||streetStars||feud||race.track>=0){note("NOT RIGHT NOW");return;}
  const int types[]={ParkedCar,ParkedPickup,ParkedVan,ParkedMotor};
  const U paints[]={0x303030,0x3569a0,0x4c8b49,0xb63e3e,0xe3c73c};
  for(int tries=0;tries<100;tries++){
   int n=jobNode(1000,12000);
   if(n<0||(nodes[n].p-me().p).len()<1000)continue;
   V heading;lines[nodes[n].road].point(nodes[n].s,&heading);
   V target=dryGround(nodes[n].p+heading.left()*100);
   StreetVehicle car{types[int(cityRoll()*4)%4],target,atan2(heading.y,heading.x)};
   int paint=int(cityRoll()*5)%5;
   car.color=paints[paint];car.model=1+unsigned(cityRoll()*5);car.chopTarget=true;
   string paintName=chopColors[paint];
   if(car.type!=ParkedMotor){
    vector<const CityVehicleDesign*> choices;
    for(const auto &design:cityVehicleDesigns)if(design.type==car.type)choices.push_back(&design);
    const auto &design=*choices[size_t(cityRoll()*choices.size())%choices.size()];
    car.model=cityModelOffset+design.sprite;car.color=design.color;paintName=design.paint;
   }
   if(!rideGround(target,car.type,14)||carBlocks(target,target,car.angle,nullptr))continue;
   parking.push_back(car);job={};job.kind=ChopJob;job.node=n;job.p=target;job.paint=paint;job.type=car.type;job.paintName=paintName;
   note("CHOP SHOP / "+jobTask(),6);
   return;
  }
  note("CHOP SHOP / NO CLEAR TARGET FOUND",5);return;
 }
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
 if(job.kind==ChopJob)return job.stage?"DELIVER STOLEN VEHICLE":
  string("STEAL ")+job.paintName+" "+
  (job.type==ParkedVan?"VAN":job.type==ParkedPickup?"PICKUP":job.type==ParkedMotor?"MOTORCYCLE":"CAR");
 if(job.kind==TaxiJob)return job.stage?"DROP OFF FARE":"PICK UP FARE";
 return job.kind==FireJob?"PUT OUT FIRE":"STOP SUSPECT";
}
void jobPaid(int pay){
 me().money+=pay;job.done++;job.stage=0;
 note("JOB DONE / $"+to_string(pay),4);jobTarget(500,1800);
}
void jobTick(double dt){
 if(!job.kind)return;
 if(job.kind==ChopJob){
  auto target=find_if(parking.begin(),parking.end(),[](const StreetVehicle &v){return v.chopTarget;});
  if(target==parking.end()||target->hp<=0){endJob("TARGET LOST");return;}
  bool driving=mounted>=0&&&parking[mounted]==&*target;
  if(driving&&job.stage==0){job.stage=1;note("BRING IT TO THE CHOP SHOP",5);}
  job.p=driving?coveAt:target->p;
  if(driving&&(target->p-coveAt).len()<120&&abs(target->speed)<15){
   int pay=250+int(cityRoll()*251);
   me().money+=pay;removeVehicle(mounted);job={};
   note("CHOP SHOP / $"+to_string(pay)+" / Y FOR ANOTHER JOB",6);autosave();
  }
  return;
 }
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
  {ParkedCar,impoundAt+V{128,96},0,0,0,false,0x24293d,6,false,true},{ParkedVan,coveAt+V{0,176},0,0,0,false,fireRed}};
 for(auto car:fleet){
  if(any_of(parking.begin(),parking.end(),[&](const StreetVehicle &v){
   return v.color==car.color&&v.police==car.police&&!v.barricade&&(v.p-car.p).len()<600;}))continue;
  car.p=dryGround(car.p);parking.push_back(car);
 }
}
