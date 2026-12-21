from build import *
def meter(s):
 s=replace(s,'   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);','''   auto mark=[&](){fprintf(stderr,"%.8f %.13f ",elapsed(),BEST_F);};
   mark();
   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);mark();''')
 s=replace(s,'    buildNetEdges();','    mark();buildNetEdges();')
 s=replace(s,'    w.apply(cur,rng,TL*.98);','    w.apply(cur,rng,TL*.98);mark();')
 s=replace(s,'  State s=BEST.p.empty()?cur:BEST;','  fprintf(stderr,"%.8f %.13f ",elapsed(),BEST_F);State s=BEST.p.empty()?cur:BEST;')
 s=replace(s,' const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;',r''' fprintf(stderr,"%.8f %.13f\n",elapsed(),BEST_F);
 const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;''')
 return s
save('nautical',meter(base))
