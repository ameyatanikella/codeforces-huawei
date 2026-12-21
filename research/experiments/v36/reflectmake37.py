def reflect37(counters=False):
    add('static ll fullCost(const vector<int>&p){','static ll constantBill;static bool reflected;')
    rep(' ll ctx=L0,c=0;',' ll ctx=L0,c=constantBill;')
    rep('   int u=s.p[k],v=s.at(k+1);','   int u=s.p[reflected?N-1-k:k],v=s.at(reflected?N-2-k:k+1);')
    rep('   int u=s.p[k],v=k==N-1?N:s.p[k+1];','   int u=s.p[reflected?N-1-k:k],v=k==N-1?N:s.p[reflected?N-2-k:k+1];')
    rep('  copy_n(s.p.data(),N,p[n++]);','  if(reflected)reverse_copy(s.p.begin(),s.p.end(),p[n++]);else copy_n(s.p.data(),N,p[n++]);')
    add('static void anneal(State&s,RNG&rng,double deadline',inc('../v37/reflect'))
    add('   if(soft&&dual.mode&&frac>=dual.start&&frac<.982&&!(iters&(dual.every-1))', '''   bool changedView=false;
   if(soft&&(!(iters&8191)||frac>=.982)){
    if((frac<.982&&mirror.target(frac))!=reflected)
     mirror.flip(s,peak,win,hist,shortlist),changedView=true;
   }''')
    rep('   if(N>=20&&(iters&16383)==0){','   if(N>=20&&(!(iters&16383)||changedView)){')
    rep('    if(!iters||(iters&131071)==0)for(int a=0;a<N;++a){','    if(changedView||!(iters&131071))for(int a=0;a<N;++a){')
    add(' closeWindows();\n offerBest(s);',' if(reflected)mirror.flip(s,peak,win,hist,shortlist);')
    if counters:
        add(' vector<int> options,lengths;', ' int crossings=0;double expense=0;long long reversed=0;')
        add('  reflected=!reflected;', '  double tm=elapsed();++crossings;')
        rep('   rerank(s,a);fillQ(a,sh);pairCuts(s,a);\n  }','   rerank(s,a);fillQ(a,sh);pairCuts(s,a);\n  }\n  expense+=elapsed()-tm;')
        add('   bool changedView=false;', '   if(reflected)mirror.reversed+=256;')
        add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"MIRROR %d %.8f %lld\n",mirror.crossings,mirror.expense,mirror.reversed);''')
