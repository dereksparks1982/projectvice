// Included inside Game. A stored weapon is a physical item, not an unlock.
int gunFinish[Arms]{},gunPart[Arms]{};
unordered_map<int,vector<StoredWeapon>> weaponLockers;
int storageMode=0,storageVehicle=-1,storageLocker=0,storageRow=0;
static constexpr int shopWeapons[]={Pistol,Pump,SMG,Hunting,Grenade};
static constexpr int shopPrices[]={150,250,400,300,75};
static void writeStored(ostream &out,const vector<StoredWeapon> &items){
 out<<items.size()<<'\n';
 for(auto &item:items)out<<item.weapon<<' '<<item.rounds<<' '<<item.reserve<<' '<<item.finish<<' '<<item.part<<'\n';
}
static bool readStored(istream &in,vector<StoredWeapon> &items){
 size_t n=0;if(!(in>>n)||n>128)return false;
 for(size_t i=0;i<n;i++){
  StoredWeapon item{};
  if(!(in>>item.weapon>>item.rounds>>item.reserve>>item.finish>>item.part)||item.weapon<=Fists||item.weapon>=Arms||
    item.rounds<0||item.rounds>gear[item.weapon].mag||item.reserve<0||item.finish<0||item.finish>3||item.part<0||item.part>2)return false;
  items.push_back(item);
 }
 return true;
}

