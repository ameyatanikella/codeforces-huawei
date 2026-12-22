from pathlib import Path
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
a=s.index('static inline void turn(')
s=s[:a]+'''
namespace bench {
 using Clock=chrono::steady_clock;
 struct Meter{
  long calls=0,ns=0,successful=0;
 };
 Meter m[16];
 struct Timer{
  Meter&x;Clock::time_point t;
  Timer(int i):x(m[i]),t(Clock::now()){x.calls++;}
  ~Timer(){x.ns+=chrono::duration_cast<chrono::nanoseconds>(Clock::now()-t).count();}
 };
}
''' +s[a:]
s=s.replace(' if(w.freeAll){applyMove(s,m);return;}',' bench::Timer turnTimer(1); if(w.freeAll){applyMove(s,m);return;}')
s=s.replace('   double t=elapsed();\n   tick=', '   bench::Timer maintenance(2);double t=elapsed();\n   tick=')
s=s.replace('    if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','    bench::Timer chaining(0);if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){bench::m[0].successful++;')
s=s.replace('   if(!heatBath','   bench::Timer bath(3);if(!heatBath')
s=s.replace('    net.solve(b,deadline', '    bench::Timer trellis(4);net.solve(b,deadline')
s=s.replace('    for(int j=0;j<max(1,256/archEvery);j++)accepted+=arch(s,win,rng,invT,price,pressure);','    {bench::Timer joins(5);for(int j=0;j<max(1,256/archEvery);j++)accepted+=arch(s,win,rng,invT,price,pressure);}')
s=s.replace('   if(soft&&dual.mode','   {bench::Timer pivot(6);if(soft&&dual.mode').replace('pressure))++accepted;', 'pressure))++accepted;}')
s=s.replace('   tick=1+timeoutR', '   if((iters&1048575)==0)fprintf(stderr,"%ld %.3f %ld %ld %.3f\\n",iters,t-start,accepted,bench::m[0].calls,bench::m[0].ns*1e-9);\n   tick=1+timeoutR')
s=s.replace('   cur=BEST.p.empty()?cur:BEST;', '''   fprintf(stderr,"DONE %.3f",elapsed());
   for(int j=0;j<7;j++)fprintf(stderr," %ld:%ld:%.3f",bench::m[j].calls,bench::m[j].successful,bench::m[j].ns*1e-9);
   fprintf(stderr,"\\n");
   cur=BEST.p.empty()?cur:BEST;''')
Path('bin/pelagic/instrument.cpp').write_text(s)
