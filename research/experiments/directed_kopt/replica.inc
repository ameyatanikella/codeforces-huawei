// Two active routes share the proposal pool. Each keeps its own last
// neighbors and displacement history. At an exchange both are repriced
// with the same cost, link and window adjustments, including after reversal.
struct Replica{
 int plan=0;
 long trials=0,swaps=0,taken=0,audits=0;
 bool active=false,warm=false,rev=false;
 State away;
 Drift memory;
 int history[505];
 int pace()const{return plan&8?8192:plan&16?131072:32768;}
 double first()const{return plan&1?.07:plan&2?.43:.235;}
 double last()const{return plan&4?.64:.899;}
 double spread()const{return plan&32?.045:plan&64?.195:.096;}
 double rate()const{return !active?1.:1.+spread()*(warm?-1.:1.);}
 void verify(const State&s,const WindowPenalty&w){
  if(!(plan&65536))return;
  ++audits;
  ll a,b;fullGEi(s.p,a,b);
  if(a!=s.Gi||b!=s.Ei||fullCost(s.p)!=s.cost)abort();
  int v=0;
  for(int k=0;k<N;k++){
   int u=s.p[k];if(s.pos[u]!=k||w.distance(u,k)>8)abort();
   for(int y:pred[u])if(s.pos[y]>=k)abort();
   v+=w.multiplier[u]*w.distance(u,k);
   if(w.total&&v!=w.prefix[k+1])abort();
  }
  if(v!=w.total)abort();
 }
 void step(State&s,WindowPenalty&w,int*h,double frac,RNG&r,double invT,double price,double pressure){
  if(frac<first()||(!active&&frac>=last()))return;
  if(!active){
   away=s;memory=drift;rev=mirrored;
   copy_n(h,N,history);active=true;
   return;
  }
  verify(s,w);
  if(rev!=mirrored){
   reverse(away.p.begin(),away.p.end());away.rebuild(0,N-1);
   auto flip=[](auto row){
    int a[505];fill_n(a,N,-1);
    for(int u=0;u<N;u++)if(row[u]>=0)a[row[u]]=u;
    copy_n(a,N,row);
   };
   flip(history);for(int i=0;i<min(memory.at,15);i++)flip(memory.lag[i]);
   rev=mirrored;
  }
  bool finish=frac>=last(),other=true;
  if(warm||finish){
   auto merit=[&](const State&q){
    double x=q.F()-(price-1)*q.cost*INV_B;
    if(!(plan&128)&&relief.strength)
     for(int i=1;i<N;i++)x+=relief.rebate[q.p[i-1]][q.p[i]];
    if(!w.freeAll)for(int i=0;i<N;i++)x-=pressure*w.multiplier[q.p[i]]*w.distance(q.p[i],i);
    return x;
   };
   double delta=merit(s)-merit(away);
   ++trials;
   if(delta>0)++taken;
   bool keep=finish||plan&256?delta>0:!(plan&512)&&delta*2*spread()*invT+coins[r.next()&4095]>0;
   if(keep)++swaps,other=false;
  }
  if(finish)active=warm=false;
  else warm=!warm;
  if(!other)return;
  swap(s,away);swap(drift,memory);swap_ranges(h,h+N,history);
  if(!w.freeAll){
   w.init(s);w.prefix[0]=0;
   for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
   w.total=w.prefix[N];
  }
  for(int i=0;i<N;i++){
   int u=s.p[i];flow.prev[u]=i+1<N?s.p[i+1]:N;flow.place[u]=i;
  }
  tide.record(s);refreshBad(s);
  if(!w.total)offerBest(s);
  verify(s,w);
 }
} replica;
