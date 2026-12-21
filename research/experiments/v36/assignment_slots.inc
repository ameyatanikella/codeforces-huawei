// Move a set of variable-length runs. One fixed job separates each
// pair in the reconstructed path, so a subset and a gap suffice.
struct Scatter{
 using U=unsigned;
 static constexpr int K=10,M=128,C=1<<K;
 struct Block{int a,b,begin,end;ll o,p;int need=0,earliest=0,latest=0;};
 struct Result{
  int perm[M],moved=0,reverse=0,diff=0;
  double tangent=-1.e20,merit=0;
  Move m;
 };
 int amount=atoi(envs("RUNS","6")),style=atoi(envs("SELECT","0")),span=atoi(envs("COVER","62"));
 int every=atoi(envs("EVERY","8192")),length=atoi(envs("LENGTH","5"));
 double warm=atof(envs("TEMP",".42")),start=atof(envs("START",".25")),finish=atof(envs("END",".93"));
 signed char back[M+1][C];
 double line[2][C];ll sum[C];int dur[C],pen[K][M+1];
 long long calls=0,built=0,won=0,triple=0,cross=0,record=0;
 static double jitter(double heat,unsigned seed,int a,int b){
  return heat*shock[((seed^unsigned(a*509+b))*2654435769u)>>16];
 }
 // Starts and ends are sorted half-open ranges. The exterior joins
 // and all terms involving only fixed jobs are constant.
 bool solve(const State&s,const WindowPenalty&w,int l,int r,int n,const int*from,const int*to,
       double price,double pressure,double heat,unsigned seed,Result&ans){
  if(r-l>M||n<1||n>K)return false;
  Block g[K];int which[505],a0[M+2],*a=a0+1,m=0,source[K],j=0;
  ll prefixO[M+1]={},prefixP[M+1]={};
  a[-1]=l?s.p[l-1]:N;
  for(int i=l;i<r;){
   if(j<n&&i==from[j]){
    int e=to[j];
    if(e<=i||e>r||(j+1<n&&e>=from[j+1]))return false;
    g[j]={i,e,s.p[i],s.p[e-1],s.PO[e]-s.PO[i],s.PP[e]-s.PP[i]};
    source[j]=m;
    while(i<e)which[s.p[i++]]=j;
    ++j;
   }else{
    int u=a[m]=s.p[i++];which[u]=-1-m;
    prefixO[m+1]=prefixO[m]+O[u];prefixP[m+1]=prefixP[m]+PIN[u];++m;
   }
  }
  if(j!=n)return false;
  a[m]=r<N?s.p[r]:N;
  int due[M+1]={},allow[M+1]={};
  for(int k=0;k<n;k++){
   auto&t=g[k];t.latest=m;
   for(int i=t.a;i<t.b;i++){
    int u=s.p[i];
    for(int v:pred[u])if(s.pos[v]>=l){
     int code=which[v];
     if(code<0)t.earliest=max(t.earliest,-code);
     else if(code!=k)t.need|=1<<code;
    }
    for(int v:succ[u])if(s.pos[v]<r&&which[v]<0)t.latest=min(t.latest,-1-which[v]);
   }
   due[t.latest]|=1<<k;
   for(int j=t.earliest;j<=t.latest;j++)allow[j]|=1<<k;
   for(int x=0;x<=r-l-(t.b-t.a);x++){
    int cost=0;
    for(int i=t.a;i<t.b;i++){
     int u=s.p[i],d=WindowPenalty::distance(u,l+x+i-t.a);
     if(d>8){cost=1000000;break;}
     cost+=d*w.multiplier[u];
    }
    pen[k][x]=cost;
   }
  }
  auto val=[&](int u,int v){
   auto z=junction[u][v];
   return (z&524287)*(.001*s.invQG)-(z>>19)*.000002+jitter(heat,seed,u,v);
  };
  int H=1<<n;
  dur[0]=0;sum[0]=0;
  for(int x=1;x<H;++x){
   int i=__builtin_ctz(x),prev=x&(x-1);
   dur[x]=dur[prev]+g[i].b-g[i].a;sum[x]=sum[prev]+g[i].o;
  }
  double *cur=line[0],*next=line[1],unit=INV_B*price;
  fill_n(cur,H,-1.e50);cur[0]=0;int mandatory=0;
  double saved=0.;int ref=0;
  for(int j=0;j<=m;j++){
   mandatory|=due[j];double score[K],off=val(a[j-1],a[j]);int job=a[j];
   for(int k=0;k<n;k++){
    auto&t=g[k];
    score[k]=val(a[j-1],t.begin)+val(t.end,job)-off-unit*(prefixO[j]*t.p+(prefixP[m]-prefixP[j])*t.o);
    if(source[k]==j){
     saved+=score[k]-unit*sum[ref]*t.p-pressure*pen[k][j+dur[ref]];ref|=1<<k;
    }
   }
   if(j<m)saved-=pressure*w.multiplier[job]*WindowPenalty::distance(job,l+j+dur[ref]);
   for(int s0=0;s0<H;s0++){
    int mask=(H-1)^s0;
    if((mask&mandatory)!=mandatory){next[mask]=-1.e50;continue;}
    int at=l+j+dur[mask];
    int miss=j==m?0:WindowPenalty::distance(job,at);
    if(miss>8){next[mask]=-1.e50;continue;}
    double best=cur[mask];int choice=-1;
    for(int x=mask&allow[j];x;x&=x-1){
     int k=__builtin_ctz(x),prev=mask^(1<<k);
     if(cur[prev]<-1.e40||(prev&g[k].need)!=g[k].need)continue;
     int charge=pen[k][j+dur[prev]];
     if(charge>=1000000)continue;
     double q=cur[prev]+score[k]-unit*sum[prev]*g[k].p-pressure*charge;
     if(q>best)best=q,choice=k;
    }
    back[j][mask]=choice;
    next[mask]=best-(miss?pressure*miss*w.multiplier[job]:0.);
   }
   swap(cur,next);
  }
  ans.tangent=cur[H-1]-saved;
  if(cur[H-1]<-1.e40)return false;
  int mask=H-1,h=r-l;
  for(int j=m;j>=0;j--){
   if(j<m)ans.perm[--h]=a[j];
   int k=back[j][mask];
   if(k<0)continue;
   mask^=1<<k;
   ans.moved+=source[k]!=j;ans.reverse+=!!(mask>>(k+1));
   for(int i=g[k].b;i>g[k].a;)ans.perm[--h]=s.p[--i];
  }
  if(mask||h)return false;
  auto&move=ans.m;move.a=l;move.c=r-1;
  int old=l?s.p[l-1]:N,v=old;ll vol=s.PO[l];
  int d=-w.before(move);
  for(int j=l;j<=r;j++){
   int x=j<r?ans.perm[j-l]:a[m],y=j<N?s.p[j]:N;
   auto e=junction[v][x],f=junction[old][y];
   move.dGi+=int(e&524287)-int(f&524287);
   move.dEi+=int(e>>19)-int(f>>19);
   if(j==r)break;
   d+=w.multiplier[x]*WindowPenalty::distance(x,j);
   move.dC+=vol*PIN[x]-s.PO[j]*PIN[y];
   vol+=O[x];v=x;old=y;
  }
  ans.diff=d;ans.merit=deltaF(s,move,1,price)-pressure*d;
  return true;
 }
 static void apply(State&s,WindowPenalty&w,const Result&a){
  auto&m=a.m;copy_n(a.perm,m.c+1-m.a,s.p.data()+m.a);
  s.rebuild(m.a,m.c);s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();w.update(s,m,a.diff);
 }
 bool drive(State&s,WindowPenalty&w,RNG&r,double price,double pressure,double invT){
  if(amount<2||amount>K||span<3||length<1)return false;
  ++calls;int count=min(M,min(span,N)),l=r.range(N-count+1),h=l+count;
  int first[K],last[K],n=0;
  if(BADN&&r.range(4))l=clamp(s.pos[BADA[r.range(BADN)]]-r.range(count),0,N-count),h=l+count;
  int order[M],idx=0,slot=recent.count?r.range(recent.count):0;
  double rank[M],unit=.001+38*min(.01,s.invQG);
  auto bad=[&](int j){
   if(j<=0||j>=N)return 0.;
   int x=s.p[j-1],y=s.p[j];
   double f=(res[x]+bid[y]-sv(x,y)*s.invQG+.002*rv(x,y))/unit;
   if(style&2)f+=.55*(recent.count&&recent.next[x][slot]!=y);
   return f;
  };
  for(int i=l;i<h;i++){
   order[idx]=i;
   rank[idx]=((style&3)?bad(i):0.)+.4*shock[r.next()&65535];
   if(style&4)rank[idx]+=.3*min(4,w.D[i]);
   ++idx;
  }
  int limit=min(count,amount*3);
  partial_sort(order,order+limit,order+count,[&](int x,int y){return rank[x-l]>rank[y-l];});
  for(int j=0;j<limit&&n<amount;j++){
   int a=order[j],k=0;while(k<n&&first[k]<a)++k;
   if(k&&last[k-1]>=a)continue;
   int bound=min(k<n?first[k]-1:h,a+length);if(bound<=a)continue;
   int b=a+1+r.range(bound-a);
   if(style){
    double best=-1.e6;
    for(int i=a+1;i<=bound;i++){
     double f=bad(i)+.38*shock[r.next()&65535];
     if(f>best)best=f,b=i;
    }
   }
   for(int i=n;i>k;i--)first[i]=first[i-1],last[i]=last[i-1];
   first[k]=a;last[k]=b;++n;
  }
  if(n<2)return false;
  Result ans;unsigned seed=r.next();
  if(!solve(s,w,l,h,n,first,last,price,pressure,warm/invT,seed,ans))return false;
  ++built;
  if(!ans.moved||ans.merit+coins[r.next()&4095]/invT<=0)return false;
  double best=BEST_F;
  apply(s,w,ans);++won;triple+=ans.moved>=3;cross+=ans.reverse>0;
  if(!w.total)offerBest(s);record+=BEST_F>best;
  return true;
 }
};
