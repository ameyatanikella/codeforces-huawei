// Maintain one alternating path in the assignment of arc heads to tails.
// Installed links stay fixed. The missing pair is virtual. Its connection
// can split the route into components until the exchange closes.
HX
struct Orbit{
 static constexpr int L=505;
 Near q;
 int next[L],sorted[L],node[L],label[L],path[L],used[L],plan=0;
 int count,depth,width,parts,cap,epoch=0;
 int gain,risk,root,last;
 bool reverse=false,initDone=false,direction=false;
 double rebate,invTemp,pressure,price,unit,stopTime,heat,best;
 long long starts=0,attempts=0,tries=0,passed=0,got[6]={},deep=0,subs[6]={};
 double spent=0;
 vector<int> proposal;
 RNG*rng;
 State*s;
 WindowPenalty*win;
 int tail(int k)const{return k?s->p[k-1]:N;}
 int head(int k)const{return k<N?s->p[k]:N;}
 double credit(int u,int v)const{return relief.strength?relief.rebate[u][v]:0;}
 void add(int x,int y,int sign){
  int u=tail(x),a=head(x),b=head(y);
  uint32_t p=junction[u][b],t=junction[u][a];
  gain+=sign*(int(p&524287)-int(t&524287));
  risk+=sign*(int(p>>19)-int(t>>19));
  rebate+=sign*(credit(u,b)-credit(u,a));
 }
 int hole()const{return reverse?root:last;}
 int target()const{return reverse?last:root;}
 void push(int y){
  used[y]=epoch;path[count++]=y;
  if(reverse){next[y]=last;add(y,last,1);}
  else{next[last]=y;add(last,y,1);}
  last=y;
 }
 void pop(){
  used[last]=0;
  int h=path[--count-1];
  if(reverse)add(last,h,-1);
  else add(h,last,-1);
  last=h;
 }
 int labelCover(){
  next[hole()]=target();
  int n=0;
  for(int j=0;j<count;j++){
   int v=path[j],k=n++;
   while(k&&sorted[k-1]>v)sorted[k]=sorted[k-1],--k;
   sorted[k]=v;label[v]=-1;
  }
  for(int j=0;j<n;j++)node[sorted[j]]=sorted[j==n-1?0:j+1];
  int p=0;
  for(int j=0;j<n;j++){
   int u=sorted[j];
   if(label[u]!=-1)continue;
   int v=u;
   do{label[v]=p;v=node[next[v]];}while(v!=u);
   ++p;
  }
  ++subs[min(5,p)];return p;
 }
 int component(int y)const{
  int j=0;while(j<count&&sorted[j]<y)++j;
  return label[sorted[j==count?0:j]];
 }
 // Scan only slices that moved. On a possible acceptance the full DAG
 // is checked. Prefixes make each slice's price change constant time.
 bool verify(){
  ++tries;
  add(hole(),target(),1);
  int dg=gain,dr=risk;
  double raw=dg*.001*s->invQG-dr*.000002+rebate;
  add(hole(),target(),-1);
  if(raw+min(.7*unit,pressure*win->total)+1.4*unit<best)return false;
  ll context=s->PO[sorted[0]],delta=0;
  int offset=sorted[0],v=sorted[0],penalty=0;
  int a[112],b[112],n=0;
  while(next[v]!=sorted[count-1]){
   int i=next[v],j=node[i];
   int sh=offset-i;
   if(!win->freeAll&&sh&&(win->HIK[i]+sh>8||win->LOK[i]-sh>8))return false;
   a[n]=i;b[n++]=j;
   delta+=(context-s->PO[i])*(s->PP[j]-s->PP[i]);
   context+=s->PO[j]-s->PO[i];offset+=j-i;v=j;
  }
  if(n!=count-1||s->cost+delta>B)return false;
  double merit=raw-delta*INV_B*price;
  if(merit+pressure*win->total<=best)return false;
  if(!win->freeAll){
   offset=sorted[0];
   int seen=win->total?win->prefix[sorted[count-1]]-win->prefix[sorted[0]]:0;
   penalty=-seen;
   auto reject=[&](int p){return merit-pressure*p<=best;};
   for(int k=0;k<n;k++){
    if(!win->run(a[k],b[k]-1,offset-a[k],penalty,reject))return false;
    offset+=b[k]-a[k];
   }
  }
  merit+=dlogqFast(s->G,s->invQG,.001*dg)-dg*.001*s->invQG-pressure*penalty;
  if(merit<=best||tide.avoid(*s,Move{0,0,0,0,dg,dr,0,delta},merit))return false;
  int place[L];copy_n(s->pos.data(),N,place);
  offset=sorted[0];
  for(int k=0;k<n;k++)for(int i=a[k];i<b[k];i++)place[s->p[i]]=offset++;
  for(int k=sorted[0];k<sorted[count-1];k++){
   int u=s->p[k];for(int z:pred[u])if(place[z]>=place[u])return false;
  }
  ++passed;
  best=merit;proposal=s->p;
  for(int k=sorted[0];k<sorted[count-1];k++)proposal[place[s->p[k]]]=s->p[k];
  deep=max(deep,(long long)count);
  if(plan&65536){
   State y;y.init(proposal);int e=-win->total;double paid=0;
   for(int i=0;i<N;i++){
    int u=y.p[i];int d=win->distance(u,i);
    if(d>8)abort();
    e+=win->multiplier[u]*d;
    if(i)paid+=credit(y.p[i-1],u)-credit(s->p[i-1],s->p[i]);
   }
   if(e!=penalty||y.cost!=s->cost+delta||y.Gi!=s->Gi+dg||y.Ei!=s->Ei+dr||abs(merit-(y.F()-s->F()+paid-e*pressure-(price-1)*delta*INV_B))>1e-9)abort();
  }
  return true;
 }
 bool extend(int forks){
  ++attempts;
  int p=labelCover();
  if(count>2&&p==1&&verify()){
   ++got[min(5,count/2)];return true;
  }
  if(count>=depth||count+p-1>depth)return false;
  int x=hole(),t=target(),u=tail(x),v=head(t);
  int take[3]={-1,-1,-1};double val[3]={-1e30,-1e30,-1e30};
  int span=forks?3:1;
  auto consider=[&](int y){
   if(used[y]==epoch||y==take[0]||y==take[1]||y==take[2])return;
   int a=tail(y),b=head(y);
   int l=reverse?a:u,h=reverse?v:b;
   if(q.cost[l][h]>1e6)return;
   bool join=p>1&&component(y)!=label[x];
   if(!join&&(p>=cap||count+p+1>depth))return;
   double open=q.price(a,b)-q.price(l,h)-.22*q.gap[l][h];
   if(open<-1.45&&!join)return;
   double key=open+heat*rng->uni()+(join?(plan&32?.42:.13):0.);
   if(p==2&&join){
    int c=reverse?u:a,d=reverse?b:v;
    double close=q.price(c,d);
    key-=min(.68,close)*.28;
    if(((plan&64)||close<.67)&&count>=2){
     push(y);int m=labelCover();
     if(m==1&&verify())++got[min(5,count/2)];
     pop();labelCover();
    }
   }
   if(key<=val[span-1])return;
   int j=span-1;
   while(j&&key>val[j-1])val[j]=val[j-1],take[j]=take[j-1],--j;
   take[j]=y;val[j]=key;
  };
  auto&row=reverse?q.prev[v]:q.next[u];
  for(int i=0;i<min(width,row.m);i++){
   int w=row.at[i];
   consider(reverse?(w==N?0:s->pos[w]+1):(w==N?N:s->pos[w]));
  }
  if(p>1){
   for(int k=0;k<min(5,count);k++)for(int d:{-1,1}){
    int y=path[count-1-k]+d;if(y>=0&&y<=N)consider(y);
   }
  }
  if(!proposal.empty())return true;
  for(int j=0;j<span&&take[j]>=0;j++){
   push(take[j]);bool z=extend(forks?forks-1:0);pop();if(z)return true;
  }
  return false;
 }
 int active(State&state,WindowPenalty&w,RNG&r,double frac,double temp,double cost,double penalty,double end){
  if(!plan||state.cost>B||frac<(plan&16?.44:.16)||frac>.915)return 0;
  s=&state;win=&w;rng=&r;invTemp=temp;price=cost;pressure=penalty;stopTime=end;
  if(!initDone||direction!=mirrored){
   q.build(state,8,.55,.14);initDone=true;direction=mirrored;
  }
  unit=q.unit;int wins=0;
  cap=plan&8?2:plan&4?5:3;depth=plan&512?101:23;width=plan&1024?15:7;
  int loops=plan&1?16:plan&2?48:6;
  for(int i=0;i<loops;i++){
   if(!(i&7)&&elapsed()>end)break;
   ++starts;++epoch;
   root=r.range(N+1);for(int j=0;j<((plan&128)?0:2);j++){
    int h=r.range(N+1);
    if(q.gap[tail(h)][head(h)]>q.gap[tail(root)][head(root)])root=h;
   }
   last=root;count=1;path[0]=root;used[root]=epoch;
   reverse=r.range(2);gain=risk=0;rebate=0;
   heat=.12+.35*r.uni();best=-coins[r.next()&4095]*.93/invTemp;
   proposal.clear();
   if(extend(plan&256?2:plan&2048?0:1)){
    state.init(proposal);tide.record(state);
    if(!w.freeAll){w.init(state);for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];w.total=w.prefix[N];}
    if(!w.total)offerBest(state);
    ++wins;
   }
   if((plan&65536)&&(gain||risk||count!=1||abs(rebate)>1e-9))abort();
  }
  return wins;
 }
};
static Orbit orbit;
