from build import *
def ports(z,mode=None):
 z=replace(z,'static bool retried;', (D/'ports.inc').read_text()+'static bool retried;')
 z=replace(z,' if(shortlist)initQ(shortlist);',''' if(shortlist)initQ(shortlist);
 harbor=POLICY;ballast=(harbor&8)?12:((harbor&4)?4:2);marker=0;'''.replace('POLICY',str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))'))
 z=section(z,'     int u=int((iters>>8)%N);','    }\n    if(mainPass)price=', '''     for(int i=0;i<ballast;i++){
      int u=marker++;
      if(marker==N)marker=0;
      if(!(harbor&32))ports(s,u);
      if(i<2||(harbor&16)){
       rerank(s,u);pairCuts(s,u);fillQ(u,shortlist);
      }
     }
''')
 z=replace(z,'weightR=.82;limitR=.50;', 'weightR=.82;limitR=.34;')
 z=z.replace('fade=.058','fade=.075')
 z=replace(z,' int trials=span?nextK:0;', ' int trials=span?((harbor&64)?20:nextK):0;')
 # Avoid taking the same two destinations each rotation when stepping by a fixed stride.
 z=replace(z,'     for(int i=0;i<ballast;i++){','     int home=int((iters>>8)%N);\n     for(int i=0;i<ballast;i++){')
 z=replace(z,'       rerank(s,u);pairCuts(s,u);fillQ(u,shortlist);','       if(!(harbor&16))u=(home+i)%N;\n       rerank(s,u);pairCuts(s,u);fillQ(u,shortlist);')
 return z
if __name__=='__main__':
 from rprof import rprof
 from crossing import audit
 from bridge import bridge
 from dualend import close2
 from third import survey
 z=ports(kagu())
 hybrid=bridge(close2(kagu()),3)
 pilot=survey(close2(kagu()),0)
 a=replace(z,'struct Filter{','static int debt=0;\nstruct Filter{')
 trials={'ports':z,'portsAud':audit(a),'rprof':rprof(kagu()),'crossingB':hybrid,'crossingS':pilot}
 if len(sys.argv)>1:many(trials)
 else:print({k:len(v)for k,v in trials.items()})
