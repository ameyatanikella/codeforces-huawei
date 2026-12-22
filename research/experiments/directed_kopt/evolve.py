from probe import *
def evo():
 z=code()
 return z[:z.index(' // A chain can be grown')]+source('evolve')
body=r'''
static int checkCross(){
 vector<int>a(N),b(N);for(int&v:a)v=readInt()-1;for(int&v:b)v=readInt()-1;
 if(!validOrder(a)||!validOrder(b))abort();
 static Exchange e;
 RNG r(17755+N);
 State s,t;s.init(a);t.init(b);
 if(s.F()<t.F())swap(s,t);
 auto score=[](double v){return 100*exp(v)/U;};
 double initial=s.F();int mode=atoi(envs("EXCHANGE","0"));
 e.evolveMode=mode;
 e.init(s,r);e.q.unit=.001+38*s.invQG;
 if(mode&20)e.q.build(s,13,.55,.15);
 double t0=elapsed(),stop=t0+atof(envs("WORK",".075"));
 int attempts=0,first=0,longest=0;
 for(int round=0;round<8&&elapsed()<stop;round++){
  e.init(s,r);e.cross(t.p,stop);
  if(e.c.gain||e.c.risk||e.c.edges!=2)abort();
  if(e.proposed.empty())break;
  if(!e.commit(s))abort();
  attempts++;
 }
 auto&z=e.stats;
 printf("%.6f %.9f %.9f %.9f %.9f %d %d %lld %lld %lld %lld %lld %lld %d %d %d %d %d\n",
  elapsed()-t0,score(initial),score(t.F()),score(initial),score(s.F()),attempts,first,z.closed,z.multi,z.checks,z.legal,z.patched,z.elite,
  z.wins[0],z.wins[1],z.wins[2],z.wins[3],z.longest);
 return 0;
}
'''
if __name__=='__main__':
 n='lkevolve'
 write(n,harness(evo()+body,'checkCross()'));cc(n)
 runprobe(n,'evolveA',[1,2,3,5,7,11,15,19,23,31],.18)
 summary('evolveA')
