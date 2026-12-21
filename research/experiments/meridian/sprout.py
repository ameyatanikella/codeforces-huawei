from build import *
def sprout(z,mode=None):
 z=replace(z,'static double shock[65536],therm,baseNoise;','static double therm,baseNoise;')
 z=replace(z,'static inline bool quick(const State&','static double shock[65536];\n'+(D/'sprout.inc').read_text()+'static inline bool quick(const State&')
 z=replace(z,' int id=0,x=s.pos[u],e=tableQ',' u=branches.pick(s,u,r);\n int id=0,x=s.pos[u],e=tableQ')
 z=replace(z,' int i=s.pos[u]+1,e=tableQ',' u=branches.pick(s,u,a);\n int i=s.pos[u]+1,e=tableQ')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n branches.init('+(str(mode) if mode!=None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,' auto closeWindows=[&](){',' auto closeWindows=[&](){\n  branches.finish(s,win);')
 z=replace(z,' for(;;iters++){\n  if((iters&255)==0){',''' for(;;iters++){
  if(branches.on)branches.observe(s,win,accepted,rng);
  if((iters&255)==0){
   if(branches.on)branches.advance(s,win,iters,rng);''')
 z=replace(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&!branches.on)branches.start(s,win,accepted,iters,rng,invT,price,pressure,frac);
   invT/=branches.heat(iters);''')
 return z.replace('fade=.058','fade=.075').replace('limitR=.50','limitR=.34')
if __name__=='__main__':
 from crossing import audit
 from cpu import cpumany
 z=sprout(kagu())
 w=audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
 if len(sys.argv)>1:
  cpumany({'sprout':z})
  many({'sprAud':w})
 else:print(len(z),len(w))
