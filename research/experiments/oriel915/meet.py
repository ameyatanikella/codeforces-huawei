from replay import *
from ideas import fastband,exactband
def meet(z):
 z=one(z,' int width=244,degree=15,span=112,cap=6;',inc('meet')+'\n int width=244,degree=15,span=112,cap=6;')
 z=one(z,'  int m=units;\n  auto linkChange=', '  int m=units;meet.init(s,m,l,r,job,rev);\n  auto linkChange=')
 z=one(z,'   swap(x,y);\n  }\n\n  costPrice=', '   meet.layer(rev,k+1,n,y,route[k]);\n   swap(x,y);\n  }\n\n  costPrice=')
 z=one(z,'   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);','   meet.save(s,p);')
 z=one(z,'   scan(s,rng,l,l+a,rng.range(2),stop);','''   meet.reset();scan(s,rng,l,r,false,stop);
   if(elapsed()<stop)scan(s,rng,l,r,true,stop);
   if(meet.mode&&elapsed()<stop)meet.join(s,rng,stop);
   if(!meet.champion.empty()){s.init(meet.champion);offerBest(s);meet.wins++;}''')
 return z
def program():
 return rep(inc('replay'),'  crossDP.width=','  for(int i=0;i<N;i++)printf(','''  double base=s.F(),start=elapsed(),stop=start+TL;
  static Band w;w.width=atoi(envs("W","160"));w.span=atoi(envs("SPAN","102"));
  w.meet.mode=option;w.meet.gap=atoi(envs("FILL","3"));w.meet.step=atoi(envs("STRIDE","7"));
  w.meet.keep=atoi(envs("KEEP","132"));
  w.apply(s,rng,stop);
  auto&z=w.meet;
  fprintf(stderr,"meet %lld %lld %lld %d\\n",z.compares,z.paired,z.valid,z.both);
  fprintf(stderr,"done %d %d %lld %.7f %.9f %.10f\\n",z.runs,z.wins,(long long)z.both,elapsed()-start,BEST_F-base,100*exp(base)/U);
''')
if __name__=='__main__':compile_replay('',program(),'meet',meet(exactband(fastband(read('kagu')))))
