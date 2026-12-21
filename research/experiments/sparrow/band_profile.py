"""Profile the same input and same incumbent with O1 vs O3,
separately from any changes to the main search."""
from foundry import *
def profile(z):
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 sub(' int width=244,degree=15,span=112,cap=6;', ' int width=244,degree=15,span=112,cap=6;long calls=0,steps=0,population=0,improved=0;')
 sub('  prepare(s,rng,l,r,rev);','  prepare(s,rng,l,r,rev);calls++;')
 sub('   int num=0;generation++;int counts[256]={};','   steps++;population+=n; int num=0;generation++;int counts[256]={};')
 sub('if(scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);','if(scoreF(p)>s.F()+1.e-12)++improved,s.init(p),offerBest(s);')
 sub(' bool exact=N<=10&&smallSearch(cur,TL*0.8);',''' if(getenv("BAND_SEED")){
   auto f=fopen(getenv("BAND_SEED"),"r");if(!f)abort();
   vector<int> q(N);for(auto&x:q){if(fscanf(f,"%d",&x)!=1)abort();--x;}fclose(f);
   if(!validOrder(q)||fullCost(q)>B)abort();
   cur.init(q);BEST=cur;BEST_F=cur.F();
   double old=BEST_F;
   RNG rg(87807371);
   edgePrices(cur.invQG);alternatives(cur);makeCandidates();initQ(10);
   for(double &d:shock)d=-log(-log((rg.range(1048576)+.5)/1048576.));
   static Band test;test.width=atoi(envs("MODE","244"));
   double t=elapsed();test.apply(cur,rg,t+TL);
   fprintf(stderr,"band %d %ld %ld %ld %ld %.9f %.9f %.6f\\n",test.width,test.calls,test.steps,test.population,test.improved,old,BEST_F,elapsed()-t);
   for(int x:BEST.p)printf("%d ",x+1);return 0;
 }
 bool exact=N<=10&&smallSearch(cur,TL*0.8);''')
 return z
if __name__=='__main__':
 for name,z in [('band_low',kagu()),('band_high',finish(kagu(),timer=False))]:
  z=profile(z)
  p=b/(name+'.cpp')
  if p.exists():assert z==p.read_text()
  else:p.open('x').write(z)
  print(name,len(z))
