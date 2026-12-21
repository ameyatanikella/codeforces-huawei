exec(open('counter.py').read())
# The contact observations are only available at annealing time.
a=inc('annulus')
i=a.index(' void touch(')
j=a.index('\n} ring;')
add('static State BEST;',a[:i]+''' void touch(State&s,double temp,double part);
} ring;
''')
add('static void anneal(State&s,RNG&rng,double deadline',a[i:j].replace(' void touch','void Annulus::touch'))
cut('static void offerBest(const State&s){','static void budgetPhase', '''static void offerBest(const State&s){
 if(s.cost>B)return;
 int q=ring.bill(s);
 double f=logq(s.G)-s.cost*INV_B-.002*((s.Ei-q)*.001);
 if(f>BEST_F){
  BEST_F=f;BEST=s;
  if(q){BEST.Ei-=q;BEST.syncGE();}
 }
}
''')
add('   if(mainPass&&shortlist)net.save(s,frac);', '''   if(mainPass&&shortlist&&frac>=ring.begin){
    if(frac>=min(stopsoft,ring.end)){if(ring.sz)ring.finish(s),high=-1e99;}
    else if(!(iters%ring.pace))ring.touch(s,1./invT,frac),high=-1e99;
   }''')
add(' closeWindows();\n offerBest(s);',r''' ring.finish(s);
 if(mainPass&&shortlist)fprintf(stderr,"RING %d %lld %lld %lld %lld\n",ring.cycles,ring.touched,ring.held,ring.charges,ring.check);''')
rep('static uint32_t junction[505][505];','')
add('// Local-time penalty.', 'static uint32_t junction[505][505];') if '// Local-time penalty.\n'in s else add('struct Annulus{','static uint32_t junction[505][505];')
