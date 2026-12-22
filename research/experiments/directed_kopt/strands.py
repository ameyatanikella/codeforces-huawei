from probe import *
body=r"""
static int checkStrands(){
 vector<int>a(N),b(N);for(int&v:a)v=readInt()-1;for(int&v:b)v=readInt()-1;
 if(!validOrder(a)||!validOrder(b))abort();
 static Strands e;RNG r(17755+N);
 State s,t;s.init(a);t.init(b);if(s.F()<t.F())swap(s,t);
 auto score=[](double v){return 100*exp(v)/U;};
 double initial=s.F();int mode=atoi(envs("EXCHANGE","0"));
 double t0=elapsed(),stop=t0+atof(envs("WORK",".075"));
 int attempts=0,first=0;
 for(int h=0;h<2048&&(h==0||elapsed()<stop);h++){
  if(e.choose(s,t,r,mode,h<4))++attempts;
 }
 printf("%.6f %.9f %.9f %.9f %.9f %d %d %lld %lld %lld %lld %lld %lld %d %d %d %d %d\n",
  elapsed()-t0,score(initial),score(t.F()),score(initial),score(s.F()),attempts,first,e.builds,e.changed,e.builds,e.valid,0LL,0LL,
  attempts,0,0,0,e.peak);
 return 0;
}
"""
if __name__=='__main__':
 n='lkstrands'
 write(n,harness(source('strands')+body,'checkStrands()'));cc(n)
 runprobe(n,'strandA',range(10),.21)
 summary('strandA')
