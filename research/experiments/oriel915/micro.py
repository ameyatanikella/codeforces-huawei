from thin import *
def timer(z):
 z=one(z,'static bool retried;', '''struct Stats{
 long long ns[12]={},n[12]={};double v[12]={};
 int step=0;bool active=false;
 long long start(){return chrono::steady_clock::now().time_since_epoch().count();}
 void done(long long t,int i,int m){
  ns[i]+=start()-t;n[i]++;v[i]+=m;
 }
 void out(){
  fprintf(stderr,"micro");
  for(int i=0;i<12;i++)fprintf(stderr," %lld/%lld/%.0f",ns[i],n[i],v[i]);
  fprintf(stderr,"\\n");
 }
} perf;
static bool retried;''')
 z=one(z,' if(depth==prevDepth)retried=false;', ''' if(depth==prevDepth)retried=false;
 if(perf.active)perf.n[0]++;''')
 z=one(z,' int old=w.before(m);', ' if(perf.active)perf.n[1]++;\n int old=w.before(m);')
 z=one(z,' turn(s,w,m,v);room-=v*pressure;', ''' long long t1=perf.active?perf.start():0;
 turn(s,w,m,v);room-=v*pressure;
 if(perf.active)perf.done(t1,2,m.c+1-m.a);''')
 z=one(z,' turn(s,w,inv,-v);cell=', ''' t1=perf.active?perf.start():0;
 turn(s,w,inv,-v);if(perf.active)perf.done(t1,3,m.c+1-m.a);cell=''')
 z=one(z,'  for(int t=-tc;t<trials;t+=t<0?1:2){', '''  if(perf.active)perf.n[4]+=tc+trials;
  for(int t=-tc;t<trials;t+=t<0?1:2){''')
 z=one(z,'   int p=w.delta(s,h,d,[&]', '   if(perf.active)perf.n[5]++;\n   int p=w.delta(s,h,d,[&]')
 z=one(z,'   if(gain<=bound)continue;', '   if(gain<=bound)continue;\n   if(perf.active)perf.n[6]++;')
 z=one(z,'     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     perf.active=(++perf.step%32)==0;
     long long t=perf.start();
     bool paid=chainStep(s,win,m,d+coin,price,pressure,prevDepth);
     perf.done(t,perf.active?7:8,paid);
     perf.active=false;
     if(paid){''')
 z=one(z,'purse.reset();closeWindows();','''fprintf(stderr,"time %.6f %.6f %ld %ld\\n",start,elapsed(),iters,accepted);
 perf.out();purse.reset();closeWindows();''')
 return z
if __name__=='__main__':build('micro',timer(lean()))
