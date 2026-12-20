V homeBay(){return homes[s.active];}
bool atHome(){return !afloat()&&samePlace(me().p,homeBay(),110);}
int bayFor(int i)const{
 for(int id:{0,1})for(int parked:s.motors.driver[id].bays)if(parked==i+1)return id;
 return -1;
}
void storeRide(){
 int i=me().car;
 if(i<0)return;
 auto &a=car();
 if(abs(a.v)>4||s.fight.body[i].burn>0||s.fight.body[i].hp<=0){note("STOP WITH A SOUND ENGINE");return;}
 if(a.owner>=0&&a.owner!=s.active){note("YOUR PARTNER OWNS THIS RIDE");return;}
 if(s.guest==s.active||(s.rider==s.active&&s.tow==2)||trip().race){note("FINISH THIS RUN FIRST");return;}
 for(int &slot:driver().bays)if(!slot){
  // Keep the same fleet identity. Storage positions are outside the playable bounds.
  slot=i+1;me().car=-1;a.p={-2000.-i*128.,-2000};a.v=0;a.traffic=0;
  camera=focus();note(string(model(i).name)+"   /   IN HOME GARAGE");return;
 }
 note("GARAGE FULL   /   NOTHING REPLACED");
}
void homeAction(int key){
 if(key==27||key=='u'){view=0;return;}
 if(key=='h'){trip().pin=homeBay();view=0;note("APARTMENT PINNED");return;}
 if(file().stars||file().pending.witness>=0){view=0;note("LOSE THE HEAT FIRST");return;}
 if(key=='g'&&me().car>=0){view=0;storeRide();return;}
 if(!atHome()||me().car>=0)return;
 if(key=='r'){belt().hp=100;bag().adrenaline=100;view=0;note("RESTED   /   HEALTH RESTORED");return;}
 if(key=='c'){bag().coat=(bag().coat+1)%4;return;}
 if(key=='b'){bank(true);return;}
 if(key=='w'){bank(false);return;}
 if(key<'1'||key>'8')return;
 int &slot=driver().bays[key-'1'];int i=slot-1;
 if(i<0)return;
 V p=homeBay();view=0;
 if(!space(p,i,0)||samePlace(p,other().p,48)){note("BAY BLOCKED   /   CAR KEPT INSIDE");return;}
 auto &a=s.cars[i];a.p=p;a.a=0;
 me().p=p;me().car=i;me().a=0;slot=0;camera=focus();note(string("OUT OF GARAGE   /   ")+model(i).name);
}
