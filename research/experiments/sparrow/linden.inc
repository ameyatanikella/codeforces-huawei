// Exact insertion and ordering of up to eight movable fragments.
// The other fragments stay in relative order. Distinct mobile pieces
// can be inserted into one gap. At (i,S), the prefix length and sum
// of preceding output are known, so only its final piece remains to
// be remembered. The DP uses the current marginal price of gain.
// Recheck the real logarithmic objective and budget before updating.
struct Linden {
 static constexpr int K=8,M=1<<K,L=505;
 static constexpr double minus=-1.e24;
 struct Block{
  int l,r,first,last,len,left,right,need,release;
  ll out,pay;
 };
 Block blocks[L];
 int h,n,used[L],map[L],start[L],stop[L],mobile[L],anchor[L];
 int mlen[M],flen[L],limit=0,calls=0,attempts=0;
 ll mout[M],fout[L];
 int order[L],value[L],bestOrder[L];
 unsigned char trace[L][M][K+1];
 double dp[M][K+1],another[M];
 unsigned present[M];
 double posFee[2][K+1][K+1];
 int mode=0,period=0,count=0,width=0,scheme=0,spread=0,kmax=0;
 ll reached=0,edges=0,full=0,proposals=0,better=0,adopted=0,legal=0,deep=0,verified=0,brute=0,skips=0,combined=0;
 double spent=0,ratio=0,strength=0,noise=0,fee=0,rate=0,inv=0,from=0,till=0,gain=0,raw=0;
 bool soft=false,inspect=false;
 RNG rng{883145970011ULL};
 void init(double tl){
  mode=atoi(envs("MODE","0"));
  int sizes=(mode&15)>=12?0:mode;
  count=sizes&1?3:sizes&2?5:sizes&4?7:sizes&8?8:4;
  width=mode&16?1:mode&32?4:mode&64?7:2;
  scheme=(mode>>7)&3;
  spread=mode&512?0:mode&1024?2:mode&2048?7:4;
  kmax=mode&4096?2:mode&8192?9:5;
  period=mode&16384?16384:mode&32768?131072:65536;
  from=mode&65536?.29:mode&131072?.83:.585;
  till=mode&262144?.815:.975;
  ratio=tl*(mode&524288?.113:mode&1048576?.019:.051);
  strength=mode&2097152?.0:mode&4194304?.81:.39;
  noise=mode&8388608?.0:mode&16777216?.22:.076;
  inspect=mode&33554432;
 }
 void show(long it,long ac){
  fprintf(stderr,"linden %d %ld %ld %d %d %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %.7f %.9f %.9f\n",mode,it,ac,calls,attempts,reached,edges,full,proposals,better,adopted,legal,deep,combined,verified,brute,skips,spent,gain,raw);
 }
 double link(int u,int v)const{
  unsigned j=junction[u][v];
  return inv*(j&524287)-.000002*(j>>19);
 }
 int a(const State&s,int i)const{return i?s.p[i-1]:N;}
 int b(const State&s,int i)const{return i<N?s.p[i]:N;}
 void mark(int i){
  if(i>0&&i<N)anchor[i]=1;
 }
 // Choose a small piece to bridge an opening in the current route.
 // Once removed, that piece leaves another opening. Choose a cluster
 // by continuing through that new gap or returning to a previous one.
 bool sample(const State&s){
  fill_n(used,N,0);fill_n(anchor,N+1,0);h=0;
  int gap=1+rng.range(N-1);
  if(BADN&&!(mode&67108864)&&rng.range(3)!=0)gap=min(N-1,s.pos[BADA[rng.range(BADN)]]+1);
  mark(gap);
  int l=gap,r=gap;
  double unit=.001+38*min(.01,s.invQG);
  for(int t=0;t<count;t++){
   if(scheme==3||((mode&134217728)&&t&&rng.range(3)==0)){
    l=r=1+rng.range(N-1);
    if(BADN&&rng.range(2))l=r=min(N-1,s.pos[BADA[rng.range(BADN)]]+1);
   }
   if(t&&scheme==1&&rng.range(2)){int q=rng.range(t);l=start[q];r=stop[q];}
   int x=a(s,l),y=b(s,r),best=-1,end=-1;
   double high=minus;
   auto offer=[&](int i,int len,bool front){
    if(i<0||i>=N)return;
    int left=front?i:i+1-len,right=front?i+len:i+1;
    if(left<0||right>N||(left<=r&&right>=l))return;
    if((left&&used[left-1])||(right<N&&used[right]))return;
    for(int k=left;k<right;k++)if(used[k])return;
    int u=s.p[left],v=s.p[right-1],p=a(s,left),q=b(s,right);
    int d=left<l?l-len:l;
    int pain=WindowPenalty::distance(u,d)+WindowPenalty::distance(v,d+len-1);
    ll delta=(s.PO[l]-s.PO[left])*(s.PP[right]-s.PP[left])-(s.PP[l]-s.PP[left])*(s.PO[right]-s.PO[left]);
    double joined=link(x,u)+link(v,y),back=link(p,q);
    double loss=link(p,u)+link(v,q);
    double score=joined-loss+strength*back-delta*rate;
    score-=unit*min(1.3,.076*pain);
    score+=noise*unit*shock[rng.next()&65535];
    if(mode&268435456)score=rng.uni();
    if(score>high)high=score,best=left,end=right;
   };
   if(scheme==2){
    for(int trial=0;trial<8;trial++)offer(rng.range(N),1+rng.range(width),true);
   }else{
    if(x!=N)for(int j=0;j<min(PREFN[x],kmax);j++){
     int i=s.pos[PREF[x*24+j]&65535];
     offer(i,1,true);
     if(width>1)offer(i,2+rng.range(width-1),true);
    }
    if(y!=N)for(int j=0;j<min(nr[y],kmax);j++){
     int i=s.pos[invQ[y][j]];
     offer(i,1,false);
     if(width>1)offer(i,2+rng.range(width-1),false);
    }
    if(recent.count>2&&!(mode&536870912)){
     for(int j=0;j<4;j++){
      int q=rng.range(recent.count);
      if(x!=N&&recent.next[x][q]>=0)offer(s.pos[recent.next[x][q]],1+rng.range(width),true);
      if(y!=N&&chronicle.parent[y][q]>=0)offer(s.pos[chronicle.parent[y][q]],1+rng.range(width),false);
     }
    }
   }
   for(int k=0;k<12&&best<0;k++)offer(rng.range(N),1+rng.range(width),true);
   if(best<0)break;
   l=best;r=end;
   start[h]=l;stop[h]=r;
   for(int k=l;k<r;k++)used[k]=h+1;
   mark(l);mark(r);
   int u=s.p[l],v=s.p[r-1];
   for(int j=0;j<min(PREFN[v],spread);j++)mark(s.pos[PREF[v*24+j]&65535]);
   for(int j=0;j<min(nr[u],spread);j++)mark(s.pos[invQ[u][j]]+1);
   h++;
  }
  return h>=2;
 }
 void make(const State&s,int id,int l,int r){
  Block&q=blocks[id];q={};
  q.l=l;q.r=r;q.first=s.p[l];q.last=s.p[r-1];q.len=r-l;
  q.out=s.PO[r]-s.PO[l];q.pay=s.PP[r]-s.PP[l];
  q.right=N-q.len;
  for(int k=l;k<r;k++){
   int u=s.p[k];map[u]=id;
   q.left=max(q.left,lo[u]-(k-l));q.right=min(q.right,hi[u]-(k-l));
  }
 }
 void layout(const State&s){
  n=0;flen[0]=0;fout[0]=0;
  for(int j=0;j<h;j++)make(s,j,start[j],stop[j]);
  for(int i=0;i<N;){
   if(used[i]){i=stop[used[i]-1];continue;}
   int j=i+1;
   while(j<N&&!used[j]&&!anchor[j]&&!(mode&1073741824))j++;
   make(s,h+n,i,j);
   flen[n+1]=flen[n]+j-i;fout[n+1]=fout[n]+blocks[h+n].out;
   i=j;++n;
  }
  for(int i=0;i<h+n;i++){
   Block&q=blocks[i];
   for(int k=q.l;k<q.r;k++)for(int v:pred[s.p[k]]){
    int j=map[v];if(i==j)continue;
    if(j<h)q.need|=1<<j;
    else q.release=max(q.release,j-h+1);
   }
  }
  limit=1<<h;mlen[0]=0;mout[0]=0;
  for(int k=1;k<limit;k++){
   int j=__builtin_ctz(unsigned(k)),t=k&(k-1);
   mlen[k]=mlen[t]+blocks[j].len;
   mout[k]=mout[t]+blocks[j].out;
  }
  if(flen[n]+mlen[limit-1]!=N||fout[n]+mout[limit-1]!=s.PO[N])abort();
 }
 int charge(const State&s,const WindowPenalty&w,const Block&q,int pos)const{
  if(pos>=q.left&&pos<=q.right)return 0;
  if(!soft||pos<q.left-8||pos>q.right+8)return -1;
  int cost=0;
  for(int k=q.l;k<q.r;k++){
   int u=s.p[k];
   int d=WindowPenalty::distance(u,pos+k-q.l);if(d>8)return -1;
   cost+=w.multiplier[u]*d;
  }
  return cost;
 }
 // Each possible last fragment in (i,mask) has a unique predecessor
 // row. A single maximization over the previous last fragment sets it.
 double solve(const State&s,const WindowPenalty&w,double deadline){
  int all=limit-1;
  double st[K+1][K+1]={};
  for(int i=0;i<h;i++)for(int j=0;j<h;j++)st[i][j]=link(blocks[i].last,blocks[j].first);
  double best=minus;
  int last=-1;
  for(int m=0;m<limit;m++)another[m]=minus;
  another[0]=0;
  int penalty[8*7+1];
  for(int i=0;i<=n;i++){
   if(!(i&7)&&elapsed()>deadline)return minus;
   int prior=i?blocks[h+i-1].last:N;
   for(int j=0;j<h;j++)st[h][j]=link(prior,blocks[j].first);
   if(i<n){
    const Block &q=blocks[h+i];
    for(int k=0;k<=mlen[all];k++)penalty[k]=charge(s,w,q,flen[i]+k);
    for(int j=0;j<=h;j++)st[j][h]=link(j<h?blocks[j].last:prior,q.first);
   }
   for(int m=0;m<limit;m++){
    present[m]=another[m]>minus/2?1u<<h:0;
    dp[m][h]=another[m];another[m]=minus;
   }
   for(int m=0;m<limit;m++){
    unsigned ok=present[m];if(!ok)continue;
    ++reached;
    if(i==n&&m==all){
     for(int k=ok;k;k&=k-1){
      int x=__builtin_ctz(k);
      if(dp[m][x]>best)best=dp[m][x],last=x;
     }
     break;
    }
    ll out=fout[i]+mout[m];int pos=flen[i]+mlen[m];
    unsigned left=(all^m)|(i<n?1<<h:0);
    for(;left;left&=left-1){
     int j=__builtin_ctz(left);
     const Block&q=blocks[j<h?j:h+i];
     if(i<q.release||(q.need&~m))continue;
     int tax=j==h?penalty[mlen[m]]:charge(s,w,q,pos);
     if(tax<0)continue;
     double f=minus;int arg=-1;
     for(int k=ok;k;k&=k-1){
      int x=__builtin_ctz(k);
      double v=dp[m][x]+st[x][j];
      if(v>f)f=v,arg=x;
     }
     ++edges;
     double result=f-rate*double(out*q.pay)-fee*tax;
     if(j<h){
      int mask=m|(1<<j);
      dp[mask][j]=result;present[mask]|=1u<<j;
      trace[i][mask][j]=arg;
     }else{
      another[m]=result;
      trace[i+1][m][h]=arg;
     }
    }
   }
  }
  if(last<0)return minus;
  int m=all,k=n;limit=all+1;
  for(int q=h+n-1;q>=0;q--){
   int prev=trace[k][m][last];
   if(last==h){if(!k)abort();order[q]=h+--k;}
   else{
    if(last<0||last>=h||!(m>>last&1))abort();
    order[q]=last;m^=1<<last;
   }
   last=prev;
  }
  if(m||k||last!=h)abort();
  full++;
  return best;
 }
 double verifyLayout(const State&s,const WindowPenalty&w,int*seq,int *answer){
  int pos=0,last=N,seen[L]={},where[L];
  ll out=0;double val=0;
  for(int k=0;k<n+h;k++){
   int j=seq[k];
   if(j<0||j>=n+h||seen[j]++)abort();
   auto&q=blocks[j];
   val+=link(last,q.first);last=q.last;
   val-=double(out*q.pay)*rate;out+=q.out;
   for(int a=q.l;a<q.r;a++){
    int u=s.p[a];
    int cost=w.distance(u,pos);if(cost>(soft?8:0))return minus;
    val-=fee*cost*w.multiplier[u];
    where[u]=pos;answer[pos++]=u;
   }
  }
  if(pos!=N)abort();
  for(int u=0;u<N;u++)for(int v:succ[u])if(where[u]>=where[v])return minus;
  return val;
 }
 double checkSmall(const State&s,const WindowPenalty&w,int i,int m,int k){
  if(i==n&&m==limit-1){
   ++brute;int v[L];return verifyLayout(s,w,bestOrder,v);
  }
  double best=minus;
  if(i<n){
   bestOrder[k]=h+i;
   best=checkSmall(s,w,i+1,m,k+1);
  }
  for(int j=0;j<h;j++)if(!(m>>j&1)){
   bestOrder[k]=j;
   best=max(best,checkSmall(s,w,i,m|(1<<j),k+1));
  }
  return best;
 }
 bool optimize(State&s,WindowPenalty&w,double price,double pressure,double heat,double deadline){
  inv=s.invQG*.001;rate=price*INV_B;fee=pressure;
  soft=w.total||pressure>0;
  if(!sample(s))return false;
  layout(s);attempts++;
  double answer=solve(s,w,deadline);
  if(answer<minus/2){++skips;return false;}
  int candidate[L];
  double check=verifyLayout(s,w,order,candidate);
  if(abs(answer-check)>1.e-7)abort();
  if(inspect){
   ++verified;
   double factorial=1.;
   for(int i=n+1;i<=n+h;i++)factorial*=i;
   if(factorial<=2000&&abs(checkSmall(s,w,0,0,0)-answer)>1.e-7)abort();
  }
  if(equal(s.p.begin(),s.p.end(),candidate))return false;
  ++proposals;
  int pay=0,moved=0,joins=0;
  for(int i=0;i<N;i++){
   int u=candidate[i];
   pay+=w.multiplier[u]*w.distance(u,i);
   if(i!=s.pos[u]&&map[u]<h&&blocks[map[u]].first==u)++moved;
  }
  for(int j=1;j<h+n;j++)joins+=order[j]<h&&order[j-1]<h;
  double before=s.F();State next;next.init(vector<int>(candidate,candidate+N));
  if(inspect){
   double fixed=0;
   for(int j=0;j<h+n;j++){
    auto&g=blocks[j];ll cost=0;
    for(int k=g.l;k<g.r;k++){
     cost+=(s.PO[k]-s.PO[g.l])*PIN[s.p[k]];
     if(k>g.l)fixed+=link(s.p[k-1],s.p[k]);
    }
    fixed-=cost*rate;
   }
   double ref=next.Gi*inv-.000002*next.Ei-(next.cost-anchorCost)*rate-pay*fee;
   if(abs(answer+fixed-ref)>1.e-7)abort();
  }
  if(next.cost>B)return false;
  double net0=next.F()-before;
  double net1=net0-(price-1.)*INV_B*(next.cost-s.cost)-(pay-w.total)*fee;
  better+=net1>1.e-12;
  if(!pay&&next.F()>BEST_F+1.e-12){
   if(!validOrder(next.p))abort();
   offerBest(next);
  }
  if(net1+heat<=1.e-12)return false;
  if(heat>0&&tide.at-tide.full[tide.index(next.cost,next.Gi,next.Ei)]<=32)return false;
  if(!pay&&!validOrder(next.p))abort();
  s=std::move(next);
  w.init(s);w.prefix[0]=0;
  for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  w.total=w.prefix[N];if(w.total!=pay)abort();
  tide.record(s);
  ++adopted;legal+=pay==0;deep+=moved>=2;combined+=joins>0;
  gain+=net1;raw+=net0;
  return true;
 }
 bool go(State&s,WindowPenalty&w,double frac,double deadline,double price,double pressure,double temp){
  if(!mode||frac<from||frac>=till||spent>=ratio*(.12+(frac-from)/(till-from)))return false;
  double t=elapsed();if(t+.024>deadline)return false;
  ++calls;
  double heat=coins[rng.next()&4095]*temp*((mode&15)==13?0.:.58);
  bool moved=optimize(s,w,price,pressure,heat,deadline-.008);
  spent+=elapsed()-t;
  return moved;
 }
 void offline(State&s,double duration){
  double deadline=elapsed()+duration;
  rent=.05;prior=.06;
  for(int i=0;i<N;i++){rerank(s,i);fillQ(i,13);}
  WindowPenalty w;
  fill_n(w.multiplier,N,4);w.init(s);w.prefix[0]=0;
  for(int k=0;k<N;k++)if(w.D[k])abort();
  fill_n(w.prefix,N+1,0);
  BEST=s;BEST_F=s.F();
  int ct=0;
  while(elapsed()<deadline){
   if(!(ct&31)){refreshValues(s);refreshBad(s);}
   if((ct&7)==0)for(int i=ct/8%8;i<N;i+=8){rerank(s,i);fillQ(i,13);}
   ++ct;
   if(inspect&&ct%5==1){
    int cnt=count,sp=spread;count=2+rng.range(2);spread=0;
    optimize(s,w,1.,0.,0.,deadline);
    count=cnt;spread=sp;
   }else optimize(s,w,1.,0.,0.,deadline);
  }
  calls=ct;spent=elapsed()-(deadline-duration);show(ct,adopted);
 }
} linden;
