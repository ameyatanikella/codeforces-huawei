from build import *
def rprof(z):
 z=replace(z,'static inline void turn(State&',r'''
struct CostStudy {
 struct Counts{
  ll n, ok, ms, inc, op, len, visits, pass, joins, high, undo, state, val, tried;
  double gain,better,lift;
 } c[4][14]{};
 int seg=0;
 bool active=false;
 using Tick=chrono::steady_clock;
 static ll now(){return chrono::duration_cast<chrono::nanoseconds>(Tick::now().time_since_epoch()).count();}
 struct Burst{
  Counts *t=nullptr;
  const State &s;ll old,base;
  double pre,prev;const long &a;
  Burst(const State&r,const long&n):s(r),a(n){}
  void begin(Counts&b){t=&b;old=a;pre=s.F();prev=BEST_F;base=now();}
  ~Burst(){
   if(!t)return;
   auto &x=*t; x.ms+=now()-base;x.n++;x.ok+=a-old;
   x.inc+=BEST_F>prev;x.better+=max(0.,BEST_F-prev);
   if(a!=old){double y=s.F()-pre;x.gain+=y;x.lift+=max(0.,y);}
  }
 };
 Counts &at(int i){return c[seg][i];}
 void finish(){
  for(int i=0;i<4;i++)for(int j=0;j<14;j++){
   auto &x=c[i][j];
   if(x.n||x.op)fprintf(stderr,"%d %d %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %.10g %.10g %.10g\n",i,j,x.n,x.ok,x.ms,x.inc,x.op,x.len,x.visits,x.pass,x.joins,x.high,x.undo,x.state,x.val,x.tried,x.gain,x.better,x.lift);
  }
 }
} study;
static inline void turn(State&''')
 z=replace(z,' int old=w.before(m);\n oldKey', ' int old=w.before(m);\n oldKey')
 z=replace(z,' turn(s,w,m,v);room-', ''' auto &r=study.at(depth==prevDepth?9:(prevDepth-depth<=3?10:11));
 ll begin=study.active?study.now():0;
 turn(s,w,m,v);
 if(study.active){r.ms+=study.now()-begin;r.op++;r.len+=m.c+1-m.a;}
 room-''')
 z=replace(z,'    if(k==a||k==b)continue;', '    if(k==a||k==b)continue; if(study.active)r.visits++;')
 z=replace(z,'    int xk=k?', '    if(study.active)r.pass++;int xk=k?')
 z=replace(z,'   int p=w.delta(s,h,d,', '   if(study.active)r.joins++;int p=w.delta(s,h,d,')
 z=replace(z,'   double val=room+deltaF', '   if(study.active)r.high++; double val=room+deltaF')
 z=replace(z,'   if(gain<=bound)continue;', '   if(gain<=bound)continue; if(study.active)r.val++;')
 z=replace(z,'   if(ix<=prevDepth)continue;', '   if(ix<=prevDepth)continue;if(study.active)r.state++;')
 z=replace(z,'    reply.write(reply.record', '    if(study.active)r.ok++;reply.write(reply.record')
 z=replace(z,'    if(gain>best){\n     if(branch)', '    if(study.active)r.tried++;if(gain>best){\n     if(branch)')
 z=replace(z,' turn(s,w,inv,-v);cell=', ''' begin=study.active?study.now():0;
 turn(s,w,inv,-v);
 if(study.active){r.ms+=study.now()-begin;r.undo++;} cell=''')
 z=replace(z,' for(;;iters++){\n  if((iters&255)==0){', ''' RNG measuring(49826752);
 for(;;iters++){
  study.active=(measuring.next()>>59)==0;
  if((iters&255)==0){
   study.seg=min(3,int(fraction*4));
   CostStudy::Burst mt(s,accepted);if(study.active)mt.begin(study.at(0));''')
 z=replace(z,'  extension=recovery/invT;\n  Move m;', '''  extension=recovery/invT;
  CostStudy::Burst event0(s,accepted);int which=4;
  if(study.active){
   which=(iters%GRate==0)?1:(rng.s>>60)<(unsigned)mode?2:int(rng.s>>60)>=mode+fq?5:(int)(rng.s>>48&15)<chance?3:4;
   event0.begin(study.at(which));
  }
  Move m;''')
 z=replace(z,'   auto rescue=[&](double bump){', '''   auto rescue=[&](double bump){
    CostStudy::Burst e1(s,accepted);if(study.active)e1.begin(study.at(6));''')
 z=replace(z,'     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){', '''     CostStudy::Burst e2(s,accepted);if(study.active)e2.begin(study.at(7));
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){''')
 z=replace(z,' fputs(buf.c_str(),stdout);',' study.finish();fputs(buf.c_str(),stdout);')
 return z
if __name__=='__main__':compile_one('rprof',rprof(kagu()))
