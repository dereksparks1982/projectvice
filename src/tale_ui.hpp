#pragma once
void taleArt(Game &g){
 auto &s=g.s;auto &t=s.tale;
 if(visible(storeDoor,200)){
  box(storeDoor.x-20,storeDoor.y-34,40,30,0x34536e);b(storeDoor.x-1,storeDoor.y-34,3,30,cream);
  txt("DEPARTMENT STORE",departmentStore.x+departmentStore.w/2.,departmentStore.y+30,1,ink);
 }
 if(!g.taleLive()&&t.step!=TaleDone)return;
 if(visible(hideout,90)){
  int x=hideout.x-32,y=hideout.y-62;
  box(x,y,64,42,0x8d7b56);b(x-5,y-8,74,12,0x5d4a37);b(x+25,y+16,15,26,ink);
 }
 if(t.step==TaleStore&&visible(kitStart,0))label("LET GO OF ME!",kitStart);
 else if(t.step==TaleLieLow&&visible(hideout,0))label("SHACK",hideout-V{0,30});
}
void nextMovePanel(Game &g){
 auto &t=g.s.tale;
 b(146,96,668,348,ink);b(146,96,668,5,pink);
 txt("THE NEXT MOVE",480,142,4,pink);
 txt("THE GLADES ARE QUIET. FOR NOW.",480,192,2,cream);
 txt("KIT: SO THAT WAS OUR FIRST ONE.",480,232,2,pink);
 txt(t.copsDown?"RAY: THEY'LL NEVER STOP LOOKING FOR US NOW.":"RAY: NOBODY SAW WHERE WE WENT. KEEP IT THAT WAY.",480,262,2,mint);
 txt("KIT: WE NEED MONEY, A CLEAN CAR AND FRIENDS.",480,292,2,pink);
 txt(countyBase==CountyBase::Reference?"RAY: MANGROVE COVE. SOMEONE THERE OWES ME.":"RAY: CYPRESS CROSSING. SOMEONE THERE OWES ME.",480,322,2,mint);
 txt("TAKE "+g.money(t.loot)+"   /   PHONE 9 FOR THE PAPER",480,368,2,gold);
 txt("ENTER  CONTINUE",480,414,2,ice);
}
void dailyPanel(Game &g){
 auto &t=g.s.tale;
 b(196,40,568,460,0xefe6cf);box(206,50,548,440,0xefe6cf,ink,3);
 txt("THE PEN DAILY",480,86,4,ink);b(226,110,508,3,ink);
 string lead=t.copsDown?"OFFICER SHOT DEAD; MANHUNT ON":
  t.facts&StoreClerkDown?"MASON'S CLERK MURDERED":
  t.facts&StationTaken?"COUPLE HOLD UP LUCERO GAS":
  t.facts&CruiserTaken?"POLICE CRUISER STOLEN":
  t.civiliansDown?"KILLING SHOCKS THE COUNTY":
  t.facts&GuardDown?"STORE GUARD SLAIN AT MASON'S":"QUIET WEEK IN PEN CITY";
 txt(lead,480,144,2,ink);
 int y=184;auto line=[&](string v){txt(v,232,y,2,deep,-1);y+=28;};
 if(t.facts&GuardDown)line("A MASON'S GUARD DIED ON THE SIDEWALK.");
 if(t.facts&StoreClerkDown)line("A SHOP CLERK NEVER WENT HOME.");
 if(t.facts&StationTaken)line("THE LUCERO TILL IS "+g.money(t.loot)+" LIGHT.");
 if(t.facts&CruiserTaken)line("DESK SERGEANT: 'WE WANT OUR CAR BACK.'");
 if(t.copsDown)line("OFFICERS KILLED: "+to_string(t.copsDown));
 if(t.civiliansDown)line("CIVILIANS KILLED: "+to_string(t.civiliansDown));
 if(y==184)line("FISHING IS GOOD. CRIME IS NOT NEWS.");
 b(226,384,508,3,ink);
 txt("WORD ON THE STREET",480,406,2,ink);
 txt("PASSIVE "+to_string(t.style[Passive])+"   STREET "+to_string(t.style[Mid])+"   PSYCHO "+to_string(t.style[Psycho]),480,436,2,deep);
 txt("ESC  FOLD THE PAPER",480,470,1,ink);
}
