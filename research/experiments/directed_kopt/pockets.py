from probe import *
body=r"""
static int checkPockets(){
 vector<int>a(N),b(N);for(int&v:a)v=readInt()-1;for(int&v:b)v=readInt()-1;
 if(!validOrder(a)||!validOrder(b))abort();
 static Pockets e;RNG r(17755+N);
 State s,t;s.init(a);t.init(b);if(s.F()<t.F())swap(s,t);
 auto score=[](double v){return 100*exp(v)/U;};
 double initial=s.F();int mode=e.mode=atoi(envs("EXCHANGE","0"));
 e.near.build(s,10,.55,.17);
 double t0=elapsed(),stop=t0+atof(envs("WORK",".075"));
 for(int h=0;h<5000&&(h==0||elapsed()<stop);h++){
  e.pick(s,r,t,mode&64?6:mode&128?3:4);
  e.solve(s,h<30);
 }
 printf("%.6f %.9f %.9f %.9f %.9f %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
  elapsed()-t0,score(initial),score(t.F()),score(initial),score(s.F()),e.hits,0,e.solveCalls,0,e.lastSteps,e.solveCalls,0,0,
  e.hits,0,0,0,e.big);
 return 0;
}
"""
if __name__=='__main__':
 n='lkpockets'
 write(n,harness(source('alpha')+source('pockets')+body,'checkPockets()'));cc(n)
 runprobe(n,'pocketA',[0,1,2,4,8,16,32,34,36,64,66,68,96,128,130,160],.38)
 summary('pocketA')
