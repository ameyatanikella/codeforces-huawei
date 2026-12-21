exec(open("adjusted.py").read())
add('static State BEST;',inc("field"))
cut('static void offerBest(const State&s){','static void budgetPhase', '''static void offerBest(const State&s){
 if(s.cost>B)return;
 double f=s.F();
 if(!field.adverse&&f<=BEST_F)return;
 int off=field.n?field.extra(s):0;
 if(off)f=logq((s.Gi-off)*.001)-s.cost*INV_B-.002*s.E;
 if(f>BEST_F){
  BEST_F=f;BEST=s;
  if(off){BEST.Gi-=off;BEST.syncGE();}
 }
}
''')
add('static void anneal(State&s,RNG&rng,double deadline',inc('biasgen'))
add('   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)', '''   if(mainPass&&shortlist){
    int n=field.n;
    charge(s,iters,frac,1./invT,rng);
    if(n!=field.n||(field.n&&!(iters%field.period)))high=-1e99;
   }''')
add(' closeWindows();\n offerBest(s);', ''' field.reset(s,junction);
 if(mainPass&&shortlist)fprintf(stderr,"BIAS %lld %lld %lld\\n",field.rounds,field.changed,field.hits);''')
