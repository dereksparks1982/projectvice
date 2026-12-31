// Road route to the current target. Roads are preferred; open ground is
// allowed so that trail heads and doorways stay reachable.
vector<V> route;
V routeGoal;
double routeAge=0;
static vector<V> findRoute(V from,V to){
 const Streets &g=grid();
 int a=g.closeNode(from,1),b=g.closeNode(to,1);
 if(a<0||b<0)return {};
 constexpr int N=Streets::N,nx=Streets::nx;
 vector<int> cost(N,INT_MAX),via(N,-1);
 using Item=pair<int,int>;
 priority_queue<Item,vector<Item>,greater<Item>> open;
 auto guess=[&](int i){return abs(i%nx-b%nx)+abs(i/nx-b/nx);};
 cost[a]=0;open.push({guess(a),a});
 while(!open.empty()){
  auto [f,n]=open.top();open.pop();
  if(n==b)break;
  if(f>cost[n]+guess(n))continue;
  for(int i:{n-1,n+1,n-nx,n+nx}){
   if(i<0||i>=N||abs(i%nx-n%nx)>1||!g.pass[i])continue;
   int c=cost[n]+(g.pass[i]==2?1:6);
   if(c<cost[i]){cost[i]=c;via[i]=n;open.push({c+guess(i),i});}
  }
 }
 if(a!=b&&via[b]<0)return {};
 vector<V> path{to};
 for(int i=b;i!=a;i=via[i])path.push_back(Streets::point(i));
 path.push_back(from);
 reverse(path.begin(),path.end());
 return path;
}
void gpsTick(double dt){
 V target=goal();
 if(!target.x||worldWiped||afloat()){route.clear();routeGoal={};return;}
 routeAge-=dt;
 // Start the line at the player and drop the points already behind.
 if(route.size()>2){
  size_t near=1;
  for(size_t i=2;i<min<size_t>(route.size(),12);i++)
   if((route[i]-me().p).len()<(route[near]-me().p).len())near=i;
  route.erase(route.begin()+1,route.begin()+near);
  while(route.size()>2&&(route[1]-me().p).len()<80)route.erase(route.begin()+1);
  route[0]=me().p;
 }
 bool moved=(target-routeGoal).len()>96;
 bool strayed=route.size()>1&&(route[1]-me().p).len()>220;
 if(routeAge>0&&!moved&&(!strayed||routeAge>1))return;
 route=findRoute(me().p,target);routeGoal=target;routeAge=2;
}
