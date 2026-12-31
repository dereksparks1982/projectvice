bool byDoor(V p){return samePlace(p,{742,634},52)&&p.x>665&&p.x<814;}
bool byCase(){return samePlace(me().p,jewels,59)&&clear(me().p,jewels);}
string shopHint(){
 if(afloat()||me().car>=0)return "";
 if(byDoor(me().p))return s.county.shut?"F  OPEN DOOR":"F  CLOSE DOOR";
 if(samePlace(me().p,washSink,50)&&clear(me().p,washSink))return "F  MEDICINE CABINET";
 if(byCase())return (s.time<s.county.restock||s.county.kit[0].diamonds||s.county.kit[1].diamonds)?"DISPLAY EMPTY":"F  TAKE JEWELS";
 if(bag().diamonds){
  if(samePlace(me().p,fence,80))return "F  SELL BAG   $750";
  if(samePlace(me().p,precinct,75))return "F  LOG EVIDENCE   $300";
 }
 return "";
}
bool shopAction(){
 if(shopHint().empty())return false;
 auto &c=s.county;
 if(byDoor(me().p)){
  if(!c.shut){
   for(auto &h:s.h)if(wcDoor.covers(h.p,9)){note("STEP CLEAR OF DOOR");return true;}
   for(auto &u:c.unit)if(u.walking&&wcDoor.covers(u.feet,9)){note("SOMEONE IS IN THE WAY");return true;}
  }
  c.shut=!c.shut;tone=2;return true;
 }
 if(samePlace(me().p,washSink,50)){
  if(s.time<c.medication)note("EMPTY CABINET");
  else if(belt().hp>=100)note("HEALTH FULL");
  else{belt().hp=min(100,belt().hp+25);c.medication=s.time+180;note("FIRST AID   /   +25");}
  return true;
 }
 if(byCase()){
  if(c.restock>s.time||c.kit[0].diamonds||c.kit[1].diamonds){note("EMPTY DISPLAY");return true;}
  c.restock=s.time+300;bag().diamonds=true;
  report(s.active,2,jewels);air(s.active,JewelsAlarm);
  note("SILENT ALARM   /   BAG IN HAND   /   M FOR BUYERS",4);return true;
 }
 bool sold=samePlace(me().p,fence,80);
 me().money+=sold?750:300;bag().diamonds=false;
 if(sold){
  note("FENCE   /   I NEVER SAW YOU. +$750");say(Sale,fence);
 }else{
  bag().exposure=max(0,bag().exposure-10);note("EVIDENCE LOCKER   /   +$300");
 }
 return true;
}
// A ripe nut appears periodically beside each junction palm. No hunger
// clock, and a harvested spot cannot be farmed until the next crop.
V coconut(int index){
 auto &j=crossings()[index];
 return j.p+V{index%2?114.:-114.,index%3?137.:-137.};
}
bool ripe(int i){
 V palm=crossings()[i].p+V{i%2?132.:-132.,i%3?135.:-135.};
 return !natureCleared(palm)&&s.county.picked[i]<=s.time&&fmod(s.time+i*11,52.)>17;
}
int nearbyFruit(){
 if(afloat()||me().car>=0)return -1;
 for(int i=0;i<int(crossings().size())&&i<maxTrees;i++){
  V p=coconut(i);
  if(ripe(i)&&samePlace(p,me().p,39)&&openAt(p,3)&&clear(p,me().p))return i;
 }
 return -1;
}
void eat(int i){
 if(belt().hp==100){note("HEALTH FULL");return;}
 belt().hp=min(100,belt().hp+10);s.county.picked[i]=s.time+100;
 note("COCONUT   /   +10 HEALTH");
}
