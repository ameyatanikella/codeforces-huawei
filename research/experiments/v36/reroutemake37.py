def compound37(track=True):
    add('static void anneal(State&s,RNG&rng,double deadline',inc('../v37/reroute'))
    add(' static Pivot dual;RNG pivotRng(rng.s^0xabb195c18ULL);',' RNG circuitRng(rng.s^0x9dec7431e827ULL);')
    add('   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)memory0.update(s);','''   if(soft&&cutSearch.period&&frac>=cutSearch.start&&frac<cutSearch.stop&&!(iters&(cutSearch.period-1)))
    accepted+=cutSearch.drive(s,win,circuitRng,price,pressure,1./invT);''')
    if track:
        add(' static constexpr int D=40,W=32;', ' long long called=0,checked=0,sewn=0,afford=0,dad=0,visits=0,chosen[40]={};')
        add('  int a[D];\n  Move m;', '  ++checked;')
        add('  double gain=deltaF(s,m,1,price)+coin;', '  ++sewn;')
        add('  int tmp[505],t=u=a[0];','  ++afford;')
        add('  for(int i=m.a;i<=m.c;i++)for(int v:pred[tmp[i]]){','  ++dad;')
        add('  Path g[W]={},h[W]={};auto*x=g,*y=h;', '  ++called;')
        add('   labels=min(width,count);','   visits+=count;')
        add('  commit(s,w,best);return true;','  ++chosen[best.n];')
        add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist){
  auto &c=cutSearch;fprintf(stderr,"CIRCUIT %lld %lld %lld %lld %lld %lld",c.called,c.visits,c.checked,c.sewn,c.afford,c.dad);
  for(int k=3;k<40;k+=2)fprintf(stderr," %lld",c.chosen[k]);
  fprintf(stderr,"\n");
 }''')
