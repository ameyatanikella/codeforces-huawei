"""Causal timing study. Redistribute equal physical time between eight
successive parts while retaining every logical phase of the walk."""
from workshop import *
def make(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 h='''struct Timetable{
 int mode=0;
 double duration[8],start[9]={},rate[8];
 DIAG
 void init(){
  if(!mode)return;
  for(int i=0;i<8;i++){
   duration[i]=(mode>>i&1)?1.72:.28;
   start[i+1]=start[i]+duration[i];
  }
  for(int i=0;i<8;i++){
   rate[i]=start[8]/duration[i];
   start[i]/=start[8];
  }
  start[8]=1.;
 }
 double apply(double u){
  if(!mode)return u;
  int i=0;while(i<7&&u>=start[i+1])++i;
  double t=.125*(i+(u-start[i])*rate[i]);
  VALID
  return t;
 }
} timetable;
'''
 if live:
  h=h.replace('DIAG','''double last=-1;int checks=0;
  struct Epoch{
   int n=0,legal=0;ll entered=0,left=0,accept=0,exit=0;
   double best=-1.e30,q=0,temp=0,charge=0;
  }take[8];
  void visit(const State&s,double f,long it,long ac,double t,int debt){
   auto &e=take[clamp(int(f*8),0,7)];
   if(!e.n)e.entered=it,e.accept=ac;
   e.n++;e.left=it;e.exit=ac;e.legal+=!debt;
   e.best=max(e.best,s.F());e.q+=s.F();e.temp+=t;e.charge+=debt;
  }
  void show(){
   for(auto &x:take){
    if(!x.n)continue;
    fprintf(stderr,"period %td %d %d %lld %lld %.7f %.7f %.7f %.7f\\n",&x-take,x.n,x.legal,x.left-x.entered,x.exit-x.accept,x.best,x.q/x.n,x.temp/x.n,x.charge/x.n);
   }
  }''')
  h=h.replace('VALID','''if(t+1.e-13<last||u<0||t<0||t>1.00001||abs(u-(start[i]+(8*t-i)/rate[i]))>1.e-10)abort();
  last=t;++checks;''')
  sub(' propagateWindows();',' propagateWindows();timetable.mode=atoi(envs("MODE","0"));')
  sub('   if(soft&&frac>=reflect', '   if(shortlist&&!(iters&4095))timetable.visit(s,frac,iters,accepted,1/(scale*invT),win.total);\n   if(soft&&frac>=reflect')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"timing %ld %ld %d\\n",iters,accepted,timetable.checks);
 timetable.show();purse.reset();closeWindows();''')
 else:h=h.replace(' int mode=0;',f' static constexpr int mode={m};').replace('DIAG','').replace('VALID','')
 sub('static void anneal(',h+'\nstatic void anneal(')
 sub(' double reflect=.385;', ' timetable.init();\n double reflect=.385;')
 sub('double frac=(t-start)*invDur;fraction=frac;', 'double frac=timetable.apply((t-start)*invDur);fraction=frac;')
 return z
def masks():
 return [sum(((((i&j).bit_count()^k))%2)<<i for i in range(8))for j in range(1,8)for k in range(2)]
if __name__=='__main__':
 save('timetable',safe(make(dunlin())))
