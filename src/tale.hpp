#pragma once
// Saved story and reputation data. It sits at the end of State so that saves
// made before the opening story existed still load.
enum TaleStep{TaleOff,TaleStore,TaleDrive,TaleHoldup,TaleRun,TaleDitch,TaleLieLow,TaleDone};
enum Style{Passive,Mid,Psycho};
enum PaperFact{GuardDown=1,StoreClerkDown=2,StationTaken=4,CruiserTaken=8};
struct Tale {
 double timer=0,kitShot=0,stuck=0,back=0;
 int step=TaleOff,facts=0,car=-1,copsDown=0,civiliansDown=0,loot=0;
 int style[3]{};
 bool riding=false,seat=false,holdFire=false,spared=false;
};
constexpr int StoreGuard=143,StoreClerk=144,TaleStation=13,PerkAt=5,MixedAt=3;
constexpr Rect departmentStore{5590,9640,340,130};
constexpr V storeDoor{5760,9800},rayStart{5610,9842},kitStart{5786,9802},guardPost{5822,9804},
 clerkPost{5700,9796},getaway{5900,9886},gladesMark{4710,15200},hideout{4560,15110};
