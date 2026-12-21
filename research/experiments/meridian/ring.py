from build import *
def ring(z,mode=None):
 z=replace(z,'struct Filter{',(D/'ring.inc').read_text()+'\nstruct Filter{')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n ring0.init('+(str(mode) if mode!=None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,'   if(soft&&frac>=archStart', '''   if(soft&&frac>=.28&&!(iters&255)){
    for(int j=0;j<256/ring0.every;j++)accepted+=ring0.step(s,win,rng,invT,price,pressure);
   }
   if(soft&&frac>=archStart''')
 return z.replace('fade=.058','fade=.075').replace('limitR=.50','limitR=.34')
if __name__=='__main__':
 from crossing import audit
 from cpu import cpumany
 z=ring(kagu())
 w=audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
 if len(sys.argv)>1:
  cpumany({'ring':z})
  many({'ringAud':w})
 else:print(len(z),len(w))
