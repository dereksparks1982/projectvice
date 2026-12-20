bool machineryAction(){
 if(me().car<0||!machine(car().type))return false;
 auto &use=s.machine[me().car];auto &a=car();
 if(abs(a.v)>8){note("STOP THE MACHINE FIRST");return true;}
 if(a.type==Dozer){
  use.tool=!use.tool;use.work=0;
  note(use.tool?"BLADE DOWN   /   DRIVE TO CUT   RMB DUMPS SPOIL":"BLADE UP");
  return true;
 }
 V target=camera+mouse.at-center,d=target-me().p;
 if(d.len()>125)target=me().p+d.unit()*125;
 int room=96-use.spoil;
 if(room<=0){note("BUCKET FULL   /   RIGHT CLICK TO DUMP");return true;}
 int moved=earthDig(s.earth,target,58,2,room);
 use.spoil+=moved;
 note(moved?"EXCAVATOR   /   +"+to_string(moved)+" SPOIL   /   "+to_string(use.spoil)+"/96":"CAN'T DIG THERE");
 return true;
}
bool machineryPointer(bool secondary,bool down){
 if(!down||view||me().car<0||!machine(car().type))return false;
 auto &use=s.machine[me().car];auto &a=car();
 if(abs(a.v)>8){note("STOP THE MACHINE FIRST");return true;}
 if(!secondary)return machineryAction();
 V target=camera+mouse.at-center,d=target-me().p;
 if(d.len()>125)target=me().p+d.unit()*125;
 if(!use.spoil){note("NO SPOIL TO DUMP");return true;}
 int placed=earthFill(s.earth,target,min(use.spoil,a.type==Excavator?48:64));
 use.spoil-=placed;
 note(placed?"DUMPED "+to_string(placed)+" SPOIL   /   "+to_string(use.spoil)+" LEFT":"CAN'T DUMP THERE");
 return true;
}
void machineryWork(int id,double moved){
 auto &a=s.cars[id];auto &use=s.machine[id];
 if(a.type!=Dozer||!use.tool||moved<=0)return;
 use.work+=moved;
 while(use.work>=24){
  int cut=earthDoze(s.earth,a.p+dir(a.a)*56,a.a);
  use.spoil=min(1200,use.spoil+cut);use.work-=24;
 }
 a.v*=.992;
}
