// Lift up to five runs. The other agents stay in order. Optimize every
// interleaving by the length of that fixed subsequence already used,
// the set of placed runs, and which piece supplied the last agent.
struct Weave {
 static constexpr int K=5,S=1<<K;
 struct Label{double f;int prev;};
 Label dp[S][505][K+1];
 int a[K+1],b[K+1];
 CFG
 COUNTERS
 bool solve(State&s,WindowPenalty&w,RNG&r,int l,int h,int k,double invT,double price,double pressure,double stop){
  int id[505]={},rank[505],fixed[505],n=0;
  int pre[K+1]={},low[K+1]={},high[K+1];
  ll po[505]={},charge[K+1]={};
  for(int j=1;j<=k;j++)for(int i=a[j];i<b[j];i++)id[s.p[i]]=j;
  for(int i=l;i<h;i++){
   int v=s.p[i];rank[v]=n;
   if(!id[v])fixed[n+1]=v,po[n+1]=po[n]+O[v],++n;
  }
  fixed[0]=l?s.p[l-1]:N;
  int after=h<N?s.p[h]:N;
  for(int j=1;j<=k;j++){
   high[j]=n;
   charge[j]=s.PP[b[j]]-s.PP[a[j]];
   for(int i=a[j];i<b[j];i++){
    int u=s.p[i];
    for(int v:pred[u])if(s.pos[v]>=l&&id[v]!=j){
     if(id[v])pre[j]|=1<<(id[v]-1);
     else low[j]=max(low[j],rank[v]+1);
    }
    for(int v:succ[u])if(s.pos[v]<h&&!id[v])high[j]=min(high[j],rank[v]);
   }
  }
  int end=1<<k,span[S]={};
  ll tokens[S]={};
  const double bad=-1.e50;
  double slope=s.invQG*.001,unit=price*INV_B,amp=noise/invT;
  unsigned salt=r.next();
  auto edge=[&](int u,int v){
   unsigned q=junction[u][v];
   return (q&524287)*slope-(q>>19)*2.e-6+amp*shock[((u*509u+v+salt)*0x9e3779b9u)>>16];
  };
  for(int m=0;m<end;m++){
   if(!(m&3)&&elapsed()>=stop)return false;
   int first=0,last=n;
   for(int j=1;j<=k;j++){
    if(m>>(j-1)&1){
     first=max(first,low[j]);span[m]+=b[j]-a[j];tokens[m]+=s.PO[b[j]]-s.PO[a[j]];
    }else last=min(last,high[j]);
   }
   for(int i=0;i<=n;i++){
    auto t=dp[m][i];
    for(int j=0;j<=k;j++)t[j].f=bad;
    if(i<first||i>last)continue;
    if(!m&&!i){t[0]={0,-1};continue;}
    // Pull the best prefix before the last piece. Both the absolute
    // slot and the billed context are determined by that prefix.
    for(int j=0;j<=k;j++){
     int mask=m,y=i,u,cost=0;
     ll bill;
     if(j){
      int bit=1<<(j-1);
      if(!(m&bit)||(pre[j]&~m)||i>high[j])continue;
      mask^=bit;u=s.p[a[j]];bill=charge[j];
      for(int x=a[j];x<b[j];x++){
       int v=s.p[x],z=w.distance(v,l+i+span[mask]+x-a[j]);
       if(z>8){cost=-1;break;}
       cost+=w.multiplier[v]*z;
      }
      if(cost<0)continue;
     }else{
      if(!i)continue;
      u=fixed[i];--y;bill=PIN[u];
      int z=w.distance(u,l+y+span[m]);
      if(z>8)continue;
      cost=w.multiplier[u]*z;
     }
     auto p=dp[mask][y];
     double best=bad;int prev=-1;
     for(int q=0;q<=k;q++)if(p[q].f>bad){
      double f=p[q].f+edge(q?s.p[b[q]-1]:fixed[y],u);
      if(f>best)best=f,prev=q;
     }
     if(prev>=0)t[j]={best-(tokens[mask]+po[y])*bill*unit-cost*pressure,prev};
    }
   }
  }
  double best=bad;int at=-1,m=end-1;
  for(int j=0;j<=k;j++){
   auto &q=dp[m][n][j];if(q.f==bad)continue;
   double f=q.f+edge(j?s.p[b[j]-1]:fixed[n],after);
   if(f>best)best=f,at=j;
  }
  if(at<0)return false;
  auto p=s.p;
  int pos=h;
  while(m||n){
   int q=dp[m][n][at].prev;
   if(!at)p[--pos]=fixed[n--];
   else{
    for(int x=b[at];x>a[at];)p[--pos]=s.p[--x];
    m^=1<<(at-1);
   }
   at=q;
  }
  OBSERVE
  if(s.p==p)return false;
  State z;z.init(p);
  if(z.cost>B)return false;
  int sum=0;
  for(int i=0;i<N;i++)sum+=w.distance(p[i],i)*w.multiplier[p[i]];
  if(!sum)offerBest(z);
  double gain=z.F()-s.F()-(price-1)*(z.cost-s.cost)*INV_B-pressure*(sum-w.total);
  if(gain+coins[r.next()&4095]/invT<=0)return false;
  RECORD
  s=std::move(z);
  w.init(s);
  for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  w.total=w.prefix[N];
  return true;
 }
 bool drive(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure,double stop){
  int x=BADN&&r.range(4)?s.pos[BADA[r.range(BADN)]]:r.range(N-1);
  int l=clamp(x-r.range(width),0,max(0,N-width)),h=min(N,l+width);
  int k=0;
  // Start at an expensive join and follow promising links to other runs.
  for(int t=0;t<count*5&&k<count;t++){
   int y=t?l+r.range(h-l):x;
   bool back=!t||r.range(2);
   if(k&&r.range(8)<linked){
    int u=s.p[b[1+r.range(k)]-1];
    if(PREFN[u])y=s.pos[PREF[24*u+r.range(1+r.range(min(16,PREFN[u])))]&65535],back=false;
   }
   if(y<l||y>=h)continue;
   int len=1+r.range(1+r.range(length));
   if(!r.range(3))len=min(length,back?coalBwd[s.p[y]]:coalFwd[s.p[y]]);
   int i=back?max(l,y-len+1):y,j=back?y+1:min(h,y+len);
   bool ok=true;
   for(int v=1;v<=k;v++)if(a[v]<j&&b[v]>i)ok=false;
   if(ok)++k,a[k]=i,b[k]=j;
  }
  return k>=2&&solve(s,w,r,l,h,k,invT,price,pressure,stop);
 }
};
