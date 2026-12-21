from quorum import *
def joint(z,mode=None,stats=False):
 z=joinable(z)
 z=replace(z,' const vector<int>*base=nullptr;', ' double stop=1e10; int attempts=0,passed=0,wins=0;ll visited=0;')
 z=replace(z,'  if(count>=cap||room+width>=L)', '  if(count>=cap||room+width>=L||(!(count&1023)&&elapsed()>stop))')
 z=replace(z,'  cap=min(K,limit);estimate=1;', '  attempts++; cap=min(K,limit);estimate=1;')
 z=replace(z,'  int id=visit(0,0,0);','  passed++;int id=visit(0,0,0);visited+=count;')
 z=replace(z,'  s.init(p);return true;\n }\n} jointOrder;', '''  s.init(p);++wins;return true;
 }
 int mode=0;
 void sweep(State&s,RNG&r,double until,int trials){
  if(!net.n)return;
  stop=until;
  for(int i=0;i<trials&&elapsed()<stop;++i){
   int h=min(net.n,mode&1?240:mode&2?3000:1300);
   int j=net.n-1-r.range(h);
   if(mode&4)j=net.n-1-min(r.range(h),r.range(h));
   bool blocks=!(mode&8)||r.range(3);
   if(solve(s,net.p[j],blocks,mode&16?120000:mode&32?6000:22500))offerBest(s);
  }
 }
} jointOrder;''')
 z=replace(z,'   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);','''   jointOrder.mode=POLICY;
   if(jointOrder.mode&64)cutoff=.91;
   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);'''.replace('POLICY',str(mode) if mode is not None else 'atoi(envs("TRIAL","0"))'))
 z=replace(z,'    static Band w;\n    w.apply(cur,rng,TL*.98);','''    static Band w;
    double gap=TL*.98-elapsed();
    if(gap>0&&net.n){
     double ratio=jointOrder.mode&128?1.:jointOrder.mode&256?.21:.57;
     jointOrder.sweep(cur,rng,elapsed()+gap*ratio,288);
    }
    w.apply(cur,rng,TL*.98);''')
 z=replace(z,'    if(BEST_F>f+1e-12&&BEST_F-s.F()', '''    if((jointOrder.mode&512)&&net.n)jointOrder.sweep(b,rng,min(deadline,elapsed()+.005),5);
    if(BEST_F>f+1e-12&&BEST_F-s.F()''')
 if stats:
  z=replace(z,'    double preBF=BEST_F;', '    double preBF=BEST_F;double q0=elapsed();')
  z=replace(z,'    w.apply(cur,rng,TL*.98);',r'''    fprintf(stderr,"joint %d %d %d %lld %.6f %.8f\n",jointOrder.attempts,jointOrder.passed,jointOrder.wins,jointOrder.visited,elapsed()-q0,2500*(exp(BEST_F)-exp(preBF))/U);
    w.apply(cur,rng,TL*.98);''')
 return z.replace('fade=.058','fade=.075').replace('limitR=.50','limitR=.34')
if __name__=='__main__':
 from cpu import cpu
 from crossing import audit
 z=joint(kagu(),stats=True)
 v=audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
 if len(sys.argv)==1:print(len(z),len(v))
 else:many({'cpu_joint':cpu(z),'jointAud':v})
