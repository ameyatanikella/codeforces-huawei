exec(open('policy.py').read())
cut('   if(N>=50&&cur.p.size()){','   int loops=0;')
add('static void anneal',inc('trellis')+'\nstatic Trellis net;')
add('   if(N>=20&&(iters&16383)==0){','   if(mainPass&&shortlist)net.save(s,frac);')
rep('    static Band w;double now=BEST_F;', '''    double oldscore=BEST_F,tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*.028));
    fprintf(stderr,"NET %d %lld %lld %lld %d %.10f %.10f %.6f\\n",net.n,net.cells,net.links,net.steps,net.miss,100*exp(oldscore)/U,100*exp(BEST_F)/U,elapsed()-tm);
    static Band w;double now=BEST_F;''')
