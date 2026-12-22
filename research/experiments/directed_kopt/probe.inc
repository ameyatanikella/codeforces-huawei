static int checkExchange(){
 vector<int>a(N),b(N);
 for(int&v:a)v=readInt()-1;
 for(int&v:b)v=readInt()-1;
 if(!validOrder(a)||!validOrder(b))abort();
 State s;s.init(a);RNG r(137+N);
 static Exchange e;
 e.init(s,r,-100.);
 e.combine(b,1.);
 if(e.c.gain||e.c.risk||e.c.edges!=2||(a!=b&&e.proposed!=b))abort();
 e.stats={};
 auto score=[](double x){return 100*exp(x)/U;};
 double ref=s.F(),other=scoreF(b),init=elapsed();
 e.begin(s,r);
 double gen=elapsed();
 int mode=atoi(envs("EXCHANGE","0"));
 e.degree=mode&1?20:10;
 e.depth=(mode&2)?61:21;
 if(mode&4)e.kick=.68,e.margin=.92;
 if(mode&8)e.repair=3,e.prob=.23;
 if(mode&16)e.repair=1;
 auto restore=[&](){
  if(e.c.edges!=2||e.c.gain||e.c.risk)abort();
  if(e.proposed.empty())return;
  if(!e.commit(s))abort();
  e.init(s,r);
 };
 if(!(mode&32)){
  for(int j=0;j<10;j++){
   e.combine(b,j?.1*j:0.);
   restore();
  }
 }
 double after=s.F();
 double phase=elapsed(),stop=phase+atof(envs("WORK",".42"));
 while(elapsed()<stop){
  e.chain(r.range(N+1),r.range(2));
  restore();
 }
 auto&t=e.stats;
 printf("%.6f %.8f %.8f %.8f %.8f %lld %lld %lld %lld %lld %lld %lld %lld %d %d %d %d %d\n",
  gen-init,score(ref),score(other),score(after),score(s.F()),t.starts,t.steps,t.closed,t.multi,t.checks,t.legal,t.patched,t.elite,
  t.wins[0],t.wins[1],t.wins[2],t.wins[3],t.longest);
 return 0;
}
