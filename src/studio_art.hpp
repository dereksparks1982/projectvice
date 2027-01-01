#pragma once
void studioArt(const Prop &a){
 Stamp t(a.p,a.owner*PI/2);
 U c=finishes[a.price-1],dark=dim(c,155),light=mix(c,white,96);
 auto panel=[&](int x,int y,int w,int h,U color){
  t.r(x,y,w,h,ink);t.r(x+1,y+1,w-2,h-2,color);
  t.r(x+1,y+1,w-2,1,mix(color,white,95));t.r(x+1,y+h-2,w-2,1,dim(color,168));
 };
 switch(a.type){
 case PlankFloor:
  t.r(-16,-16,32,32,dark);
  for(int i=0;i<4;i++){
   t.r(-16,-16+8*i,32,7,i%2?c:dim(c,227));
   t.r(i%2?8:-9,-16+8*i,1,7,dark);
  }
  break;
 case TileFloor:
  t.r(-16,-16,32,32,dark);
  for(int y=-16;y<16;y+=8)for(int x=-16;x<16;x+=8)t.r(x,y,7,7,(x+y)%16?c:light);
  break;
 case CarpetFloor:
  t.r(-16,-16,32,32,c);
  for(int y=-16;y<16;y+=4)for(int x=-16;x<16;x+=4)t.r(x+(y%8?2:0),y,1,2,dark);
  break;
 case WallPanel:case WindowPanel:
  panel(-16,-6,32,12,c);t.r(-16,5,32,3,deep);
  if(a.type==WindowPanel){
   panel(-12,-5,24,9,ice);t.r(-1,-4,2,7,ink);t.r(4,-3,3,5,white);
  }
  break;
 case DoorFrame:case GateFrame:
  for(int x:{-16,11})panel(x,-6,5,12,c);
  t.r(-11,-4,3,a.type==DoorFrame?19:10,dark);
  if(a.type==GateFrame)t.r(8,-4,3,10,dark);
  else t.r(-8,10,2,2,gold);
  break;
 case FencePanel:
  t.r(-16,-2,32,5,dark);
  for(int x=-16;x<16;x+=4)t.r(x,-4,3,7,c);
  for(int x:{-16,10})panel(x,-5,6,10,light);
  break;
 case SofaSeat:case Armchair:case DiningChair:{
  int w=a.type==SofaSeat?15:a.type==Armchair?11:8;
  panel(-w,-10,w*2,20,dark);panel(-w,-11,w*2,7,c);
  if(a.type==SofaSeat)for(int x:{-11,0})panel(x,-4,11,13,c);
  else panel(-w+3,-4,2*w-6,13,c);
  if(a.type!=DiningChair)for(int x:{-w,w-4})t.r(x,-6,4,15,light);
  break;
 }
 case DiningTable:case WritingDesk:
  panel(-14,-10,28,21,c);t.r(-12,-7,24,1,light);t.r(-12,6,24,1,dark);
  if(a.type==WritingDesk){t.r(-9,-5,10,11,cream);t.r(-7,-3,6,1,blue);t.r(5,-5,4,5,ink);}
  else{panel(-5,-5,10,10,cream);t.r(-3,-3,6,6,0x488853);}
  break;
 case SingleBed:
  panel(-11,-15,22,30,dark);panel(-9,-13,18,9,cream);
  panel(-10,-5,20,18,c);t.r(-9,-4,18,4,light);break;
 case Bookshelf:
  panel(-15,-8,30,16,c);
  for(int i=0;i<8;i++)t.r(-12+i*3,-5,2,8+i%4,finishes[i]);
  break;
 case KitchenSink:case Bathtub:
  panel(-14,-10,28,20,c);panel(-11,-7,22,14,ice);
  t.r(-8,-4,14,2,white);t.r(-2,-10,4,8,road);t.r(6,2,3,3,deep);
  if(a.type==KitchenSink)t.r(-1,-3,2,10,cream);
  break;
 case Fridge:
  panel(-11,-13,22,26,c);t.r(-10,-4,20,2,dark);t.r(6,1,2,8,cream);break;
 case StoveTop:
  panel(-13,-13,26,26,c);
  for(int x:{-10,2})for(int y:{-10,1}){panel(x,y,8,8,ink);t.r(x+3,y+3,2,2,red);}
  t.r(-10,10,20,2,cream);break;
 case ToiletSeat:
  panel(-8,-6,16,19,c);panel(-5,-3,10,12,ice);panel(-10,-12,20,8,light);break;
 case Mailbox:case NewsBox:
  panel(-9,-8,18,17,c);t.r(-6,-4,12,3,ink);
  if(a.type==Mailbox)t.r(8,-11,4,8,red);else t.r(-6,1,12,5,cream);
  break;
 case TrashCan:case Dumpster:{
  int w=a.type==Dumpster?15:9;
  panel(-w,-10,2*w,20,c);
  for(int x=-w+3;x<w-2;x+=4)t.r(x,-7,2,14,dark);
  t.r(-5,-2,10,4,ink);t.r(-3,-1,6,2,light);break;
 }
 case Hydrant:case Bollard:
  if(a.type==Hydrant)panel(-11,-4,22,8,dark);
  panel(-6,-7,12,14,c);t.r(-4,-2,8,4,a.type==Hydrant?light:gold);break;
 case PhoneBooth:
  panel(-11,-12,22,24,c);panel(-8,-9,16,18,ice);t.r(-6,-7,12,14,deep);
  t.r(-10,-14,20,4,cream);t.r(-7,-13,14,2,blue);
  t.r(-4,-5,3,10,cream);t.r(-4,-5,6,3,cream);t.r(-4,2,6,3,cream);break;
 case BikeRack:
  panel(-15,-3,30,6,dark);for(int x=-12;x<14;x+=6)panel(x,-10,4,20,c);break;
 case Planter:
  panel(-13,-11,26,22,c);t.r(-10,-8,20,16,0x503b32);
  for(int i=-1;i<=1;i++){t.r(i*6-4,i*3-4,8,8,0x418751);t.r(i*6-2,i*3-2,4,4,i?pink:gold);}break;
 case StreetSign:case NeonSign:
  t.r(-2,-2,4,15,deep);panel(-15,-8,30,12,a.type==StreetSign?c:ink);
  if(a.type==NeonSign)for(int x=-11;x<=9;x+=5)t.r(x,-5,3,6,c);
  else{t.r(-10,-3,20,2,white);t.r(6,-5,2,6,white);}break;
 case BeachShade:
  for(int i=-14;i<=14;i++){
   int w=int(sqrt(196-i*i));t.r(-w,i,2*w+1,1,c);
   int stripe=min(w,abs(i));t.r(-stripe,i,2*stripe+1,1,cream);
  }
  t.r(-2,-2,4,4,dark);break;
 }
}
