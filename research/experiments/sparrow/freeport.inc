// Disconnect mutually separated substrings and solve a rectangular
// assignment into the gaps between the remaining agents. The objective
// of the assignment has exact transition terms and estimates the bill
// against the current order. Every proposed route is priced from scratch.
struct Freeport{
 static constexpr int K=68;
 int mode=0,samples=0,every=0;
 ll calls=0,proposed=0,states=0,legal=0,kept=0,large=0,up=0,flow=0,alone=0;
 double boost=0,noise=0,spent=0;
 struct Piece{int a,b,home;};
 Piece p[K];int h,m,lst[505],at[505],where[505],root[K],occ[505],old[505];
 double val[K][505],row[K],col[505],low[505];
 int owner[505],via[505],taken[K];bool vis[505];
 int find(int i){return root[i]==i?i:root[i]=find(root[i]);}
 void init(){
  mode=atoi(envs("MODE","0"));
  samples=mode&1?6:mode&2?25:mode&4?52:14;
  noise=mode&8?0.:mode&16?.32:mode&32?1.:.63;
  every=mode&64?4096:mode&128?65536:16384;
  if(mode&256)every=0;
 }
 void show(){fprintf(stderr,"freeport %lld %lld %lld %lld %lld %lld %lld %lld %lld %.7f %.6f\n",calls,proposed,states,legal,kept,large,up,flow,alone,boost,spent);}
 void match(){
  fill_n(row,h+1,0.);fill_n(col,m+1,0.);fill_n(owner,m+1,0);
  for(int i=1;i<=h;i++){
   int j=0;owner[0]=i;
   fill_n(vis,m+1,false);fill_n(low,m+1,1e30);
   do{
    vis[j]=true;int t=owner[j],k=0;
    double best=1.e30;
    for(int u=1;u<=m;u++)if(!vis[u]){
     double y=val[t][u]-row[t]-col[u];
     if(y<low[u])low[u]=y,via[u]=j;
     if(low[u]<best)k=u,best=low[u];
    }
    for(int u=0;u<=m;u++){
     if(vis[u])row[owner[u]]+=best,col[u]-=best;
     else low[u]-=best;
    }
    j=k;
   }while(owner[j]);
   do{int k=via[j];owner[j]=owner[k];j=k;}while(j);
  }
  for(int j=1;j<=m;j++)if(owner[j])taken[owner[j]]=j;
  if(mode&32768){
   for(int i=1;i<=h;i++){
    if(owner[taken[i]]!=i||abs(val[i][taken[i]]-row[i]-col[taken[i]])>1e-6)abort();
    for(int j=1;j<=m;j++)if(val[i][j]-row[i]-col[j]<-1e-6)abort();
   }
  }
 }
 bool pick(const State&s,RNG&r){
  ++calls;h=0;
  fill_n(occ,N+1,0);
  for(int t=0;t<samples*4&&h<samples;t++){
   int a=r.range(N);
   if((mode&512)&&BADN&&r.range(4)!=0)a=s.pos[BADA[r.range(BADN)]];
   int v=s.p[a];
   int z=1;
   if(!(mode&1024)){
    if(r.range(4))z=min(9,coalFwd[v]);
    else z=1+r.range(mode&2048?9:4);
    if((mode&4096)&&z==1)z=1+r.range(5);
   }
   int b=min(N,a+max(1,z));
   if((mode&8192)&&a>0&&r.range(2)){
    b=a+1;a=max(0,b-max(1,min(coalBwd[v],9)));
   }
   bool ok=true;
   for(int j=max(0,a-1);j<=b;j++)if(occ[j])ok=false;
   if(!ok)continue;
   if((mode&16384)&&a>0&&b<N){
    int x=s.p[a-1],y=s.p[b];uint32_t e=junction[x][y];
    if((res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002)>.35*scal&&r.range(4))continue;
   }
   p[++h]={a,b,0};root[h]=h;
   fill(occ+a,occ+b,h);
  }
  m=0;
  for(int i=0;i<=N;i++){
   ++m;at[m]=i;
   int x=old[m]=occ[i];
   if(x){p[x].home=m;i=p[x].b;}
   lst[m]=s.at(i);
   if(i==N)break;
   where[lst[m]]=m;
  }
  lst[0]=-1;
  return h>=2;
 }
 bool move(State&s,WindowPenalty&w,RNG&r,double price,double invT,double pressure){
  if(!pick(s,r))return false;
  double slope=s.invQG*.001,jitter=noise/invT;
  auto earn=[&](int a,int b){unsigned x=sr(a,b);return (x&131071)*slope-(x>>17)*.000002;};
  double skip[505];
  for(int j=1;j<=m;j++)skip[j]=earn(lst[j-1],lst[j]);
  for(int i=1;i<=h;i++){
   auto f=p[i];int a=f.a,b=f.b,u=s.p[a],v=s.p[b-1];
   ll o=s.PO[b]-s.PO[a],k=s.PP[b]-s.PP[a];
   int left=1,right=m,start=0,stop=N;
   for(int t=a;t<b;t++){
    int x=s.p[t];
    for(int y:pred[x])if(!occ[s.pos[y]])left=max(left,where[y]+1);
    for(int y:succ[x])if(!occ[s.pos[y]])right=min(right,where[y]);
    start=max(start,lo[x]-(t-a));stop=min(stop,hi[x]-(t-a));
   }
   for(int j=1;j<=m;j++){
    int at0=at[j],pos=at0-(at0>a?b-a:0);
    int violation=max({0,start-pos,pos-stop});
    if(j!=f.home&&(j<left||j>right||violation>12||((mode&65536)&&!old[j]))){val[i][j]=100.;continue;}
    ll dc=(s.PO[at0]-s.PO[a])*k-(s.PP[at0]-s.PP[a])*o;
    double q=earn(lst[j-1],u)+earn(v,lst[j])-skip[j]-dc*(price*INV_B);
    q-=pressure*4*violation;
    val[i][j]=-q-jitter*shock[r.next()&65535];
   }
  }
  match();
  int count=0,groups=0;
  for(int i=1;i<=h;i++)if(taken[i]!=p[i].home){
   int x=old[taken[i]];if(x)root[find(i)]=find(x);count++;
  }
  if(!count)return false;
  for(int i=1;i<=h;i++)if(taken[i]!=p[i].home&&find(i)==i)groups++;
  flow+=count;alone+=count==1;
  if(count==1&&(mode&131072))return false;
  ++proposed;
  State trial,best;
  double coin=coins[r.next()&4095]/invT,score=-coin;
  int past=w.total;
  int bestDebt=0,nb=0;
  auto test=[&](int part){
   ++states;
   int plan[505];copy_n(old,m+1,plan);
   int touched=0;
   for(int j=1;j<=h;j++)if(!part||find(j)==part)plan[p[j].home]=0;
   for(int j=1;j<=h;j++)if(!part||find(j)==part){
    plan[taken[j]]=j;touched+=taken[j]!=p[j].home;
   }
   vector<int>perm;perm.reserve(N);int debt=0,where0[505];
   auto push=[&](int u){
    int k=where0[u]=int(perm.size());
    int d=WindowPenalty::distance(u,k);if(d>8)return false;
    debt+=w.multiplier[u]*d;perm.push_back(u);return true;
   };
   for(int i=1;i<=m;i++){
    int t=plan[i];
    if(t)for(int k=p[t].a;k<p[t].b;k++)if(!push(s.p[k]))return;
    if(i<m&&!push(lst[i]))return;
   }
   if(perm.size()!=size_t(N))abort();
   for(int u:perm)for(int v:succ[u])if(where0[u]>=where0[v])return;
   trial.init(perm);
   if(trial.cost>B)return;
   if((mode&32768)&&!debt&&!validOrder(perm))abort();
   ++legal;
   if(!debt&&trial.F()>BEST_F){
    boost+=trial.F()-BEST_F;offerBest(trial);up++;
   }
   double z=trial.F()-s.F()-(price-1.)*(trial.cost-s.cost)*INV_B-pressure*(debt-past);
   if(z>score){score=z;best=trial;bestDebt=debt;nb=touched;}
  };
  test(0);
  if(groups>1&&!(mode&262144)&&(score<=0||mode&524288)){
   for(int i=1;i<=h;i++)if(find(i)==i&&taken[i]!=p[i].home)test(i);
  }
  if(best.p.empty())return false;
  s=std::move(best);w.init(s);
  for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  w.total=bestDebt;
  if(w.total!=w.prefix[N])abort();
  tide.record(s);kept++;large+=nb>1;return true;
 }
} freeport;
