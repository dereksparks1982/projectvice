// Included inside Game. Friends, the one stock market and the phone that reaches it.
enum FriendId{Duke,Rosa,Lou,FriendCount};
// A friendship never decays or resets. Only a betrayal ends it, for good.
enum FriendStage{Stranger,Asked,Friend,Betrayed};
static constexpr const char *friendNames[]={"DUKE","ROSA","LOU"};
static constexpr U friendShirts[]={0x8a5a2b,0xd94f8c,0x2f6fb5};
V friendAt[FriendCount],exchangeAt;
int friendStage[FriendCount]{};

enum PhoneKind{NoPhone,BoughtPhone,StolenPhone,GiftPhone};
int phoneKind=NoPhone;
double phoneDies=0;
static constexpr int phonePrice=3000;

static constexpr int stockCount=6,stockLot=10;
static constexpr const char *stockNames[]={"GLADES SUGAR","PEN PETROLEUM","CAYO SHIPPING","COUNTY BELL","KESTREL AIR","MANGROVE MOTORS"};
static constexpr int stockBase[]={24,61,38,90,17,45};
static constexpr double marketSeconds=120;
int stockPrice[stockCount]{},stockLast[stockCount]{},shares[stockCount]{};
long long marketTick=0;
int stockRow=0;

void placeSocial(){
 for(int i=0;i<FriendCount;i++)friendStage[i]=Stranger;
 for(int i=0;i<stockCount;i++){stockPrice[i]=stockLast[i]=stockBase[i];shares[i]=0;}
 phoneKind=NoPhone;phoneDies=0;marketTick=0;stockRow=0;
 if(!referenceCanvas())return;
 auto town=[&](double x,double y,V away){return serviceSpot(imageSpot(x,y)+away);};
 friendAt[Duke]=town(222,232,{1152,-512});
 friendAt[Rosa]=town(725,302,{-1024,-512});
 friendAt[Lou]=town(481,711,{-1024,320});
 exchangeAt=town(725,302,{1152,-640});
}
int nearbyFriend()const{
 if(!referenceCanvas())return -1;
 for(int i=0;i<FriendCount;i++)
  if(friendStage[i]!=Betrayed&&(friendAt[i]-s.h[s.active].p).len()<90)return i;
 return -1;
}
bool nearExchange()const{return referenceCanvas()&&(exchangeAt-s.h[s.active].p).len()<110;}
void befriend(int i,const string &line){
 friendStage[i]=Friend;mapIconsDirty=true;
 note(string(friendNames[i])+" / "+line,9);autosave();
}
void betray(int i){
 if(friendStage[i]==Betrayed)return;
 bool cut=i==Rosa&&phoneKind==GiftPhone;
 friendStage[i]=Betrayed;mapIconsDirty=true;
 if(cut)phoneKind=NoPhone;
 note(string("YOU BETRAYED ")+friendNames[i]+(cut?" / SHE CUT OFF YOUR PHONE":" / THAT IS FOR GOOD"),6);
}
void givePhone(int kind){
 phoneKind=kind;
 // A lifted phone works for some weeks before its owner's bill lapses.
 phoneDies=kind==StolenPhone?worldClock+(14+int(cityRoll()*46))*24*gameHourSeconds:0;
}
bool friendWantsCar()const{
 if(mounted<0)return false;
 auto &v=parking[mounted];
 return v.hp>0&&!v.police&&!v.barricade&&(v.type==ParkedCar||v.type==ParkedMotor||v.type==ParkedPickup||
   v.type==ParkedVan||v.type==SwampBuggy);
}
// Duke keeps whatever is driven onto his lot.
void handOverCar(){
 parking.erase(parking.begin()+mounted);mounted=-1;
}
bool friendInteract(){
 int i=nearbyFriend();if(i<0)return false;
 if(streetStars||!cops.empty()||(chapter>=Chase&&chapter<=HeadHome)){note(string(friendNames[i])+" / NOT WITH THE LAW ON YOU");return true;}
 if(i==Lou&&friendStage[Rosa]==Asked){
  befriend(Rosa,"LOU SAYS IT ARRIVED. I OWE YOU.");
  if(!phoneKind){givePhone(GiftPhone);note("ROSA / FRIENDS NOW. I PAID FOR A PHONE. PRESS P.",9);autosave();}
  return true;
 }
 if(i==Duke){
  if(friendStage[i]==Stranger){friendStage[i]=Asked;note("DUKE / BRING ME A SET OF WHEELS, THEN PRESS E",8);return true;}
  if(!friendWantsCar()){
   note(friendStage[i]==Friend?"DUKE / DRIVE ONE IN AND I WILL PAY FOR IT":"DUKE / I SAID WHEELS",6);return true;
  }
  if(!parking[mounted].cargo.empty()){note("DUKE / EMPTY THE TRUNK FIRST");return true;}
  if(parking[mounted].associate||parking[mounted].cab){note("DUKE / NOT A COMPANY CAR");return true;}
  int pay=100+40*max(0,parking[mounted].hp);
  handOverCar();
  if(friendStage[i]==Asked)befriend(i,"NOW WE ARE FRIENDS. I BUY ANY CAR YOU BRING.");
  else{me().money+=pay;note("DUKE / SCRAPPED / +$"+to_string(pay),5);autosave();}
  return true;
 }
 if(mounted>=0){note("F TO EXIT FIRST");return true;}
 if(i==Rosa){
  if(friendStage[i]==Stranger){friendStage[i]=Asked;note("ROSA / TAKE THIS ENVELOPE TO LOU IN CAYO VISTA",9);autosave();}
  else if(friendStage[i]==Asked)note("ROSA / LOU IS STILL WAITING");
  else if(!phoneKind){givePhone(GiftPhone);note("ROSA / HERE IS A PHONE. I PAID FOR IT.",7);autosave();}
  else note("ROSA / GOOD TO SEE YOU");
 }else{
  if(friendStage[i]==Stranger){friendStage[i]=Asked;note("LOU / WIN A MUD EVENT AT THE GLADES, THEN WE TALK",9);autosave();}
  else note(friendStage[i]==Friend?"LOU / YOUR ENTRIES ARE HALF PRICE":"LOU / NO MUD WIN YET",5);
 }
 return true;
}
void mudWon(){
 if(friendStage[Lou]==Asked)befriend(Lou,"SAW THAT MUD RUN. HALF PRICE ENTRIES FOR YOU.");
}
// Prices walk once per tick and lean gently back toward each company's usual value.
void marketUpdate(){
 long long now=(long long)(worldClock/marketSeconds);
 if(now-marketTick>500)marketTick=now-500;
 while(marketTick<now){
  marketTick++;
  for(int i=0;i<stockCount;i++){
   uint64_t h=(uint64_t(marketTick)*31+i+s.seed)*0x9e3779b97f4a7c15ull;h^=h>>29;h*=0xbf58476d1ce4e5b9ull;h^=h>>32;
   int swing=int(h%13)-6;
   int step=int(llround(stockPrice[i]*swing/100.));
   if(!step)step=swing>0?1:swing<0?-1:0;
   stockLast[i]=stockPrice[i];
   stockPrice[i]=clamp(stockPrice[i]+step+(stockBase[i]-stockPrice[i])/20,2,999);
  }
 }
}
void phoneTick(){
 if(phoneKind==StolenPhone&&worldClock>=phoneDies){
  phoneKind=NoPhone;if(view==16&&!nearExchange())view=0;
  note("THE STOLEN PHONE HAS BEEN CUT OFF",7);
 }
}
void openMarket(){
 marketUpdate();view=16;mouse.held=false;
}
bool exchangeInteract(){
 if(!nearExchange()||mounted>=0)return false;
 if(streetStars||!cops.empty()){note("EXCHANGE / COME BACK WITHOUT THE HEAT");return true;}
 openMarket();return true;
}
void callExchange(){
 if(!cityLive||!referenceCanvas())return;
 if(!phoneKind){note("NO PHONE / VISIT THE EXCHANGE IN PEN CITY",5);return;}
 if(streetStars||!cops.empty()||(chapter>=Chase&&chapter<=HeadHome)){note("NOT WHILE THEY ARE AFTER YOU");return;}
 openMarket();
}
void marketKey(int key){
 if(key==27||key=='e'||key=='p'){view=0;return;}
 if(key==1073741906||key=='w')stockRow=(stockRow+stockCount-1)%stockCount;
 if(key==1073741905||key=='s')stockRow=(stockRow+1)%stockCount;
 int cost=stockPrice[stockRow]*stockLot;
 if(key=='b'){
  if(me().money<cost){note("NOT ENOUGH CASH");return;}
  if(shares[stockRow]>=100000){note("THAT IS ALL THE STOCK THERE IS");return;}
  me().money-=cost;shares[stockRow]+=stockLot;autosave();
 }
 if(key=='v'){
  if(shares[stockRow]<stockLot){note("YOU OWN NONE OF THAT");return;}
  me().money+=cost;shares[stockRow]-=stockLot;autosave();
 }
 if(key=='o'&&nearExchange()){
  if(phoneKind==BoughtPhone){note("YOU ALREADY HAVE A PHONE");return;}
  if(me().money<phonePrice){note("A PHONE IS $"+to_string(phonePrice));return;}
  me().money-=phonePrice;givePhone(BoughtPhone);note("PHONE BOUGHT / PRESS P ANYWHERE TO TRADE",6);autosave();
 }
}
void writeSocial(std::ostream &out)const{
 out<<phoneKind<<' '<<phoneDies<<' '<<marketTick;
 for(int i=0;i<stockCount;i++)out<<' '<<stockPrice[i]<<' '<<stockLast[i]<<' '<<shares[i];
 for(int stage:friendStage)out<<' '<<stage;
 out<<'\n';
}
