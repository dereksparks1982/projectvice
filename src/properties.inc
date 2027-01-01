// Street-mode property deeds and the shared GPS icon catalogue.
enum MapCategory{MapAll,MapHomes,MapGarages,MapTaxi,MapRaces,MapServices,MapAircraft,MapFriends,MapCategoryCount};
static constexpr const char *mapCategories[]={"ALL","HOMES","GARAGES","TAXI","RACES","SERVICES","AIRCRAFT","FRIENDS"};
struct Property{string name;V p;int price=0;bool garage=false,owned=false;vector<StreetVehicle> cars;};
vector<Property> properties;
vector<V> taxiDepots;
static constexpr const char *townNames[]={"MANGROVE COVE","PEN CITY","CAYO VISTA"};
int taxiCompany=-1;
int propertyOffer=-1;
int mapCategory=MapAll,mapSelection=0,mapScroll=0;
string mapSearch;
bool mapTyping=false;
struct MapIcon{string name;V p;int category;bool street=false;};
// GPS view: wheel/key zoom, drag pan, and caches so a frame never rescans the world.
static constexpr double mapZooms[]={1,1.5,2,3,4,6,8};
int mapZoom=0,mapStamp=0;
V gpsPan,gpsPressAt,gpsPressPan;
bool gpsPressed=false,gpsDragged=false,mapIconsDirty=true;
vector<MapIcon> mapIconCache;
bool serviceSolid(V p,double radius=8)const{
 auto inside=[&](V at,double wide,double top,double bottom){
  return abs(p.x-at.x)<wide+radius&&p.y>at.y-top-radius&&p.y<at.y-bottom+radius;
 };
 for(auto &home:properties)if(inside(home.p,48,110,46))return true;
 for(V depot:taxiDepots)if(inside(depot,56,92,36))return true;
 return false;
}

