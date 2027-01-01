// Included inside Game. Bodies remain until a recovery crew physically collects them.
struct Casualty{int id;V p;double angle;bool alive,police;int person=0;double ready=0;};
struct MedicalJob{bool active=false;int phase=0;Casualty subject{};V p,medic,destination;double angle=0;
 vector<V> path{};size_t step=0;};
vector<Casualty> casualties;
vector<V> medicalCenters;
MedicalJob medical;
int nextCasualty=1;
void placeMedicalCenters(){
 for(V yard:yards)medicalCenters.push_back(dryGround(yard+V{400,0}));
}
void addCasualty(V p,double angle,bool alive,bool police,int person=0){
 casualties.push_back({nextCasualty++,p,angle,alive,police,person,worldClock+30});
}
void injurePerson(Person &person){
 if(person.hp<=0)return;
 person.hp=0;addCasualty(person.p,person.angle,true,false,person.id);spill(person);
 reports.erase(remove_if(reports.begin(),reports.end(),[&](const Report &r){return r.witness==person.id;}),reports.end());
 note("PERSON INJURED / AMBULANCE REQUESTED",3);
}
void startMedical(const Casualty &body){
 int to=nearestNode(body.p,1200),from=-1;
 for(int n:nodesNear(body.p,1600))if((nodes[n].p-me().p).len()>620&&
    (from<0||(nodes[n].p-body.p).len()<(nodes[from].p-body.p).len()))from=n;
 if(to<0)return;
 if(from<0)from=to;
 medical={};medical.active=true;medical.subject=body;medical.path=roadRoute(from,to);
 medical.p=nodes[from].p;medical.medic=medical.p;
}
void medicalReturn(){
 V destination={clamp(medical.p.x+800,250.,MX-250.),medical.p.y};
 if(!medicalCenters.empty()){
  destination=medicalCenters.front();
  for(V p:medicalCenters)if((p-medical.p).len()<(destination-medical.p).len())destination=p;
 }
 int from=nearestNode(medical.p,1200),to=nearestNode(destination,1200);
 medical.path=from>=0&&to>=0?roadRoute(from,to):vector<V>{};
 if(medical.path.empty())medical.path={destination};
 else medical.path.push_back(destination);
 medical.destination=destination;
 medical.step=0;medical.phase=3;
}
void medicalTick(double dt){
 if(!medical.active){
  for(auto &body:casualties)if(worldClock>=body.ready){startMedical(body);if(medical.active)break;}
  return;
 }
 auto &job=medical;
 if(job.phase==1||job.phase==2){
  V goal=job.phase==1?job.subject.p:job.p;
  double angle=0,steps=0;stepToward(job.medic,goal,55,dt,angle,steps);
  if(job.phase==2){
   for(auto &body:casualties)if(body.id==job.subject.id)body.p=job.medic+V{0,12};
  }
  if((job.medic-goal).len()<16){
   if(job.phase==1){job.phase=2;return;}
   casualties.erase(remove_if(casualties.begin(),casualties.end(),[&](const Casualty &body){return body.id==job.subject.id;}),casualties.end());
   if(job.subject.person)people.erase(remove_if(people.begin(),people.end(),[&](const Person &p){
    return p.id==job.subject.person&&p.hp<=0;}),people.end());
   cops.erase(remove_if(cops.begin(),cops.end(),[&](const Cop &c){return c.hp<=0&&(c.p-job.subject.p).len()<48;}),cops.end());
   medicalReturn();
  }
  return;
 }
 if(job.phase==0&&(job.p-job.subject.p).len()<220){job.phase=1;job.medic=job.p;return;}
 V goal=job.step<job.path.size()?job.path[job.step]:job.phase==3?job.destination:job.subject.p;
 if((goal-job.p).len()<16){
  if(job.step<job.path.size())job.step++;
  else if(job.phase==3){
   note(job.subject.alive?"PATIENT DELIVERED TO HOSPITAL":"BODY DELIVERED TO MORGUE",4);job={};return;
  }else{job.phase=1;job.medic=job.p;return;}
 }
 V heading=(goal-job.p).unit();
 for(double turn:{0.,.5,-.5}){
  V q=job.p+dir(atan2(heading.y,heading.x)+turn)*(min((goal-job.p).len(),240*dt));
  if(openAt(q,14)&&!carBlocks(job.p,q,atan2(heading.y,heading.x)+turn,&job)){
   job.p=q;job.angle=atan2(heading.y,heading.x)+turn;return;
  }
  if(job.phase==0&&(job.p-job.subject.p).len()<1200){job.phase=1;job.medic=job.p;}
 }
}
static void writeCasualty(ostream &out,const Casualty &body){
 out<<body.id<<' '<<body.p.x<<' '<<body.p.y<<' '<<body.angle<<' '<<body.alive<<' '<<body.police<<' '<<body.person<<' '<<body.ready<<'\n';
}
static bool readCasualty(istream &in,Casualty &body){
 return bool(in>>body.id>>body.p.x>>body.p.y>>body.angle>>body.alive>>body.police>>body.person>>body.ready)&&
  body.id>0&&isfinite(body.p.x)&&isfinite(body.p.y)&&inMap(body.p)&&isfinite(body.angle)&&isfinite(body.ready);
}
