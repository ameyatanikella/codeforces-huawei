// Use one common prefix and several independent continuations. The archive
// and global best are shared. Saved permutations use the initial orientation.
struct ForkWalk{
 int plan=0;
 struct Way{
  vector<int> v;
  double heat,control,ema;
  void take(const State&s,double adj,double c,double e){
   v=s.p;if(mirrored)reverse(v.begin(),v.end());
   heat=adj;control=c;ema=e;
  }
  void apply(State&s,WindowPenalty&w,double&adj,double&c,double&e){
   if(mirrored)reverse(v.begin(),v.end());
   s.init(v);
   if(mirrored)reverse(v.begin(),v.end());
   w.init(s);w.prefix[0]=0;
   for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
   w.total=w.prefix[N];
   adj=heat;c=control;e=ema;
  }
 } root,choice;
 int lane=-1,winner=-1;
 double rank=-1e90,started=-1e90;
 long checkpoints=0,checks=0,divergent=0,rawWins=0;
 double first=-1.e90,firstLegal=-1.e90,finalLegal=-1.e90;
 int count()const{return plan&1?3:plan&2?5:2;}
 double begin()const{return plan&4?.31:plan&8?.62:plan&16?.72:plan&32?.54:.445;}
 double end()const{return plan&64?.962:plan&128?.725:plan&256?.78:.854;}
 double front()const{return begin()*(plan&512?.96:plan&1024?.58:.803);}
 double span()const{return (1.-front()-(1.-end())*(plan&2048?1.24:.82))/count();}
 void check(const State&s,const WindowPenalty&w){
  ++checks;ll g,e;fullGEi(s.p,g,e);
  if(g!=s.Gi||e!=s.Ei||s.cost!=fullCost(s.p)||s.cost>B)abort();
  int pay=0;
  for(int i=0;i<N;i++){
   int u=s.p[i];
   if(s.pos[u]!=i||w.distance(u,i)>8)abort();
   for(int x:pred[u])if(s.pos[x]>=i)abort();
   pay+=w.distance(u,i)*w.multiplier[u];
   if(w.total&&w.prefix[i+1]!=pay)abort();
  }
  if(pay!=w.total||!validOrder(BEST.p)||BEST.cost!=fullCost(BEST.p))abort();
 }
 double schedule(double real,State&s,WindowPenalty&w,double&adj,double&control,double&ema,double pressure,bool&jump){
  if(!plan)return real;
  int m=count();
  double a=begin(),b=end(),f=front(),d=span();
  if(real<f)return real*a/f;
  int k=min(m,int((real-f)/d));
  double t=k>=m?b+(real-f-d*m)*(1.-b)/(1.-f-d*m):a+(real-f-d*k)*(b-a)/d;
  if(t>1.)t=1.;
  if(lane<0){
   root.take(s,adj,control,ema);
   started=BEST_F;lane=k;
  }
  if(lane>=m)return t;
  double progress=(real-f)/d-lane;
  if((progress>.885&&!(plan&4096))||k!=lane){
   double r=s.F()-w.total*max(.003*scal,pressure);
   if(plan&8192)r-=w.total*pressure;
   if(r>rank){
    rank=r;choice.take(s,adj,control,ema);
    winner=lane;
   }
   ++checkpoints;
  }
  if(k==lane)return t;
  if(plan&65536)check(s,w);
  if(!lane)first=rank,firstLegal=BEST_F;
  finalLegal=BEST_F;
  if(lane>0){
   rawWins+=rank>first+1.e-12;
   for(int i=0;i<N;i++)divergent+=choice.v[mirrored?N-1-i:i]!=s.p[i];
  }
  lane=k;
  if(k==m&&!(plan&16384)&&BEST_F>=rank){
   choice.take(BEST,adj,control,ema);
   rank=BEST_F;
  }
  if(k==m)choice.apply(s,w,adj,control,ema);
  else if((plan&32768)&&BEST_F>started) {
   Way other;other.take(BEST,root.heat,root.control,root.ema);
   other.apply(s,w,adj,control,ema);
  }else root.apply(s,w,adj,control,ema);
  jump=true;
  if(k<m&&(plan&131072))adj=clamp(adj+.34,-1.8,1.);
  if(plan&65536)check(s,w);
  return t;
 }
} forks;
