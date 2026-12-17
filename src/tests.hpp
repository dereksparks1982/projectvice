int tests(bool images){
 Game g;g.init();
 if(images){
  capture(g,"start");g.s.time=1.2;g.update({},step);capture(g,"alley");
  for(int i=1;i<=4;i++){g.view=i;capture(g,"screen"+to_string(i));}
  g.view=0;g.switchTo();capture(g,"kit");g.camera={3210,960};g.s.time=235;capture(g,"bridge");
  g.camera={4050,960};capture(g,"pearl");
  return 0;
 }
 int count=0,failed=0;
 auto check=[&](bool ok,string t){count++;if(!ok){cout<<"FAIL: "<<t<<endl;failed++;}};
 auto run=[&](double seconds,Controls c={}){for(int i=0;i<round(seconds*60);i++)g.update(c,step);};
 check(g.s.count>20&&g.s.count<=64,"vehicle capacity");
 check(keys.size()==size(chars),"font");
 for(int i=0;i<g.s.count;i++)check(g.space(g.s.cars[i].p,i,g.s.cars[i].a),"valid parked vehicle "+to_string(i));
 check(g.walk(g.me().p)&&g.walk(g.other().p),"spawn on pavement");
 check(!openAt({1280,730})&&!land({3400,820}),"walls and shoreline");
 check(openAt({3150,960})&&openAt({5230,960}),"both bridges");
 check(g.nearest()==0,"start by own car");
 run(1.5);check(g.s.tow==1,"encounter begins");action(g,'e');check(g.me().car==0,"enter");
 action(g,'g');check(g.s.tow==2&&g.s.rider==0,"take passenger");
 run(5,{0,-1});cout<<"First drive: "<<g.me().p.x<<" / "<<g.me().p.y<<endl;
 check(g.s.tow==4&&g.me().money==320,"follow tow truck for reward");
 action(g,'e');check(g.me().car==0,"no exit while driving");
 run(1,{0,0,true});action(g,'e');check(g.me().car==-1,"brake and exit");
 V ray=g.me().p;action(g,9);check(g.s.active==1&&g.me().money==465&&g.other().p.x==ray.x,"switch identities");
 check(g.nearest()==1,"second vehicle");
 run(47);check(g.other().money==320,"no wages for stranded driver on bridge approach");action(g,9);
 check(g.me().money!=g.other().money,"separate wallets");
 g.init();run(28);check(g.other().money>=487&&g.other().p.x<6360,"Kit completes a shift while Ray is active");check(g.s.tow==3,"unattended resolution");
 action(g,'p');run(1);check(g.view==2&&g.s.time<28.1,"phone pauses");
 action(g,'1');check(g.me().job==0,"delivery issued");g.me().p=targets[0];run(.2);check(g.me().money==380&&g.me().job<0,"delivery pays once");
 g.me().p=targets[g.s.fare];action(g,'g');check(g.s.guest<0,"fare needs car");
 g.me().car=0;g.car().p=g.me().p;action(g,'g');check(g.s.guest==0,"pick up fare");
 if(g.destination()>=0){g.car().p=targets[g.destination()];run(.2);}
 check(g.s.guest==-1&&g.me().money==475,"fare pays");
 g.init();g.me().p=lanes;
 for(int i=1;i<=3;i++){action(g,'g');check(g.view==4,"bowling starts");run(.6);action(g,' ');check(g.me().outings==i,"one outing");action(g,' ');check(!g.view,"return from lane");}
 action(g,'p');action(g,'2');check(g.me().p.x>6000,"friend favor");
 g.init();g.me().p=g.s.cars[2].p;action(g,'e');check(g.me().heat>0,"theft creates pursuit");
 run(27);check(g.me().heat==0,"police resolve");
 g.init();g.me().p=g.booth();run(7);action(g,'g');check(g.s.mystery==1,"payphone");g.me().p={1458,1134};action(g,'g');check(g.s.mystery==2&&g.me().money==420,"hidden envelope");
 g.init();action(g,9);run(28);
 check(g.other().money>240,"Ray completes a shift while Kit is active");
 g.init();action(g,'e');run(1,{1,-1});check(g.car().a!=0,"steer");
 g.init();run(2);action(g,'e');action(g,'g');action(g,9);
 auto tmp=fs::temp_directory_path()/("pv-"+to_string(steady_clock::now().time_since_epoch().count()));
 auto file=(tmp/"test.pv").string();check(save(g,file),"save game");
 Game copy;copy.init();check(loadSave(copy,file)&&copy.s.active==1&&copy.s.rider==0&&copy.s.tow==2,"reload with actor roles intact");
 ofstream(file,ios::binary|ios::trunc)<<"bad";check(!loadSave(copy,file),"reject damage");fs::remove(file);fs::remove(tmp);
 g.init();run(1.5);g.enter();g.job();run(30,{0,-1});cout<<"Long drive: "<<g.me().p.x<<" / "<<g.me().p.y<<endl;
 check(g.me().p.x>5900,"cross to port by road");check(g.me().job==-1&&g.me().money==380,"delivery at actual curb");
 g.init();unsigned r=44;
 for(int j=0;j<300;j++){
  r=r*1664525+1013904223;
  if(j%19==0)action(g,9);
  if(j%23==0)action(g,'e');
  run(.38,{int(r%3)-1,int((r>>6)%3)-1,(r%5)==0});
  for(auto &h:g.s.h)check(openAt(h.p,6),"no escape from playable map");
 }
 cout<<count-failed<<" / "<<count<<" checks passed"<<endl;return failed?1:0;
}
