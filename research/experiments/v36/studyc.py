"""Instrument the exact v36c recipe. The stage timers are part of the study only."""
exec(open('blue2.py').read())
assert hashlib.sha256(s.encode()).hexdigest()=='88a7f070c22b02307e79d57655c51cb0e4f6a9bca57f2e222dd7113c1e04bbaa'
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
