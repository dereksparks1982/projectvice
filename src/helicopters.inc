struct PoliceHelicopter{V p;double angle=0,unseen=0;int hp=12;};
vector<PoliceHelicopter> policeHelicopters;
double helicopterBackupAt=0;
void placeHelicopters(){
 if(!referenceCanvas())return;
 for(V at:{V{741,316},V{480,749}}){
  V p=serviceSpot(imageSpot(at.x,at.y));
  if(none_of(parking.begin(),parking.end(),[&](const StreetVehicle &v){return (v.type==Helipad||v.type==ParkedHelicopter)&&(v.p-p).len()<512;}))
   parking.push_back({Helipad,p,0});
 }
}
bool helicopterSees(const PoliceHelicopter &heli){
 // The designated swamp hide is under the canopy, not visible from the air.
 if(chapter==Swamp&&mounted<0&&(me().p-swampAt).len()<110)return false;
 return heli.hp>0&&(heli.p-me().p).len()<800&&sightLine(heli.p,me().p);
}
void helicopterTick(double dt){
 bool opening=chapter>=Chase&&chapter<=Swamp;
 if(!opening&&streetStars<3){policeHelicopters.clear();helicopterBackupAt=0;return;}
 if(policeHelicopters.empty()&&s.time>=helicopterBackupAt&&(opening||streetStars>=4)){
  policeHelicopters.push_back({me().p+V{200,-120}});lastKnown=me().p;
 }
 bool seen=false;
 for(auto &heli:policeHelicopters){
  if(heli.hp<=0)continue;
  bool visible=helicopterSees(heli);seen|=visible;
  heli.unseen=visible?0:heli.unseen+dt;
  V target=visible?me().p:lastKnown;
  V goal=target+dir(s.time*.35)*220,to=goal-heli.p;
  if(to.len()>1){heli.angle=atan2(to.y,to.x);heli.p=heli.p+to.unit()*min(to.len(),310*dt);}
  if(visible){lastKnown=me().p;policeUnseen=0;}
 }
 bool hadAircraft=!policeHelicopters.empty();
 policeHelicopters.erase(remove_if(policeHelicopters.begin(),policeHelicopters.end(),[](const PoliceHelicopter &h){
  return h.hp<=0||h.unseen>18;
 }),policeHelicopters.end());
 if(hadAircraft&&policeHelicopters.empty())helicopterBackupAt=s.time+12;
 if(seen&&chapter==Swamp)hidden=0;
}
void flyStreetHelicopter(Controls c,double dt){
 auto &v=parking[mounted];
 v.angle+=c.x*dt*1.7;
 v.speed=clamp(v.speed-c.y*240*dt,-120.,380.);
 if(!c.y)v.speed*=pow(.4,dt);
 V q=v.p+dir(v.angle)*v.speed*dt;
 if(!inMap(q)){v.speed=0;return;}
 v.p=me().p=q;me().a=v.angle;
}
