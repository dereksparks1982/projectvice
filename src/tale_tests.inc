 {
  auto begin=[&](){g.init();g.view=5;action(g,13);g.ttl=0;};
  begin();
  check(g.s.tale.step==TaleStore&&g.belt().weapon==Snub&&!g.owned(Pistol)&&!g.owned(Baton),"story starts with a street pistol");
  check(openAt(g.me().p)&&openAt(g.other().p)&&openAt(guardPost)&&openAt(clerkPost)&&openAt(hideout),"story marks are walkable");
  check(g.s.tale.car>=0&&openAt(g.s.cars[g.s.tale.car].p,14),"a getaway car is parked");
  action(g,9);check(g.s.active==0,"no swap before Kit is free");
  g.me().p=guardPost-V{40,0};action(g,'f');
  check(g.s.tale.step==TaleDrive&&g.s.tale.style[Passive]==3,"talking the guard down is passive");
  run(3);check((g.other().p-g.me().p).len()<70,"Kit follows on foot");
  g.gpsTick(3);check(g.route.size()>2,"road route to the gas station");

  begin();g.s.fight.people[StoreGuard].p=guardPost;g.witness(StoreGuard,200,0);run(.1);
  check(g.s.tale.step==TaleDrive&&(g.s.tale.facts&GuardDown)&&g.s.tale.style[Psycho]==2,"killing the guard is remembered");

  begin();g.me().p=guardPost-V{40,0};action(g,'f');
  g.me().p=stations[TaleStation].till();g.other().p=g.me().p+V{30,0};g.camera=g.me().p;
  run(.2);action(g,'f');check(g.trip().rob==TaleStation,"first holdup");
  run(2);check(g.s.tale.step==TaleRun&&g.file().stars==3,"a passing cruiser starts the shootout");
  g.gpsTick(3);check(g.route.size()>8,"road route to the Everglades");
  int before=0;for(auto &u:g.s.county.unit)if(u.who==0)before+=u.hp;
  run(3);int after=0;for(auto &u:g.s.county.unit)if(u.who==0)after+=u.hp;
  check(after<before,"Kit shoots back");

  begin();g.me().p=guardPost-V{40,0};action(g,'f');g.s.tale.step=TaleRun;
  g.me().p=g.s.cars[g.s.tale.car].p;action(g,'e');run(1.5);
  check(g.me().car==g.s.tale.car&&g.s.tale.riding&&g.other().p.x==g.me().p.x,"Kit rides along");
  action(g,9);check(g.s.active==0&&g.shotgun(),"Tab swaps seats");
  V start=g.me().p;run(6);check((g.me().p-start).len()>200,"Kit drives the route");
  action(g,9);check(!g.shotgun(),"Tab takes the wheel back");
  action(g,'i');check(g.s.tale.holdFire,"Kit can hold fire");
  g.closed(0);g.car().p=g.me().p=gladesMark;g.car().v=0;run(.1);
  check(g.s.tale.step==TaleDitch,"reaching the glades");
  action(g,'e');g.me().p=hideout;run(.1);check(g.s.tale.step==TaleLieLow,"car ditched");
  action(g,'f');check(g.s.tale.step==TaleDone&&g.view==13,"lie low and plan");
  action(g,13);action(g,9);check(g.s.active==1,"both playable afterwards");

  begin();auto &cop=g.s.county.unit[0];cop={};cop.car=g.me().p+V{40,0};cop.walking=true;cop.feet=cop.car+V{200,0};
  action(g,'e');check(g.me().car>=0&&g.car().type==2&&(g.s.tale.facts&CruiserTaken),"take an empty cruiser");

  begin();g.s.tale.style[Passive]=PerkAt;check(g.priceOf(SMG)<35+int(gear[SMG].group)*28+(SMG%4)*5,"passive discount");

  string file="/tmp/projectvice-tale-test.pv";
  begin();g.credit(Mid,4);check(save(g,file),"save story");
  Game copy;copy.init();check(loadSave(copy,file)&&copy.s.tale.step==TaleStore&&copy.s.tale.style[Mid]==4,"reload story");
  g.init();
  {
   constexpr size_t plain=sizeof(State)-sizeof(Tale);
   ofstream old(file,ios::binary|ios::trunc);U size=plain,hash=fingerprint(g.s,plain);
   old.write("PEN7711",8);old.write((const char*)&size,sizeof size);old.write((const char*)&hash,sizeof hash);old.write((const char*)&g.s,plain);
  }
  check(loadSave(copy,file)&&copy.s.tale.step==TaleOff,"saves from before the story still load");
  remove(file.c_str());

  g.init();g.view=3;g.mapScale=0;
  Event e{};auto map=[&](unsigned type,int x,int y){e.type=type;e.scan=1;e.key=x;memcpy(e.tail,&y,4);pointerEvent(g,e);};
  map(0x401,300,260);map(0x400,340,260);map(0x402,340,260);
  check(g.view==3&&g.mapScale==1&&!g.trip().pin.x,"dragging moves the map without pinning");
  map(0x401,300,260);map(0x402,300,260);check(!g.view&&g.trip().pin.x,"a click still drops a pin");
 }
