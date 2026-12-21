"""Expose stage and root work counters on fixed v36d and v37 builds."""
if 'bool meet(' in s:
    add('struct Pivot{','static long long sampled37=0,attempts37=0,slots37=0,got37=0,two37=0,long37=0;')
    rep('  int h=1+r.range(N-1);','  ++sampled37;int h=1+r.range(N-1);')
    rep('  for(int h=first;h<=last;h++)choose(s,w,h,price,pressure,coin,noise,seed,ans,x,y);',"""
  ++attempts37;slots37+=max(0,last-first+1);
  for(int h=first;h<=last;h++)choose(s,w,h,price,pressure,coin,noise,seed,ans,x,y);
  if(ans.mid){got37++;two37+=ans.mid>x+1&&ans.mid<y;long37+=max(y-ans.mid,ans.mid-x-1)>extent;}""")
    add(' BADN=0;\n}',r' if(mainPass&&shortlist)fprintf(stderr,"MEET37 %lld %lld %lld %lld %lld %lld\n",sampled37,attempts37,slots37,got37,two37,long37);')
add('static bool chainStep(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth){','static long long cc=0,ci=0,hit=0;')
rep(' int old=w.before(m);\n oldKey[depth]=',' int old=w.before(m);cc++;ci+=depth==prevDepth;\n oldKey[depth]=')
rep('if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){hit++;')
add(' BADN=0;\n}',r''' if(mainPass&&shortlist)fprintf(stderr,"LOOP %ld %ld %lld %lld %lld %.5f\n",iters,accepted,ci,cc,hit,elapsed()-start);
 if(mainPass&&shortlist)fprintf(stderr,"TRIGGER %.5f\n",origin);''')
add('    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));','    double was=BEST_F;')
add('    static Band w;\n    w.apply(cur,rng,TL*.98);',r'''    double value=BEST_F;
    fprintf(stderr,"NET %d 0 0 0 0 %.10f %.10f %.6f\n",net.n,100*exp(was)/U,100*exp(value)/U,elapsed()-tm);''')
rep('    w.apply(cur,rng,TL*.98);', r'''    w.apply(cur,rng,TL*.98);
    fprintf(stderr,"SCAN 0 0 0 %.10f %.10f\n",100*exp(value)/U,100*exp(BEST_F)/U);''')
