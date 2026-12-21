// Decompose the proposed permutation of heads into a path (through the
// dummy) and a cycle. Scan every allowed opening and insertion gap.
struct PatchArcs {
 int freq=atoi(envs("PAFREQ","8192")),pairs=atoi(envs("PAIRS","2")),degree=atoi(envs("PALIST","8"));
 double start=atof(envs("PASTART",".18")),stop=atof(envs("PASTOP",".943")),scale=atof(envs("PAHEAT","1"));
 int kind=atoi(envs("PAKIND","0"));
 int a[505],b[505],at[505],after[505],n,m,gi,ei;
 bool divide(const State&s,int h,const int*c){
  for(int i=0;i<N;i++)after[s.p[i]]=i+1<N?s.p[i+1]:N;
  after[N]=s.p[0];gi=ei=0;
  for(int t=0;t<h;t++){
   int p=c[t]?s.p[c[t]-1]:N,x=c[t+1==h?0:t+1],q=x==N?N:s.p[x];
   unsigned g=junction[p][q],d=junction[p][after[p]];
   gi+=int(g&524287)-int(d&524287);ei+=int(g>>19)-int(d>>19);
   after[p]=q;
  }
  fill_n(at,N,-1000);n=m=0;
  for(int v=after[N];v<N;v=after[v])at[v]=n,a[n++]=v;
  if(n==N)return false;
  a[n]=N;
  int p=find(at,at+N,-1000)-at;
  for(int v=p;at[v]==-1000;v=after[v])b[m]=v,at[v]=-1-m++;
  return n+m==N;
 }
 double best;
 int gap,rot,diff;
 Move proposal;
 bool optimize(const State&s,const WindowPenalty&w,double price,double pressure,double coin){
  // Penalties for the path at each opening. The prefix remains in place,
  // and every member of the suffix moves exactly m positions later.
  int low=0,high=n,forbid[505]={},paid[505],upper[505],lower[505];
  ll extra[505],oc=0,pc=0,cost=s.cost;
  for(int i=0;i<N;i++)cost-=s.PO[i]*PIN[s.p[i]];
  for(int i=0;i<m;i++){
   int v=b[i];cost+=oc*PIN[v];oc+=O[v];pc+=PIN[v];
  }
  for(int u=0;u<N;u++)for(int v:succ[u]){
   int i=at[u],j=at[v];
   if(i>=0){
    if(j>=0){if(i>=j)return false;}
    else low=max(low,i+1);
   }else if(j>=0)high=min(high,j);
   else{
    // The slit may not lie clockwise strictly after u through v.
    ++forbid[-i];--forbid[-j];if(i<j)++forbid[0];
   }
  }
  if(low>high)return false;
  ll sum=0;paid[0]=0;extra[0]=0;
  for(int i=0;i<n;i++){
   int v=a[i];cost+=sum*PIN[v];sum+=O[v];
   int d=WindowPenalty::distance(v,i);
   if(d>8)high=min(high,i);
   paid[i+1]=paid[i]+d*w.multiplier[v];
   extra[i+1]=extra[i]+O[v]*pc-oc*PIN[v];
  }
  int bill=0;
  for(int i=n-1;i>=0;i--){
   int v=a[i],d=WindowPenalty::distance(v,i+m);
   if(d>8)low=max(low,i+1);
   bill+=d*w.multiplier[v];paid[i]+=bill;
   cost+=oc*PIN[v];
  }
  if(low>high)return false;
  int l=-1000,r=1000;
  for(int j=m-1;j>=0;j--){
   int u=b[j];
   lower[j]=l=max(l,lo[u]-j);upper[j]=r=min(r,hi[u]-j);
  }
  l=-1000;r=1000;int ban=0;
  best=0.;gap=-1;
  for(int j=0;j<m;j++){
   int v=b[j],t=b[j?j-1:m-1];
   int x=max(l,lower[j])+j,y=min(r,upper[j])+j;
   l=max(l,lo[v]-j-m);r=min(r,hi[v]-j-m);
   ll moved=cost;cost+=oc*PIN[v]-pc*O[v];
   ban+=forbid[j];if(ban)continue;
   int end=min(high,y+8),from=max(low,x-8);
   if(from>end)continue;
   for(int i=from;i<=end;i++){
    int u=i?a[i-1]:N,z=a[i];
    unsigned g=junction[u][v]+junction[t][z],d=junction[u][z]+junction[t][v];
    Move q;
    q.dGi=gi+int(g&524287)-int(d&524287);
    q.dEi=ei+int(g>>19)-int(d>>19);
    q.dC=moved+extra[i]-s.cost;
    if(!q.dGi&&!q.dEi&&!q.dC)continue;
    int p=paid[i]-w.total;
    double score=deltaF(s,q,1,price)+coin-pressure*p;
    if(score<=best)continue;
    if(i<x||i>y){
     int tot=0;
     for(int f=0;f<m;f++){
      int w0=b[f];tot+=w.multiplier[w0]*WindowPenalty::distance(w0,i+f-j+(f<j?m:0));
     }
     score-=pressure*tot;p+=tot;
    }
    if(score>best)best=score,gap=i,rot=j,diff=p,proposal=q;
   }
  }
  return gap>=0;
 }
 void commit(State&s,WindowPenalty&w){
  auto p=s.p;
  copy_n(a,gap,p.begin());
  for(int j=0;j<m;j++)p[gap+j]=b[(rot+j)%m];
  copy(a+gap,a+n,p.begin()+gap+m);
  s.init(p);w.init(s);
  for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  w.total=w.prefix[N];
  if(!w.total)offerBest(s);
 }
 bool drive(State&s,WindowPenalty&w,RNG&r,double price,double pressure,double temp){
  int h=kind==2?pairs*2:2+2*r.range(pairs),c[20];
  c[0]=BADN&&r.range(2)?s.pos[BADA[r.range(BADN)]]+1:r.range(N+1);
  for(int j=1;j<h;j++){
   int v=c[j-1]?s.p[c[j-1]-1]:-1,k=v<0?0:min(degree,PREFN[v]);
   int t=0,p;
   do {
    p=kind!=1&&k&&t<4?s.pos[PREF[v*24+r.range(k)]&65535]:r.range(N+1);
    if(++t>12)return false;
   }while(find(c,c+j,p)!=c+j);
   c[j]=p;
  }
  if(!divide(s,h,c))return false;
  if(!optimize(s,w,price,pressure,scale*temp*coins[r.next()&4095]))return false;
  commit(s,w);return true;
 }
} patchArcs;
