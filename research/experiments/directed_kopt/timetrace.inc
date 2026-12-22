// Instrumentation for generated profiles only. Accumulate actual, unpriced
// progress and work of each root type. Sample the clock on 1/32 attempts.
struct WhereTime{
 struct Sum{
  long launches=0,calls=0,turns=0,moved=0,won=0,news=0,extra=0,ns=0;
  double net=0.,up=0.,record=0.;
 };
 Sum a[10][12];long serial=0;
 static long now(){return chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now().time_since_epoch()).count();}
 struct Measure{
  WhereTime& t;
  const State& s;
  int stage,root;
  long call=0,turn=0,moved=0,extra=0,start=0;
  double rec,inv;ll bill,gi,ei;
  Measure(WhereTime& p,const State& x,long i,int cat,double frac):t(p),s(x),stage(min(9,(int)(frac*10))),root(cat),rec(BEST_F),inv(x.invQG),bill(x.cost),gi(x.Gi),ei(x.Ei){
   // The permutation sample is independent of the search RNG.
   if((uint32_t(++p.serial*2654435761u)>>27)==0)start=now();
  }
  ~Measure(){
   Sum& v=t.a[stage][root];
   if(start)v.ns+=now()-start;
   ++v.launches;v.calls+=call;v.turns+=turn;v.moved+=moved;v.extra+=extra;
   if(s.cost!=bill||s.Gi!=gi||s.Ei!=ei){
    ++v.won;
    double progress=log1p((s.Gi-gi)*.001*inv)-(s.cost-bill)*INV_B-(s.Ei-ei)*2.e-6;
    v.net+=progress;v.up+=max(0.,progress);
    if(BEST_F>rec+1e-12)++v.news,v.record+=BEST_F-rec;
   }
   live=nullptr;
  }
 };
 static inline Measure* live;
 void print(int m){
  for(int i=0;i<10;i++)for(int h=0;h<12;h++){
   auto &v=a[i][h];if(v.launches)
    fprintf(stderr,"task %d %d %ld %ld %ld %ld %ld %ld %ld %ld %.11g %.11g %.11g\n",i,h,v.launches,v.calls,v.turns,v.moved,v.won,v.news,v.extra,v.ns,v.net,v.up,v.record);
  }
 }
} locationStats;
