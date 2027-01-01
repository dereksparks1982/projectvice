#pragma once
void cursor(Game &g){
 auto m=g.mouse.at;int x=m.x,y=m.y;U c=g.belt().hit>0?pink:white;
 int gap=g.mouse.right?4:7+int(g.belt().kickback*9);
 for(int n:{-1,1}){
  b(x+n*gap-4,y-2,8,5,ink);b(x-2,y+n*gap-4,5,8,ink);
  b(x+n*gap-3,y-1,6,3,c);b(x-1,y+n*gap-3,3,6,c);
 }
 b(x-1,y-1,3,3,gold);
}
void carried(Game&g,int id){
 Hero &p=g.s.h[id];auto &a=g.s.fight.heroes[id];int w=a.weapon;
 if(a.dead>0||!visible(p.p))return;
 V aim=id==g.s.active?g.facing():V{};
 double ang=aim.len()>.5?atan2(aim.y,aim.x):p.a;
 if(p.car>=0&&id!=g.s.active)return;
 double swing=a.swing/.23;
 if(gear[w].group==Blades&&w!=Knife&&a.swing>0)ang+=(swing*2-1)*1.12;
 Stamp t(p.p,ang);
 if(w==Fists){
  if(p.car>=0)return;
  bool block=g.mouse.block&&id==g.s.active;
  for(int k:{-1,1}){
   int d=block?9:7;
   if(a.swing>0&&k==1)d+=a.heavy?17:11;
   t.r(d-4,k*6-4,10,8,ink);t.r(d-2,k*6-2,6,4,block?mint:a.heavy&&a.swing>0?cream:0xe8a679);
  }return;
 }
 bool rider=p.car>=0&&bike(g.s.cars[p.car].type);
 bool handsVisible=p.car<0||rider;
 bool longGun=gear[w].group>=Autos&&gear[w].group<=Heavy;
 int n=handsVisible?(longGun?1:5):27;
 if(a.swing>0&&a.heavy&&gear[w].alt==Butt)n+=handsVisible?5:11;
 U skin=id?0xbd6648:0xe7a576;
 auto hand=[&](int reach,int side){
  V shoulder=p.p+t.u*2+t.v*(side*8);
  V grip=p.p+t.u*reach+t.v*(side*3);
  line(shoulder,grip,6,ink);line(shoulder,grip,4,skin);
 };
 if(handsVisible){
  hand(n+3,1);
  if(longGun)hand(n+13,-1);
  else t.r(-4,-12,10,4,skin);
 }
 if(gear[w].group==Blades){
  int length=min(gear[w].range-8,46);
  if(w==Knife&&a.swing>0)length+=7;
  t.r(n,-2,length,6,ink);t.r(n+1,0,length-3,2,w==Bat||w==Cue?gold:cream);
  if(w==Hammer||w==Club)t.r(n+length-5,-6,5,12,blue);
  if(w==Saw)t.r(n,-6,20,12,red);
  if(w==Machete)t.r(n+6,-4,19,4,white);
 }else if(gear[w].group==Thrown||gear[w].group==Charges){t.r(n,-5,10,10,ink);t.r(n+2,-3,6,6,gold);}
 else {
  int length=gear[w].group==Pistols?15:gear[w].group==Heavy?39:31;
  if(w==Camera||w==Binocs)length=11;
  t.r(n,-4,length,8,ink);t.r(n+1,-3,length-2,2,0xa7b9bb);t.r(n+4,1,length/2,3,0x69523c);
  if(w==Rocket||w==Mini)t.r(n+10,-6,21,12,0x41454f);
  if(a.swing>.035&&gear[w].mag){t.r(n+length,-3,9,6,gold);t.r(n+length+3,-1,11,3,cream);}
 }
 if(handsVisible){
  t.r(n+1,1,5,4,skin);
  if(longGun)t.r(n+11,-5,5,4,skin);
 }
}
void streets(Game &g){
 auto &f=g.s.fight;
 for(auto q:storePos){box(q.x-16,q.y-14,32,28,ink,gold);txt("$",q.x,q.y,2,gold);}
 for(auto q:hospital){box(q.x-14,q.y-14,28,28,cream);txt("+",q.x,q.y,3,red);}
 for(int j=0;j<crowd;j++){
  auto &n=f.people[j];if(!visible(n.p))continue;
  if(n.hp<=0){if(n.down>28){b(n.p.x-11,n.p.y-4,22,8,ink);b(n.p.x-7,n.p.y-3,10,6,blue);}continue;}
  auto &local=g.s.coast.local[j];V aim=g.s.h[max(local.target,0)].p-n.p;
  double angle=n.scared>0?atan2(aim.y,aim.x)+(n.mode==1?PI:0.):0;
  U outfit=j>=100&&j<112?(j%2?0x9f7553:0x66754a):
   j>=88&&j<100?(j%2?0x8f6c53:0x59717b):j%2?gold:0xbc85e9;
  person(n.p,n.stun>0?red:j>=crowd-pumps?mint:outfit,angle,g.s.time*10,j%3);
  if(n.mode>=2&&n.scared>0){
   txt("!",n.p.x,n.p.y-20,2,red);
   if(n.mode==3){Stamp gun(n.p,angle);gun.r(6,-3,19,7,ink);gun.r(12,-2,11,2,cream);}
  }
 }
 for(auto &d:f.drops)if(d.duration>0){
  if(g.s.coast.wallet[&d-f.drops]){box(d.p.x-12,d.p.y-8,24,16,mint);txt("$",d.p.x,d.p.y,1,ink);}
  if(d.item){box(d.p.x+8,d.p.y-8,25,10,gold);box(d.p.x+10,d.p.y-3,9,11,gold);}
 }
}
void damageArt(Game &g,int j){
 Car &a=g.s.cars[j];if(!visible(a.p))return;auto &m=g.s.fight.body[j];Stamp t(a.p,a.a);
 if(m.glass){t.r(11,-10,5,20,ink);t.r(12,-8,2,7,ice);}
 if(m.flat)t.r(15,12,13,6,red);
 if(m.hp<65)t.r(19,-10,11,19,deep);
 if(m.hp==0){t.r(-30,-14,58,28,0x292536);t.r(-17,-11,25,22,0x51414a);}
 if(m.burn>0){disk(a.p.x+9,a.p.y-8,10,red);disk(a.p.x+10,a.p.y-11,7,gold);}
}
void effects(Game &g){
 for(auto &e:g.s.fight.effects)if(e.ttl>0){
  if(e.kind==-1||e.kind==-6){line(e.a,e.b,2,e.kind==-1?0xffe294:pink);disk(e.b.x,e.b.y,3,cream);}
  else if(e.kind==-2){int r=8+int((.5-e.ttl)*110);disk(e.a.x,e.a.y,r,red);disk(e.a.x,e.a.y,r*.81,gold);disk(e.a.x,e.a.y,r*.55,cream);}
  else if(e.kind==-3){V q=e.a+(e.b-e.a).left()*(3-e.ttl*10);b(q.x,q.y,4,3,gold);}
  else if(e.kind==-4||e.kind==-5){line(e.a,e.b,4,e.kind==-5?ice:red);disk(e.b.x,e.b.y,9,e.kind==-5?white:gold);}
  else if(e.kind<-10){
   for(int i=0;i<13;i++){V a=e.a+dir(i*1.93+e.ttl)*(i*4);disk(a.x,a.y,14+i%4,
    e.kind==-10-Bottle?(i%2?gold:red):e.kind==-10-Smoke?0x9697ae:0x92b776);}
  }else{
   double k=e.kind==Remote?0.:clamp((e.ttl-(e.kind==Timer?2.6:.25))/.5,0.,1.);
   V q=e.a+(e.b-e.a)*k;b(q.x-6,q.y-3,12,6,ink);q.y-=sin(k*PI)*26;
   box(q.x-6,q.y-6,12,12,int(e.ttl*6)%2?red:gold);
  }
 }
}
void zoomView(){
 static vector<U> temp;temp=buf;
 for(int y=0;y<H;y++)for(int x=0;x<W;x++)
  buf[y*W+x]=temp[int(H/2+(y-H/2)/1.65)*W+int(W/2+(x-W/2)/1.65)];
}
V wedge(int i){return V{297,255}+dir(-PI/2+i*PI*2/int(Groups))*166;}
void chooseUnder(Game &g,bool click){
 V m=g.mouse.at;
 for(int i=0;i<Groups;i++){
  V d=m-wedge(i);
  if(abs(d.x)<58&&abs(d.y)<25){
   if(click&&g.category!=i){g.category=i;for(int w=0;w<Arms;w++)if(gear[w].group==i){g.hover=w;break;}}
   return;
  }
 }
 int y=117;
 for(int i=0;i<Arms;i++)if(gear[i].group==g.category){
  if(m.x>=558&&m.x<901&&abs(m.y-y)<18){g.hover=i;if(click)g.selectSlot(i);return;}y+=40;
 }
 if(click&&(m-V{297,255}).len()<98)g.selectSlot(g.hover);
}
void arsenalPanel(Game &g){
 b(36,28,888,484,ink);b(36,28,888,5,pink);b(532,56,2,392,road);
 txt(g.rack==1?"BOOT":g.rack==2?"DEALER":"LOADOUT",560,66,3,cream,-1,true);txt(names[g.s.active],895,66,2,mint,1);
 disk(297,255,170,road);disk(297,255,139,ink);disk(297,255,115,deep);
 for(int i=0;i<Groups;i++){
  V q=wedge(i);bool on=i==g.category;
  box(q.x-58,q.y-18,116,36,on?gold:road,on?gold:0x746c89);
  txt(groupName[i],q.x,q.y,2,on?ink:white);
 }
 int y=117;
 for(int i=0;i<Arms;i++)if(gear[i].group==g.category){
  bool on=i==g.hover;b(558,y-17,341,34,on?mint:deep);
  txt(gear[i].name,570,y,2,on?ink:cream,-1);
  txt(g.slotLabel(i),885,y,2,on?ink:!g.owned(i)?pink:ice,1);y+=40;
 }
 const Spec w=gear[g.hover];
 txt(w.name,297,226,2,cream);
 txt("RIGHT CLICK",297,260,1,ice);txt(altName[w.alt],297,284,2,gold);
  string help=g.rack==1?"CLICK OWNED ITEM TO STOW OR CARRY   /   ESC CLOSE":
  g.rack==2?"CASH "+g.money(g.me().money)+"   /   CLICK PRICE TO BUY   /   ESC CLOSE":
  "CLICK OR WHEEL TO SELECT   /   Q EQUIP   /   ESC BACK";
 txt(help,480,478,2,cream);
 cursor(g);
}
void combatHud(Game &g){
 auto &a=g.belt();int i=a.weapon;
 b(18,78,215,22,ink);
 for(int k=0;k<2;k++){b(29+102*k,83,93,9,road);b(29+102*k,83,int(.93*(k?a.armour:a.hp)),9,k?ice:red);}
 string ammo=a.reload>0?"RELOAD":a.dead>0?"DOWN":g.mouse.block?"BLOCK":gear[i].mag?to_string(a.rounds[i])+"/"+to_string(a.reserve[i]):"";
 b(630,444,312,40,ink);b(630,444,5,40,pink);
 txt(gear[i].name,648,464,2,cream,-1);txt(ammo,929,464,2,gold,1);

 if(a.flinch>0){b(0,0,W,5,red);b(0,H-5,W,5,red);}
 if(a.dead>0){shade(170);banner("WASTED",480,260,pink,4);txt("RETURNING TO CLINIC",480,320);}
}
void storePanel(Game &g){
 b(218,130,524,280,ink);bool clinic=g.vendor()==2;
 banner(clinic?"CLINIC":"SUPPLY COUNTER",480,179,clinic?pink:gold,3);
 txt(clinic?"1  TREATMENT      $15":"1  CURRENT AMMO   $15",480,237);
 if(!clinic){txt("2  ARMOUR         $40",480,281);txt("3  ALL AMMO       $75",480,320);txt("4  WEAPONS",480,350,2,gold);}
 txt("ESC  BACK",480,380,2,mint);
}
