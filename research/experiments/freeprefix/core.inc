// Full prefix optimization. No acceptance rule or temperature schedule.
struct RouteBeam {
 static constexpr int W=512;
 struct Node {
  uint64_t used[8],hash;
  int16_t counts[505];
  int last;
  double val;
  ll remaining;
  ll loss[505];
  bool has(int v)const{return (used[v>>6]>>(v&63))&1;}
 };
 struct Next{double val,rank;uint64_t hash;int parent,v;ll residual;};
 struct Step{int16_t parent,last;};
 Node buf[2][W];
 Step history[505][W];
 uint64_t salt[505],seen[8192];
 int order[506][505],due[505],finish[505],spine[505],head,follow[505];
 bool fixed[505];
 ll charge[505][505];
 double link[506][505];
 vector<Next>opts;
 int rounds=0,improved=0;
 void setup(const State&s,RNG&rng){
  opts.reserve(W*7);
  for(int v=0;v<N;v++)salt[v]=rng.next();
  for(int u=0;u<N;u++)for(int v=0;v<N;v++)
   charge[u][v]=isAnc(v,u)||hi[u]<=lo[v]?0:max(0LL,O[u]*PIN[v]-O[v]*PIN[u]);
 }
 void construct(State&s,RNG&rng,int width,int freeCount,double price,double noise,double stop){
  int nfix=0;
  fill_n(fixed,N,true);
  int perm[505];iota(perm,perm+N,0);
  for(int j=0;j<freeCount;j++){swap(perm[j],perm[j+rng.range(N-j)]);fixed[perm[j]]=false;}
  for(int v:s.p)if(fixed[v])spine[nfix++]=v;
  fill_n(follow,N,-1);
  for(int i=1;i<nfix;i++)follow[spine[i-1]]=spine[i];
  for(int i=N-1;i>=0;--i){
   int v=s.p[i];finish[v]=hi[v];
   if(follow[v]>=0)finish[v]=min(finish[v],finish[follow[v]]-1);
   for(int w:succ[v])finish[v]=min(finish[v],finish[w]-1);
  }
  iota(due,due+N,0);
  sort(due,due+N,[&](int a,int b){return finish[a]<finish[b];});
  Node*A=buf[0],*Bf=buf[1];
  memset(A,0,sizeof(Node));
  A->last=N;A->remaining=B-s.cost;
  for(int i=0;i<N;i++){
   int v=s.p[i]; A->counts[finish[v]]++;
   for(int j=0;j<N;j++)A->loss[v]+=charge[v][s.p[j]];
   for(int j=i+1;j<N;j++)A->remaining+=charge[v][s.p[j]];
  }
  // Once both ends of a link are committed their potentials disappear.
  double slope=1.0/max(Qsum+s.G,1.);
  for(int u=0;u<=N;u++){
   int nn=0;
   for(int v=0;v<N;v++){
    link[u][v]=u==N?-bid[v]:slope*sv(u,v)-.002*rv(u,v)-res[u]-bid[v];
    if(u!=N&&weight[u][v]<-100)continue;
    order[u][nn++]=v;
   }
   if(nn<N)order[u][nn]=-1;
   sort(order[u],order[u]+nn,[&](int x,int y){return link[u][x]>link[u][y];});
  }
  int beam=1;
  uint64_t protect=0;
  for(int k=0;k<N;++k){
   if(k%8==0&&elapsed()>=stop)return;
   opts.clear();
   int expected=s.p[k];protect^=salt[expected];
   for(int g=0;g<beam;g++){
    const Node&t=A[g];int cut=k,slack=0;
    for(;cut<N;cut++)if((slack+=1-t.counts[cut])<=0)break;
    int pin=-1;
    for(int i=0;i<nfix;i++)if(!t.has(spine[i])){pin=spine[i];break;}
    Next top[7];int cnt=0;
    auto propose=[&](int v){
     if(v<0||lo[v]>k||finish[v]>cut||t.has(v)||(fixed[v]&&v!=pin))return false;
     for(int u:pred[v])if(!t.has(u))return false;
     ll rem=t.remaining-t.loss[v];if(rem<0&&s.cost<=B)return false;
     for(int j=0;j<cnt;j++)if(top[j].v==v)return true;
     auto hs=t.hash^salt[v];
     double val=t.val+link[t.last][v]-price*t.loss[v]*INV_B-(k==N-1?res[v]:0);
     double rank=val+(noise?noise*(rng.uni()-.5):0);
     if(hs==protect&&v==expected)rank=1e60;
     if(cnt==5&&rank<=top[4].rank)return true;
     int z=min(cnt,4);
     while(z>0&&top[z-1].rank<rank){top[z]=top[z-1];--z;}
     top[z]={val,rank,hs,g,v,rem};cnt=min(5,cnt+1);
     return true;
    };
    propose(pin);propose(expected);
    int added=0;
    for(int j=0;j<N&&added<3;j++){
     int v=due[j];if(finish[v]>cut)break;
     if(!t.has(v)&&propose(v))added++;
    }
    int seenJobs=0;
    for(int j=0;j<N&&seenJobs<15;j++){
     int v=order[t.last][j];if(v<0)break;
     seenJobs+=propose(v);
    }
    for(int j=0;j<cnt;j++)opts.push_back(top[j]);
   }
   if(opts.empty())return;
   sort(opts.begin(),opts.end(),[](const Next&a,const Next&b){return a.rank>b.rank;});
   memset(seen,0,sizeof(seen));
   int n=0;
   for(auto&x:opts){
    uint64_t id=(x.hash+salt[x.v]*0x94d049bb133111ebULL)|1;
    int h=(id>>48)&8191;
    while(seen[h]&&seen[h]!=id)h=(h+1)&8191;
    if(seen[h])continue;
    seen[h]=id;
    const Node&prev=A[x.parent];Node&out=Bf[n];int v=x.v;
    out.hash=x.hash;out.val=x.val;out.last=v;out.remaining=x.residual;
    memcpy(out.counts,prev.counts,N*sizeof(int16_t));--out.counts[finish[v]];
    memcpy(out.used,prev.used,sizeof(out.used));out.used[v>>6]|=1ULL<<(v&63);
    for(int j=0;j<N;++j)out.loss[j]=prev.loss[j]-charge[j][v];
    history[k][n++]={int16_t(x.parent),int16_t(v)};
    if(n==width)break;
   }
   swap(A,Bf);beam=n;
  }
  rounds++;
  double init=s.F();
  vector<int>p(N);
  for(int i=0;i<beam;i++){
   int j=i;
   for(int k=N-1;k>=0;k--){p[k]=history[k][j].last;j=history[k][j].parent;}
   if(!validOrder(p))continue;
   considerRoute(s,p);
  }
  improved+=s.F()>init+1e-12;
 }
 void solve(State&s,RNG&rng,double end){
  setup(s,rng);
  const bool all=getenv("FULL_BEAM");
  const double unit=.002+100/max(1.,Qsum+s.G);
  for(int i=0;elapsed()<end;i++){
   int width=i==0?192:all?128:64;
   int freeCount=i==0||all?N:min(N,(i%3==0?max(4,N/3):i%3==1?max(4,N/8):max(4,N/16)));
   double price=s.cost>B?1e7:(i==0?1.0:.85+.30*rng.uni());
   construct(s,rng,width,freeCount,price,i?unit*(.01+.15*rng.uni()):0,end);
  }
  fprintf(stderr,"passes %d improved %d\n",rounds,improved);
 }
};
