from build import *
def focus(z,mode=None):
 z=replace(z,'static inline bool quick(const State&', (D/'focus.inc').read_text()+'static inline bool quick(const State&')
 z=replace(z,' int id=0,x=s.pos[u],e=tableQ', ' u=cycle0.pick(s,u,r);\n int id=0,x=s.pos[u],e=tableQ')
 z=replace(z,' int i=s.pos[u]+1,e=tableQ', ' u=cycle0.pick(s,u,a);\n int i=s.pos[u]+1,e=tableQ')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n cycle0.init('+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,' auto closeWindows=[&](){',' auto closeWindows=[&](){\n  cycle0.seal(s,win);')
 z=replace(z,' for(;;iters++){\n  if((iters&255)==0){',''' for(;;iters++){
  if(cycle0.running)cycle0.check(s,win,accepted);
  if((iters&255)==0){
   if(!(iters&(cycle0.length-1)))cycle0.seal(s,win);''')
 z=replace(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&!(iters&(cycle0.length-1)))cycle0.start(s,win,accepted,iters,rng,invT,price,pressure,frac);
   invT/=cycle0.heat(iters);''')
 # Reflection and periodic multiplier changes are synchronized with the cycle length.
 return z.replace('fade=.058','fade=.075').replace('limitR=.50','limitR=.34')
if __name__=='__main__':
 from crossing import audit
 f=focus(kagu())
 a=audit(replace(f,'struct Filter{','static int debt=0;\nstruct Filter{'))
 if len(sys.argv)>1:many({'focus':f,'focusAud':a})
 else:print(len(f),len(a))
