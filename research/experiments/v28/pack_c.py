from pathlib import Path
from shrink import compact
import re,collections
exec(open("base.py").read())
s=Path('release_b.cpp').read_text()
rep('Routing v28b.', 'Routing v28c.')
rep('static int stepH,reachH;','static int stepH,reachH;\nstatic bool secondPass;')
rep('  if(soft&&fraction>hStart&&iters%hStep==13){','  if(soft&&!secondPass&&fraction>hStart&&iters%hStep==13){')
rep('   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);','''   // Split the remaining annealing time only after a feasible start.
   // Keep the two winners and merge the other one into the leader.
   State first;
   if(N>=50&&cur.cost<=B&&elapsed()<TL*.2){
    State q=cur;
    anneal(q,rng,(TL*cutoff+elapsed())*.5,.7);
    first=BEST;BEST=cur;BEST_F=cur.F();
    secondPass=true;
    memset(dead,0,sizeof(dead));
   }
   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
   if(secondPass){if(BEST_F<first.F()){swap(BEST,first);BEST_F=BEST.F();}}''')
pre('    for(int j=0;j<min(ns,64)&&elapsed()<TL*f;j+=2)', '''    if(secondPass){
     splice(cur,first,TL*f,153,1.);
    }''')
put('release_c.cpp')
exec(('# Macro aliases'+Path('pack.py').read_text().split('# Macro aliases',1)[1]).replace('compact.cpp','compact_c.cpp').replace('<=65000','<=65000'))
