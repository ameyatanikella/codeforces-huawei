struct Paths{
 int next[505],back[505],head[505],tail[505],width[505],start[505],finish[505],made=0,changes=0;
 struct Deal{double score;int a,b;};
 vector<Deal> list;
 double cost[505][505],initial[505];
 int pathLB[505],pathUB[505];
 void init(){
  for(int u=0;u<N;u++){
   initial[u]=0;
   for(int v=0;v<N;v++){
    double x=max(0LL,O[u]*PIN[v]-O[v]*PIN[u])*INV_B;
    if(isAnc(v,u)||hi[u]<=lo[v])x=0;
    cost[v][u]=x;initial[u]+=x;
   }
  }
 }
 void pack(const State&s,RNG&rng,double anchor,double noise){
  list.clear();
  for(int u=0;u<N;u++){
   next[u]=back[u]=-1;head[u]=tail[u]=u;start[u]=lo[u];finish[u]=hi[u];width[u]=1;
   int v=s.at(s.pos[u]+1);
   if(anchor&&v>=0&&rng.uni()<anchor)list.push_back({10+rng.uni(),u,v});
  }
  for(size_t i=1;i<market.edges.size();i++){
   auto&e=market.edges[i];
   double score=e.val+e.left+e.right+noise*(rng.uni()+rng.uni()-1.);
   if(score>-.19)list.push_back({score,e.u,e.v});
  }
  sort(list.begin(),list.end(),[](const Deal&a,const Deal&b){return a.score>b.score;});
  for(auto x:list){
   int u=x.a,v=x.b;
   if(next[u]>=0||back[v]>=0)continue;
   int a=head[u],b=tail[v];
   if(a==v||width[a]+width[v]>22)continue;
   int l=max(start[a],start[v]-width[a]),h=min(finish[a],finish[v]-width[a]);
   if(l>h)continue;
   bool ok=true;
   for(int i=v;i>=0&&ok;i=next[i])for(int j=a;j>=0;j=next[j])if(isAnc(j,i)){ok=false;break;}
   if(!ok)continue;
   next[u]=v;back[v]=u;
   start[a]=l;finish[a]=h;tail[a]=b;head[b]=a;width[a]+=width[v];
  }
  for(int i=0;i<N;i++)if(back[i]<0){
   for(int x=tail[i];x>=0;x=back[x]){
    int y=next[x];
    pathLB[x]=max(lo[x],y<0?0:pathLB[y]-1);
    pathUB[x]=min(hi[x],y<0?N:pathUB[y]-1);
   }
  }
 }
 bool decode(State&s,RNG&rng,double guide,double aim,double price,double noise){
  int due[505]={},ins[505],done[505]={};
  double bill[505];copy_n(initial,N,bill);
  for(int u=0;u<N;u++)due[hi[u]]++,ins[u]=pred[u].size();
  vector<int>p;p.reserve(N);
  double scale=market.scale;
  int last=-1;
  for(int k=0;k<N;k++){
   int cut=k,slack=0;
   while(cut<N&&(slack+=1-due[cut])>0)cut++;
   double best=-1e99;int pick=-1;
   for(int u=0;u<N;u++)if(!done[u]&&!ins[u]&&lo[u]<=k&&hi[u]<=cut&&k<=hi[u]){
    bool chained=last>=0&&next[last]==u;
    double h=last<0?0.:(sv(last,u)*s.invQG-.002*rv(last,u)-res[last]);
    double score=(h-bid[u]-price*bill[u])/scale;
    if(last>=0)score+=market.prior[last][u]*.13;
    if(chained)score+=guide;
    else if(back[u]>=0&&!done[back[u]])score-=guide*.6;
    if(next[u]>=0&&!done[next[u]]){
     int dist=max(0,max(k-pathUB[u],pathLB[u]-k));
     score+=guide*(.35/(1+dist)-.035*min(12,dist));
    }
    score-=aim*max(0,s.pos[u]-k);
    score+=.3/(1+hi[u]-k)+noise*(rng.uni()-.5);
    if(score>best)best=score,pick=u;
   }
   if(pick<0)return false;
   done[pick]=1;--due[hi[pick]];p.push_back(pick);last=pick;
   for(int v:succ[pick])--ins[v];
   for(int v=0;v<N;v++)bill[v]-=cost[pick][v];
  }
  if(!validOrder(p))return false;
  if(fullCost(p)<=B&&(s.cost>B||scoreF(p)>s.F()+1e-12)){
   s.init(p);offerBest(s);return true;
  }
  return false;
 }
 void search(State&s,RNG&rng,double stop){
  if(N<50||elapsed()>=stop)return;
  init();double initial=s.F();
  while(elapsed()<stop){
   double hit=made<3?0:rng.uni();
   pack(s,rng,hit,made?.5*rng.uni():0.);
   double aim=made<3?0:(rng.range(4)==0?.002:.15)*rng.uni();
   bool ok=decode(s,rng,.28+.85*rng.uni(),aim,.8+.8*rng.uni(),.20*rng.uni());
   changes+=ok;made++;
   if(made%100==0&&elapsed()<stop)polish(s,min(stop,elapsed()+.008));
  }
  fprintf(stderr,"passes %d changes %d seed %.6f\\n",made,changes,100*(exp(s.F())-exp(initial))/U);
 }
};
static Paths paths;
