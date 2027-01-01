#pragma once
// All distances, damage and delays are arcade values local to Pen City.
enum Group {Hands,Blades,Pistols,Autos,Shotguns,Rifles,Heavy,Thrown,Charges,Tools,Groups};
enum Alt {Kick,HeavyHit,Stab,Butt,Focus,Both,Scope,Lob,Trigger,Survey};
enum WID {Fists,Bat,Crowbar,Hammer,Cue,Club,Machete,Knife,Saw,
 Revolver,Snub,Pistol,BigPistol,Quiet,MachinePistol,Compact,SMG,
 Pump,Double,Sawn,AutoShot,Hunting,Lever,Assault,Battle,Sniper,Scoped,
 LightMG,HeavyMG,Rocket,Launcher,Flame,Mini,Grenade,Bottle,Smoke,Gas,Remote,Timer,
 Extinguisher,Flare,Camera,Binocs,Baton,Arms};
constexpr int PistolTone=8;
constexpr bool usesPistolSound(int weapon){return weapon==Pistol||weapon==BigPistol;}
const char *groupName[]={"FISTS","MELEE","PISTOLS","SMGS","SHOTGUNS","RIFLES","HEAVY","THROWN","CHARGES","TOOLS"};
const char *altName[]={"KICK / HOLD BLOCK","HEAVY SWING","STAB","GUN BASH","STEADY AIM","BOTH BARRELS","SCOPE","SHORT TOSS","DETONATE","ZOOM"};
struct Spec {
 const char *name; Group group; Alt alt;
 int mag, damage,range; double delay,spread;bool repeat=false;
};
constexpr Spec gear[]={
 {"FISTS",Hands,Kick,0,17,33,.27,0},
 {"BASEBALL BAT",Blades,HeavyHit,0,34,53,.44,0},
 {"CROWBAR",Blades,HeavyHit,0,31,46,.36,0},
 {"HAMMER",Blades,HeavyHit,0,43,34,.51,0},
 {"POOL CUE",Blades,HeavyHit,0,24,65,.33,0},
 {"GOLF CLUB",Blades,HeavyHit,0,32,58,.4,0},
 {"MACHETE",Blades,HeavyHit,0,39,47,.41,0},
 {"KNIFE",Blades,Stab,0,23,34,.21,0},
 {"CHAINSAW",Blades,HeavyHit,0,15,46,.085,0,true},
 {"REVOLVER",Pistols,Butt,6,41,534,.34,.028},
 {"SNUB NOSE",Pistols,Butt,5,37,338,.29,.056},
 {"PISTOL",Pistols,Butt,12,26,490,.2,.027},
 {"HEAVY PISTOL",Pistols,Butt,7,50,535,.41,.04},
 {"SUPPRESSED",Pistols,Butt,10,24,420,.23,.016},
 {"MACHINE PISTOL",Autos,Butt,20,15,350,.075,.095,true},
 {"COMPACT SMG",Autos,Focus,24,17,400,.084,.07,true},
 {"SMG",Autos,Focus,32,19,457,.10,.051,true},
 {"PUMP SHOTGUN",Shotguns,Butt,6,15,290,.66,.19},
 {"DOUBLE BARREL",Shotguns,Both,2,16,270,.44,.22},
 {"SAWED OFF",Shotguns,Butt,2,17,195,.37,.3},
 {"AUTO SHOTGUN",Shotguns,Butt,8,13,300,.31,.16,true},
 {"HUNTING RIFLE",Rifles,Focus,5,75,735,.73,.016},
 {"LEVER ACTION",Rifles,Focus,8,53,610,.44,.022},
 {"ASSAULT RIFLE",Rifles,Focus,30,27,610,.105,.052,true},
 {"BATTLE RIFLE",Rifles,Focus,20,36,670,.14,.04,true},
 {"SNIPER RIFLE",Rifles,Scope,4,125,1100,.97,.004},
 {"SCOPED RIFLE",Rifles,Scope,7,86,890,.55,.012},
 {"LIGHT MG",Heavy,Focus,65,25,630,.089,.066,true},
 {"HEAVY MG",Heavy,Focus,90,38,660,.12,.084,true},
 {"ROCKET TUBE",Heavy,Focus,1,160,780,1.05,.01},
 {"GRENADE GUN",Heavy,Focus,5,105,468,.62,.033},
 {"FLAMETHROWER",Heavy,Focus,80,12,149,.066,.17,true},
 {"MINIGUN",Heavy,Focus,150,20,570,.05,.1,true},
 {"GRENADE",Thrown,Lob,5,132,335,.66,0},
 {"FIRE BOTTLE",Thrown,Lob,5,35,310,.69,0},
 {"SMOKE",Thrown,Lob,5,0,326,.56,0},
 {"TEAR GAS",Thrown,Lob,5,0,318,.56,0},
 {"REMOTE CHARGE",Charges,Trigger,4,160,26,.53,0},
 {"TIMED CHARGE",Charges,Lob,4,145,143,.61,0},
 {"EXTINGUISHER",Tools,Focus,100,0,146,.06,.14,true},
 {"FLARE GUN",Tools,Focus,1,24,430,.62,.02},
 {"CAMERA",Tools,Survey,0,0,520,.44,0},
 {"BINOCULARS",Tools,Survey,0,0,850,.31,0},
 {"POLICE BATON",Blades,HeavyHit,0,29,46,.33,0}
};
static_assert(size(gear)==Arms);
template<int slots> struct Loadout {
 int weapon=Fists,hp=100,armour=50,shots=0;
 int rounds[slots]{},reserve[slots]{};
 double cooldown=0,reload=0,swing=0,flinch=0,kickback=0,hit=0,dead=0;
 double policeWait=1.5,evade=-1;
 bool heavy=false;
 Loadout(){for(int i=0;i<slots;i++){rounds[i]=gear[i].mag;reserve[i]=gear[i].mag*(gear[i].mag==1?8:3);}}
};
using Belt=Loadout<Arms>;
struct Bystander {
 V p;int hp=60;double scared=0,down=0,stun=0,wait=0;int mode=0;
};
struct Metal {int hp=145;bool glass=false,flat=false;double burn=0;};
struct Burst {V a,b; double ttl=0;int kind=0,who=0;};
struct Loot {V p;double duration=0;int item=0;};
constexpr int fleet=208,crowd=160;
template<int vehicles,int citizens,int slots=Arms> struct CombatData {
 Loadout<slots> heroes[2];
 Bystander people[citizens];
 Metal body[vehicles];
 Burst effects[128];int nextFx=0;
 Loot drops[32];int nextDrop=0;
 double patrolHp[2]={115,115};
 unsigned seed=1976;
};
using Fight=CombatData<fleet,crowd>;
struct Mouse {
 V at{597,272};
 bool held=false,right=false,zoom=false,block=false;
 double hold=0;
 void cancel(){V a=at;*this={};at=a;}
};
V storePos[]={{1047,862},{6656,862},{1280,2788},{7040,9828},{8960,2788},{12800,864}};
V hospital[]={{1099,1048},{6190,1048},{1280,3608},{6400,10008},{8960,2328},{13440,1048},{7680,7448}};
V center{W/2.,H/2.};
V pedestrianPos(int id,double t){
 static const int oldCols[]={320,960,1600,2240,4160,6080,6720,7360,8000};
 int side=id%2?1:-1;
 if(id>=88&&id<100){
  int i=id-88;
  V p{2560.+(i%4)*640.,30080.+(i/4)*640.};
  return p+V{112.*sin(t*.39+id),side*(61.+19*cos(t*.31+id))};
 }
 if(id>=100&&id<112){
  int i=id-100;
  V p{3090.+(i%4)*410.,5480.+(i/4)*600.};
  return p+V{106.*sin(t*.38+id),side*(58.+22*cos(t*.3+id))};
 }
 if(id>=116&&id<140){
  int i=id-116;V p{10560.+960*(i%4),12540.+(i/4%5)*960.};
  return p+V{185.+105*sin(t*.32+id),side*97.};
 }
 if(id>=50){
  static const auto corners=[](){
   vector<V> v;
   for(int y:rows)for(int x:cols)if(junction(x,y)&&junction(x+640,y)&&(y>1920||x>=8000))v.push_back({x*1.,y*1.});
   return v;
  }();
  V p=corners[((id-50)/2*71)%corners.size()];
  return p+V{310.+152*sin(t*.32+id*5),side*92.};
 }
 int block=id/2,x=oldCols[block<12?block/3:block==12?4:(block-13)/3+5];
 int y=block<12?rows[block%3]:block==12?960:rows[(block-13)%3];
 double sign=(x==2240||x==4160||x==8000)?-1:1;
 return {x+sign*(242.+91*sin(t*.45+x+y+side)),y+side*93.};
}
