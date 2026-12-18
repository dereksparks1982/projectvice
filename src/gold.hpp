#pragma once
// Bayfront goldsmith. The till and the WC are in the same world as the
// street, so a pursuit can pass through the entrance without loading a scene.
constexpr Rect goldsmith{448,448,384,384},washroom{640,448,192,192};
constexpr Rect wcDoor{706,628,72,12};
constexpr V jewels{527,700},fence{5905,870},washSink{789,495};
constexpr Rect shopWalls[]={
 {448,448,384,14},{448,448,14,384},{818,448,14,384},
 {448,818,146,14},{686,818,146,14},
 {634,448,12,192},{646,628,60,12},{778,628,40,12},
 {486,656,91,34},{482,506,36,108},{734,706,64,68}
};
void shopArt(V camera,bool locked,bool empty,bool medicine){
 if(!visible({640,640},340))return;
 auto fill=[](Rect r,U c){b(r.x,r.y,r.w,r.h,c);};
 fill(goldsmith,0x8d4347);
 for(int x=462;x<818;x+=19)for(int y=462;y<818;y+=19)
  b(x,y,17,17,((x+y)/19)%2?0x984e4c:0xa25750);
 box(587,655,110,165,0x77344a,0xe3b560,4);
 box(653,464,158,158,0x78abaf,cream,4);
 for(int j=0;j<5;j++){
  b(658+j*30,470,2,149,ice);b(658,470+j*30,149,2,ice);
 }
 for(auto r:shopWalls){fill(r,ink);b(r.x+3,r.y+3,r.w-6,r.h-6,0xc19565);}
 for(int x:{486,735}){
  int y=x==486?655:708;int w=x==486?91:62;
  box(x,y,w,34,0x598492);b(x+4,y+4,w-9,4,ice);
  if(!empty)for(int j=12;j<w-6;j+=17){disk(x+j,y+18,6,gold);disk(x+j,y+18,3,deep);}
 }
 for(int k=0;k<3;k++)box(488,516+k*31,23,25,0x954d52,gold);
 box(493,469,121,25,deep,gold);txt("APPRAISALS",553,481,1,cream);
 box(696,469,54,38,cream);disk(723,488,12,white);disk(723,488,7,ice);
 box(775,480,28,28,cream);txt("+",789,494,3,medicine?red:road);
 txt("WC",680,607,2,ink);
 if(locked){fill(wcDoor,0x54304b);b(708,631,67,4,gold);}
 else box(705,559,10,80,0xad774c);
 if(!goldsmith.covers(camera))banner("MERCER JEWELS",640,810,gold,2);
 else txt("EXIT",640,809,1,gold);
}
