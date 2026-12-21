// In a fixed interval, partition the incumbent's runs among several queues.
// Every within-queue order stays fixed. One label per vector of queue heads
// and final queue optimizes the tangent for all ways of interleaving them.
struct Weave{
 static constexpr int M=32,Q=6,H=8192;
 static constexpr double bad=-1e50;
 int m,k,l,r,cut[M+1],members[M],list[Q][M],cnt[Q],stride[Q],size;
 int prev[505],owner[505],len[M],out[M],pin[M],first[M+1],last[M+1];
 unsigned need[M];
 double link[M+1][M+1],dp[H][Q],baseline;
 int charge[M][505],path[M];
 signed char parent[H][Q];
 int tracks=atoi(envs("TRACKS","5")),style=atoi(envs("GROUP","2"));
 int pieces=atoi(envs("PIECES","15")),span=atoi(envs("SPAN","51"));
 double temp=atof(envs("NOISE",".48")),age=atof(envs("AGE",".88"));
 double start=atof(envs("START",".35")),stop=atof(envs("STOP",".945"));
 int period=atoi(envs("PERIOD","32768"));
 int choose(const State&s,RNG&gen){
  // Reuse one observed order to estimate which pairs of runs can cross.
  int w=min(N,span/2+gen.range(span+1));
  w=max(2,w);int p=gen.range(N);
  if(BADN&&gen.range(4))p=s.pos[BADA[gen.range(BADN)]]+1;
  l=clamp(p-gen.range(w),0,N-w);r=l+w;
  m=min(w,pieces);cut[0]=l;cut[m]=r;
  pair<double,int> prob[505];
  double scale=1./(.001+38*min(.01,s.invQG));
  for(int i=l+1;i<r;i++){
   int a=s.p[i-1],b=s.p[i];unsigned z=junction[a][b];
   double v=((z&524287)*s.invQG*.001-(z>>19)*.000002)*scale;
   double rarity=age*trust[a]/max(1,recent.count);
   double val=v+rarity+.4*max(-1.,v-scale*(res[a]+bid[b]));
   prob[i-l-1]={val-.38*shock[gen.next()&65535],i};
  }
  nth_element(prob,prob+m-2,prob+w-1);
  for(int i=1;i<m;i++)cut[i]=prob[i-1].second;
  sort(cut+1,cut+m);
  k=min(tracks,m);
  if(net.n){
   int h=gen.range(net.n);
   for(int i=0;i<N;i++)prev[net.p[h][i]]=i;
  }else for(int i=0;i<N;i++)prev[s.p[i]]=i;
  int tail[Q]={},at[Q]={},d[Q]={};
  for(int i=0;i<m;i++){
   int b=0;
   for(int j=cut[i];j<cut[i+1];j++)b+=prev[s.p[j]];
   b/=cut[i+1]-cut[i];
   int pick=0;
   if(style==0)pick=i%k;
   else if(style==1)pick=gen.range(k);
   else{
    double best=bad;
    for(int j=0;j<k;j++){
     double sep=b-tail[j];
     double val;
     if(style==2)val=sep>=0?-sep:-1000+sep;
     else if(style==3)val=-abs(sep-1.25*k)+(sep<0?-10.:0.)+3*shock[gen.next()&65535];
     else val=min(2.,sep/k)+.4*min(5,i-at[j])-.35*d[j]+shock[gen.next()&65535]*1.1;
     if(!d[j])val=1e4+j;
     if(val>best)best=val,pick=j;
    }
   }
   members[i]=pick;tail[pick]=b;at[pick]=i;++d[pick];
  }
  return m;
 }
 bool prepare(const State&s,const WindowPenalty*w,double noise,unsigned seed){
  fill_n(cnt,k,0);
  for(int i=0;i<m;i++){
   int j=members[i];list[j][cnt[j]++]=i;
   first[i]=s.p[cut[i]];last[i]=s.p[cut[i+1]-1];
   len[i]=cut[i+1]-cut[i];out[i]=s.PO[cut[i+1]]-s.PO[cut[i]];pin[i]=s.PP[cut[i+1]]-s.PP[cut[i]];
   need[i]=0;
   for(int a=cut[i];a<cut[i+1];a++){
    int u=s.p[a];owner[u]=i;
    for(int v:pred[u])if(s.pos[v]>=l&&s.pos[v]<cut[i])need[i]|=1u<<owner[v];
   }
   for(int t=l;t+len[i]<=r;t++){
    int z=0;
    for(int a=cut[i];a<cut[i+1];a++){
     int u=s.p[a],d=WindowPenalty::distance(u,t+a-cut[i]);
     if(d>(w?8:0)){z=-1;break;}
     if(w)z+=w->multiplier[u]*d;
    }
    charge[i][t]=z;
   }
  }
  size=1;
  for(int j=0;j<k;j++){
   stride[j]=size;size*=cnt[j]+1;
   if(size>H)return false;
  }
  last[m]=l?s.p[l-1]:N;first[m]=r<N?s.p[r]:N;
  for(int i=0;i<=m;i++)for(int j=0;j<=m;j++){
   unsigned g=junction[last[i]][first[j]];
   link[i][j]=(g&524287)*.001*s.invQG-(g>>19)*.000002+Pivot::jitter(noise,seed,last[i],first[j]);
  }
  return true;
 }
 double search(double price,double pressure){
  int n[Q]={};int top[Q]={};
  int at=l;ll tokens=0;unsigned present=0;
  double rate=price*INV_B;
  for(int code=1;code<size;code++){
   int h=0;
   while(n[h]==cnt[h]){
    for(int j=0;j<n[h];j++){
     int b=list[h][j];at-=len[b];tokens-=out[b];present^=1u<<b;
    }
    n[h++]=0;
   }
   int z=top[h]=list[h][n[h]++];
   at+=len[z];tokens+=out[z];present^=1u<<z;
   for(int j=0;j<k;j++){
    dp[code][j]=bad;
    if(!n[j])continue;
    int i=top[j],t=at-len[i],w=charge[i][t];
    if(w<0||(need[i]&~present))continue;
    int base=code-stride[j],from=-1;
    double best=base?bad:link[m][i];
    for(int u=0;u<k;u++){
     int p=n[u]-1-(j==u);if(p<0)continue;
     double v=dp[base][u]+link[list[u][p]][i];
     if(v>best)best=v,from=u;
    }
    if(best<=bad/2)continue;
    dp[code][j]=best-rate*(tokens-out[i])*pin[i]-pressure*w;
    parent[code][j]=from;
   }
  }
  int code=size-1,from=-1;
  double best=bad;
  for(int j=0;j<k;j++)if(n[j]){
   double v=dp[code][j]+link[top[j]][m];
   if(v>best)best=v,from=j;
  }
  if(from>=0)for(int a=m-1;a>=0;a--){
   int j=from;path[a]=list[j][--n[j]];from=parent[code][j];code-=stride[j];
  }
  return best;
 }
 bool apply(State&s,WindowPenalty*w,double price,double pressure,double coin){
  Move x;x.a=l;x.c=r-1;int t=l,b=m,pen=0;ll tokens=0;
  bool changed=false;
  for(int a=0;a<=m;a++){
   int i=a==m?m:path[a];
   unsigned fresh=junction[last[b]][first[i]],old=junction[last[a?a-1:m]][first[a]];
   x.dGi+=int(fresh&524287)-int(old&524287);x.dEi+=int(fresh>>19)-int(old>>19);
   if(a==m)break;
   changed|=i!=a;
   x.dC+=(tokens-(s.PO[cut[i]]-s.PO[l]))*pin[i];
   tokens+=out[i];pen+=charge[i][t];t+=len[i];b=i;
  }
  if(!changed)return false;
  int diff=pen-(w?w->before(x):0);
  if(deltaF(s,x,1,price)+coin<=pressure*diff)return false;
  int q[505],a=l;
  for(int k=0;k<m;k++)for(int j=cut[path[k]];j<cut[path[k]+1];j++)q[a++]=s.p[j];
  copy(q+l,q+r,s.p.begin()+l);s.rebuild(l,r-1);
  s.cost+=x.dC;s.Gi+=x.dGi;s.Ei+=x.dEi;s.syncGE();
  if(w)w->update(s,x,diff);
  if(!w||!w->total)offerBest(s);
  return true;
 }
 bool drive(State&s,WindowPenalty*w,RNG&gen,double price,double pressure,double temperature){
  choose(s,gen);
  if(!prepare(s,w,temperature*temp,gen.next()))return false;
  if(search(price,pressure)<=bad/2)return false;
  return apply(s,w,price,pressure,temperature*coins[gen.next()&4095]);
 }
} weave;
