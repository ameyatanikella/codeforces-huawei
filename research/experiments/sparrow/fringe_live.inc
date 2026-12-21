// Draw the second order from snapshots in the same search. Independent
// priorities set the sampling times and do not consume the primary RNG.
struct FringeLive{
 int mode=0,period=0,size=0,samples=0;
 RNG chooser{579242991250ULL};
 double start=.2,end=.966,spent=0,limit=0;
 int attempts=0,hybrids=0,legal=0,used=0,better=0,partial=0,beats=0;
 double improvement=0,volume=0;
 int16_t path[64][505];
 void init(double stop){
  mode=atoi(envs("MODE","0"));
  period=(mode&1?8192:mode&2?131072:32768);
  size=(mode&4?8:mode&8?64:32);
  start=(mode&16?.056:mode&32?.516:mode&64?.721:.213);
  end=(mode&128?.694:mode&256?.858:.969);
  limit=(mode&512?.129:.054)*stop;
 }
 void show(long it,long ac){
  fprintf(stderr,"fringe %ld %ld %d %d %d %d %d %d %d %.8f %.6f %.3f\n",it,ac,attempts,hybrids,legal,used,better,partial,beats,improvement,spent,volume);
 }
 bool tryit(State&s,WindowPenalty&w,double f,long it,double price,double pressure,double temp){
  if(f>end||spent>=limit)return false;
  if(!(it&16383)){
   int t=samples++%size;
   for(int k=0;k<N;k++)path[t][mirrored?N-1-k:k]=s.p[k];
  }
  if((it&(period-1))||f<start||samples<2)return false;
  int d=min(size,samples),h=chooser.range(d-1)+1;
  if(mode&1024)h=1;
  if(mode&2048)h=d-1;
  bool hard=mode&4096;
  int t=(samples-1-h)%size;
  vector<int> v(N);
  if((mode&8192)&&!BEST.p.empty())v=BEST.p;
  else if((mode&16384)&&net.n)copy_n(net.p[chooser.range(net.n)],N,v.begin());
  else for(int k=0;k<N;k++)v[k]=path[t][mirrored?N-1-k:k];
  if(v==s.p)return false;
  bool backwards=(mode&65536)?false:(mode&131072)?true:bool(chooser.next()&1);
  vector<int> ans;
  double ts=elapsed();
  double rate=mode&262144?1.:price;
  if(mode&524288)rate*=.79+.43*chooser.uni();
  double slope=s.invQG;
  if(mode&1048576)slope*=.87+.26*chooser.uni();
  ++attempts;
  fringe.solve(s.p,v,slope,rate,backwards,ans,hard?0.:pressure*4.);
  spent+=elapsed()-ts;
  if(ans.empty()||ans==s.p)return false;
  hybrids+=int(ans!=v);
  if(ans==v&&!(mode&2097152))return false;
  int penalty=0;
  for(int i=0;i<N;i++){
   int u=ans[i];
   penalty+=WindowPenalty::distance(u,i)*w.multiplier[u];
  }
  if((mode&32768)&&!penalty&&!validOrder(ans))abort();
  State z;z.init(ans);
  if(z.cost>B)return false;
  ++legal;
  double growth=z.F()-s.F()-(price-1.)*INV_B*(z.cost-s.cost)+pressure*(w.total-penalty);
  bool up=!penalty&&z.F()>BEST_F+1.e-12;
  if(!penalty)offerBest(z);
  beats+=int(up);
  double draw=0.;
  if(mode&4194304)draw=coins[chooser.next()&4095]*temp;
  if(mode&8388608)draw=3.*coins[chooser.next()&4095]*temp;
  if(growth+draw<=1.e-12||(mode&16777216))return false;
  if(mode&33554432){
   for(int k=0;k<N;k++){
    int u=ans[k];
    for(int v:succ[u])if(z.pos[v]<=k)abort();
   }
  }
  int n=0;
  for(int k=0;k+1<N;k++)n+=s.at(s.pos[ans[k]]+1)!=ans[k+1];
  volume+=n;
  ++used;better+=growth>0;partial+=penalty!=0;improvement+=growth;
  s=std::move(z);w.init(s);w.total=penalty;
  if(penalty)for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  tide.record(s);
  return true;
 }
} fringeLive;