StoredWeapon carriedWeapon(int weapon){
 return {weapon,belt().rounds[weapon],belt().reserve[weapon],gunFinish[weapon],gunPart[weapon]};
}
bool loadoutRoom(int weapon){
 if(bag().carried&bit(weapon))return true;
 if(gear[weapon].group==Thrown||gear[weapon].group==Charges)return true;
 int total=0,firearms=0,melee=0;
 for(int i:carriedWeapons())if(i!=Fists){
  if(gear[i].group!=Thrown&&gear[i].group!=Charges)total++;
  firearms+=gear[i].group>=Pistols&&gear[i].group<=Heavy;melee+=gear[i].group==Blades;
 }
 bool gun=gear[weapon].group>=Pistols&&gear[weapon].group<=Heavy;
 if(total<3&&(!gun||firearms<2)&&(gear[weapon].group!=Blades||melee<1))return true;
 note("LOADOUT FULL / "+gunName(weapon)+" / DROP OR STORE ONE FIRST",4);return false;
}
bool acceptWeapon(const StoredWeapon &item){
 int weapon=item.weapon;
 if(!loadoutRoom(weapon))return false;
 if((bag().carried&bit(weapon))&&(gunFinish[weapon]!=item.finish||gunPart[weapon]!=item.part)){
  note("STORE OR DROP YOUR OTHER VARIANT FIRST",4);return false;
 }
 if(!(bag().carried&bit(weapon)))belt().rounds[weapon]=belt().reserve[weapon]=0;
 int ammo=belt().rounds[weapon]+item.rounds;
 belt().rounds[weapon]=min(ammo,gear[weapon].mag);
 belt().reserve[weapon]+=ammo-belt().rounds[weapon]+item.reserve;
 bag().owned|=bit(weapon);bag().carried|=bit(weapon);belt().weapon=weapon;
 gunFinish[weapon]=item.finish;gunPart[weapon]=item.part;return true;
}
void removeCarriedWeapon(int weapon){
 bag().carried&=~bit(weapon);belt().rounds[weapon]=belt().reserve[weapon]=0;
 gunFinish[weapon]=gunPart[weapon]=0;if(belt().weapon==weapon)belt().weapon=Fists;
}
vector<StoredWeapon>& storageItems(){
 if(storageMode==1)return parking[storageVehicle].cargo;
 return weaponLockers[storageLocker];
}
void openStorage(int mode,int key=0){
 storageMode=mode;storageRow=0;storageLocker=key;view=7;mouse.held=false;
}
bool storageInteract(){
 if(mounted>=0)return false;
 for(int key:booths)if((cellCenter(key)-me().p).len()<48)return false;
 int business=-1;double nearest=90;
 for(auto &[key,type]:buildingTypes)if(type==GunStore||type==Gunsmith){
  double distance=(cellCenter(key)-me().p).len();
  if(distance<nearest){nearest=distance;business=key;}
 }
 if(business>=0){
  int type=buildingTypes.at(business),anchor=business;
  vector<int> cells{business};unordered_set<int> seen{business};
  for(size_t i=0;i<cells.size();i++)for(V d:directions){
   int next=terrainKey(cellCenter(cells[i])+d*32);
   auto it=buildingTypes.find(next);
   if(it!=buildingTypes.end()&&it->second==type&&seen.insert(next).second){cells.push_back(next);anchor=min(anchor,next);}
  }
  openStorage(type==Gunsmith?4:3,anchor);return true;
 }
 for(size_t i=0;i<parking.size();i++)if(!parking[i].cab&&parking[i].type!=ParkedCycle&&(parking[i].p-me().p).len()<80){
  storageVehicle=int(i);openStorage(1);return true;
 }
 return false;
}
vector<string> storageRows(){
 vector<string> rows;
 for(int weapon:carriedWeapons())if(weapon!=Fists)rows.push_back("STORE / "+gunName(weapon,gunFinish[weapon],gunPart[weapon]));
 for(auto &item:storageItems())rows.push_back("TAKE / "+gunName(item.weapon,item.finish,item.part));
 if(storageMode==3)for(size_t i=0;i<size(shopWeapons);i++)rows.push_back("BUY / "+gunName(shopWeapons[i])+" / $"+to_string(shopPrices[i]));
 if(storageMode==4){
  rows.push_back("BLUE STEEL / $125");rows.push_back("NICKEL FINISH / $150");rows.push_back("PARKERIZED / $100");
  rows.push_back("MATCH BARREL / $200");rows.push_back("TUNED TRIGGER / $175");
 }
 rows.push_back("BACK");return rows;
}
bool storeWeapon(int weapon){
 if(weapon==Fists||!(bag().carried&bit(weapon)))return false;
 auto &items=storageItems();
 if(items.size()>=128){note("STORAGE IS FULL");return false;}
 items.push_back(carriedWeapon(weapon));removeCarriedWeapon(weapon);
 note("WEAPON STORED / IT STAYS HERE",4);return true;
}
bool takeStoredWeapon(size_t index){
 auto &items=storageItems();
 if(index>=items.size())return false;
 if(!acceptWeapon(items[index]))return false;
 string name=gunName(items[index].weapon,items[index].finish,items[index].part);
 items.erase(items.begin()+index);note("TAKEN / "+name);return true;
}
bool commissionGun(int option){
 if(option<0||option>=5){note("UNKNOWN GUNSMITH WORK");return false;}
 int weapon=belt().weapon;
 if(weapon==Fists||gear[weapon].group<Pistols||gear[weapon].group>Heavy){note("EQUIP A FIREARM FIRST");return false;}
 static constexpr int prices[]={125,150,100,200,175};
 int finish=option<3?option+1:gunFinish[weapon],part=option>=3?option-2:gunPart[weapon];
 if(finish==gunFinish[weapon]&&part==gunPart[weapon]){note("THAT WORK IS ALREADY DONE");return false;}
 if(me().money<prices[option]){note("NOT ENOUGH CASH");return false;}
 me().money-=prices[option];gunFinish[weapon]=finish;gunPart[weapon]=part;
 note("GUNSMITH / "+gunName(weapon,finish,part),5);return true;
}
void chooseStorage(){
 auto weapons=carriedWeapons();weapons.erase(remove(weapons.begin(),weapons.end(),Fists),weapons.end());
 int choice=storageRow;
 if(choice<int(weapons.size()))storeWeapon(weapons[choice]);
 else{
  choice-=int(weapons.size());int stored=int(storageItems().size());
  if(choice<stored)takeStoredWeapon(size_t(choice));
  else{
   choice-=stored;
   if(storageMode==3&&choice<int(size(shopWeapons))){
    int weapon=shopWeapons[choice],price=shopPrices[choice];
    if(me().money<price)note("NOT ENOUGH CASH");
    else if(acceptWeapon({weapon,gear[weapon].mag,gear[weapon].mag*2})){me().money-=price;note("BOUGHT / "+gunName(weapon));}
   }else if(storageMode==4&&choice<5)commissionGun(choice);
   else{view=0;storageMode=0;return;}
  }
 }
 storageRow=min(storageRow,int(storageRows().size())-1);
 autosave();
}
int storageOffset(){return clamp(storageRow-4,0,max(0,int(storageRows().size())-9));}
static Rect storageButton(int row){return {170,136+row*32,620,28};}
void storageClick(V at){
 int offset=storageOffset(),count=min(9,int(storageRows().size())-offset);
 for(int i=0;i<count;i++)if(storageButton(i).covers(at)){storageRow=offset+i;chooseStorage();return;}
}
void storageKey(int key){
 int rows=int(storageRows().size());
 if(key==27){view=0;storageMode=0;}
 else if(key=='w'||key==1073741906)storageRow=(storageRow+rows-1)%rows;
 else if(key=='s'||key==1073741905)storageRow=(storageRow+1)%rows;
 else if(key==13||key=='e'||key==' ')chooseStorage();
}