// Dry ground with no building over the sign, doorway or driveway.
V clearLot(V around){
 for(int r=0;r<=960;r+=32)
  for(int i=0;i<16;i++){
   V p=dryGround(around+dir(i*PI/8)*double(r));
   bool clear=true;
   for(int x=-64;x<=96&&clear;x+=32)
    for(int y=-128;y<=32&&clear;y+=32)clear=!buildingEdits.count(terrainKey(p+V{double(x),double(y)}));
   if(clear)return p;
  }
 return dryGround(around);
}
V serviceSpot(V around){
 int n=nearestNode(around,3000);
 if(n<0)return clearLot(around);
 V heading;auto &node=nodes[n];lines[node.road].point(node.s,&heading);
 return clearLot(node.p+heading.left()*(roadWidth(lines[node.road].kind)*.5+96));
}
void placeProperties(){
 properties.clear();taxiDepots.clear();taxiCompany=-1;
 mapSearch.clear();mapTyping=false;mapCategory=MapAll;mapSelection=mapScroll=0;propertyOffer=-1;
 mapIconsDirty=true;mapZoom=0;gpsPan={};gpsPressed=false;
 if(!referenceCanvas())return;
 const V towns[]={{222,232},{725,302},{481,711}};
 for(int i=0;i<3;i++){
  V p=imageSpot(towns[i].x,towns[i].y);
  taxiDepots.push_back(serviceSpot(p+V{512,0}));
  properties.push_back({string(townNames[i])+" HOUSE",serviceSpot(p+V{-512,128}),1000+i*1500});
  properties.push_back({string(townNames[i])+" SAFEHOUSE",serviceSpot(p+V{0,-640}),2000+i*2000});
  properties.push_back({string(townNames[i])+" GARAGE",serviceSpot(p+V{640,640}),750+i*750,true});
 }
}
int nearbyProperty()const{
 int found=-1;double nearest=110;
 for(int i=0;i<int(properties.size());i++){
  double distance=(properties[i].p-s.h[s.active].p).len();
  if(distance<nearest){found=i;nearest=distance;}
 }
 return found;
}
bool propertyInteract(){
 int i=nearbyProperty();if(i<0)return false;
 auto &home=properties[i];
 if((chapter>=Chase&&chapter<=HeadHome)||streetStars||!cops.empty()||feud){
  note("LOSE YOUR PURSUERS BEFORE USING PROPERTY");return true;
 }
 if(!home.owned){
  propertyOffer=i;view=15;mouse.held=false;return true;
 }
 if(home.garage){
  if(mounted>=0){
   auto &car=parking[mounted];
   if(abs(car.speed)>12){note("STOP BEFORE STORING A VEHICLE");return true;}
   if(car.police||car.cab||car.associate||car.type==Helipad||car.type==ParkedHelicopter||car.type==ParkedPlane){note("STORE YOUR OWN ROAD VEHICLE");return true;}
   if(home.cars.size()>=2){note("GARAGE FULL / TWO VEHICLES");return true;}
   home.cars.push_back(car);home.cars.back().mine=true;home.cars.back().speed=home.cars.back().lateral=0;
   removeVehicle(mounted);me().p=home.p;note("VEHICLE STORED / PROTECTED FROM TOWING",5);
  }else{
   if(home.cars.empty()){note("GARAGE EMPTY / DRIVE HERE AND PRESS E");return true;}
   auto car=home.cars.back();car.p=home.p+V{64,0};
   if(!openAt(car.p,14)||carBlocks(car.p,car.p,car.angle,nullptr)||
      any_of(parking.begin(),parking.end(),[&](const StreetVehicle &v){return carsTouch(car.p,car.angle,v.p,v.angle);})){
    note("GARAGE EXIT BLOCKED");return true;
   }
   home.cars.pop_back();parking.push_back(move(car));note("VEHICLE READY / F TO DRIVE",5);
  }
  autosave();return true;
 }
 if(mounted>=0){note("PARK AND GET OUT TO REST");return true;}
 health=100;view=1;menuPage=menuRow=0;
 note(home.name+" / REST AND SAVE / K FOR WEAPON LOCKER",5);autosave();return true;
}
void propertyOfferKey(int key){
 if(key==27||key=='n'){view=0;propertyOffer=-1;return;}
 if(key!=13&&key!='y')return;
 if(propertyOffer<0||propertyOffer>=int(properties.size())){view=0;return;}
 auto &home=properties[propertyOffer];
 if(home.owned){view=0;propertyOffer=-1;return;}
 if(me().money<home.price){note("NOT ENOUGH CASH / $"+to_string(home.price),5);return;}
 me().money-=home.price;home.owned=true;view=0;propertyOffer=-1;mapIconsDirty=true;
 note("DEED PURCHASED / "+home.name+" / E TO USE",5);autosave();
}
bool propertyLocker(){
 int i=nearbyProperty();if(i<0)return false;
 if(!properties[i].owned||properties[i].garage||mounted>=0||streetStars||feud||
    (chapter>=Chase&&chapter<=HeadHome)){note("OWN A HOME AND LOSE YOUR PURSUERS FIRST");return true;}
 openStorage(2,1000000000+i);return true;
}
bool taxiDepotInteract(){
 int depot=-1;
 for(int i=0;i<int(taxiDepots.size());i++)if((taxiDepots[i]-me().p).len()<110)depot=i;
 if(depot<0)return false;
 if(streetStars||(chapter>=Chase&&chapter<=HeadHome)){note("DISPATCH / COME BACK WITHOUT THE HEAT");return true;}
 taxiCompany=depot;
 note(string(townNames[depot])+" TAXI / ASSOCIATE: KEEP EVERY FARE. BORROW A STREET CAR, Y TO WORK. WE RECOVER IT.",9);
 autosave();return true;
}
static string mapUpper(string text){
 for(char &c:text)if(c>='a'&&c<='z')c-=32;
 return text;
}
vector<MapIcon> mapIcons(){
 vector<MapIcon> icons;
 if(referenceCanvas())icons.push_back({"RAY'S SAFE HOUSE",coveAt,MapHomes});
 for(auto &home:properties)icons.push_back({home.name+(home.owned?" / OWNED":" / $"+to_string(home.price)),home.p,home.garage?MapGarages:MapHomes});
 for(int i=0;i<int(taxiDepots.size());i++)icons.push_back({string(townNames[i])+" TAXI",taxiDepots[i],MapTaxi});
 if(referenceCanvas()){
  icons.push_back({"STOCK EXCHANGE",exchangeAt,MapServices});
  for(int i=0;i<FriendCount;i++)if(friendStage[i]!=Betrayed)
   icons.push_back({string(friendNames[i])+(friendStage[i]==Friend?" / FRIEND":""),friendAt[i],MapFriends});
 }
 for(int t=0;t<trackCount;t++)if(trackReady(t))icons.push_back({raceTracks[t].name,trackStart(t),MapRaces});
 if(referenceCanvas())for(const auto &site:airportSites){
  V pad=imageSpot(site.helipad.x,site.helipad.y);
  if(any_of(world.objects.begin(),world.objects.end(),[&](const Prop &a){
   return a.type==Helipad&&(a.p-pad).len()<600;
  }))icons.push_back({site.name,pad,MapAircraft});
 }
 for(int i=0;i<int(yards.size());i++)icons.push_back({yardNames[i],yards[i],MapServices});
 for(V p:medicalCenters)icons.push_back({"HOSPITAL / MORGUE",p,MapServices});
 for(auto &v:parking)if(v.type==Helipad||v.type==ParkedHelicopter||v.type==ParkedPlane)
  icons.push_back({v.type==ParkedPlane?"SMALL PLANE":"HELICOPTER",v.p,MapAircraft});
 for(auto &a:world.objects)if(a.type==PhoneBooth||a.type==GunStore||a.type==Gunsmith||a.type==FuelPoint)
  if(none_of(icons.begin(),icons.end(),[&](const MapIcon &icon){return icon.name==brushes[a.type]&&(icon.p-a.p).len()<128;}))
   icons.push_back({brushes[a.type],a.p,MapServices,true});
 return icons;
}
vector<MapIcon> filteredMapIcons(){
 if(mapIconsDirty){mapIconCache=mapIcons();mapIconsDirty=false;}
 auto icons=mapIconCache;string query=mapUpper(mapSearch);
 icons.erase(remove_if(icons.begin(),icons.end(),[&](const MapIcon &icon){
  return (mapCategory!=MapAll&&mapCategory!=icon.category)||mapUpper(icon.name).find(query)==string::npos;
 }),icons.end());
 return icons;
}
void mapChoose(const MapIcon &icon){
 if(planRoute(icon.p)){
  autopilot=false;gpsGoal=icon.p;view=0;mapTyping=false;note("GPS / "+icon.name,5);
 }
}
bool routeMapKey(int key){
 if(view!=3)return false;
 if(mapTyping){
  if(key==27||key==13){mapTyping=false;return true;}
  if(key==8){if(!mapSearch.empty())mapSearch.pop_back();}
  else if(key>=32&&key<=126&&mapSearch.size()<40)mapSearch+=char(key);
  mapSelection=mapScroll=0;return true;
 }
 if(key=='/'){mapTyping=true;return true;}
 if(key==9){mapCategory=(mapCategory+1)%MapCategoryCount;mapSelection=mapScroll=0;return true;}
 if(key=='c'){mapSearch.clear();mapSelection=mapScroll=0;return true;}
 if(key=='='||key=='+'||key==1073741911){mapZoomBy(1,{330,H*.5});return true;}
 if(key=='-'||key==1073741910){mapZoomBy(-1,{330,H*.5});return true;}
 if(key=='0'){mapZoom=0;gpsPan={};return true;}
 if(key=='w'||key=='a'||key=='s'||key=='d'){
  V corner;double scale;mapBounds(corner,scale);
  mapPanTo(gpsPan+V{key=='a'?-60.:key=='d'?60.:0.,key=='w'?-60.:key=='s'?60.:0.}*(1/scale));return true;
 }
 auto icons=filteredMapIcons();
 if(key==1073741906||key==1073741905){
  mapSelection=clamp(mapSelection+(key==1073741906?-1:1),0,max(0,int(icons.size())-1));
  mapScroll=clamp(mapScroll,mapSelection-13,mapSelection);mapScroll=max(0,mapScroll);return true;
 }
 if(key==13){if(!icons.empty())mapChoose(icons[min(mapSelection,int(icons.size())-1)]);else note("NO MATCHING MAP ICONS");return true;}
 return false;
}
// Street phones and shops only clutter the island view once zoomed or asked for.
bool mapShows(const MapIcon &icon)const{
 return !icon.street||mapZoom>=4||mapCategory==MapServices||!mapSearch.empty();
}
void mapPanTo(V pan){
 V low,high;mapExtent(low,high);V half=(high-low)*.5;
 gpsPan={clamp(pan.x,-half.x,half.x),clamp(pan.y,-half.y,half.y)};
}
void mapZoomBy(int step,V anchor){
 V corner;double before,after;mapBounds(corner,before);
 V world=corner+anchor*(1/before);
 mapZoom=clamp(mapZoom+step,0,int(size(mapZooms))-1);
 mapBounds(corner,after);
 mapPanTo(mapZoom?gpsPan+world-(corner+anchor*(1/after)):V{});
}
void mapPointerEvent(U type,int button,V at,int wheel){
 mouse.at=at;
 if(type==0x403){
  if(!wheel)return;
  if(at.x<680)mapZoomBy(wheel>0?1:-1,at);
  else routeMapKey(wheel>0?1073741906:1073741905);
 }else if(type==0x401&&button==1){
  if(at.x>=680){pickDestination(at);return;}
  gpsPressed=true;gpsDragged=false;gpsPressAt=at;gpsPressPan=gpsPan;
 }else if(type==0x400&&gpsPressed){
  if((at-gpsPressAt).len()>5)gpsDragged=true;
  if(gpsDragged){V corner;double scale;mapBounds(corner,scale);mapPanTo(gpsPressPan-(at-gpsPressAt)*(1/scale));}
 }else if(type==0x402&&button==1&&gpsPressed){
  gpsPressed=false;
  if(!gpsDragged)pickDestination(at);
 }
}
bool routeMapClick(V screen){
 if(screen.x<680){
  V corner;double scale;mapBounds(corner,scale);
  auto icons=filteredMapIcons();int nearest=-1;double distance=12;
  for(int i=0;i<int(icons.size());i++){
   if(!mapShows(icons[i]))continue;
   double d=((icons[i].p-corner)*scale-screen).len();
   if(d<distance){nearest=i;distance=d;}
  }
  if(nearest>=0){mapChoose(icons[nearest]);return true;}
  return false;
 }
 if(screen.y<42){mapTyping=true;return true;}
 if(screen.y<72){mapCategory=(mapCategory+1)%MapCategoryCount;mapSelection=mapScroll=0;return true;}
 auto icons=filteredMapIcons();int row=int((screen.y-82)/29)+mapScroll;
 if(screen.y>=82&&row>=0&&row<int(icons.size()))mapChoose(icons[row]);
 return true;
}
