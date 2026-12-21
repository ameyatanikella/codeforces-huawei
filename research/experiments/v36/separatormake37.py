def separate37(track=True):
    add('static void anneal(State&s,RNG&rng,double deadline',inc('../v37/separator'))
    add(' static Pivot dual;RNG pivotRng(rng.s^0xabb195c18ULL);',' RNG splitRng(rng.s^0x1114dea1928ULL);')
    add('   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)memory0.update(s);','''   if(soft&&crossFour.period&&frac>=crossFour.start&&frac<crossFour.stop&&!(iters&(crossFour.period-1)))
    accepted+=crossFour.drive(s,win,splitRng,price,pressure,1./invT);''')
    if track:
        add(' int period=atoi(envs("STEP4","4096")),style=atoi(envs("RULE4","1"));',' long long calls=0,joined=0,pairs=0,full=0,hits=0,multi=0;')
        add('  auto arc=[&](int i,int j){return junction[i?s.p[i-1]:N][j==N?N:s.p[j]];};','  ++calls;')
        add('   unsigned o=arc(c,c),p=arc(b,d);','   ++joined;pairs+=left.n*right.n;')
        add('     Move m;m.a=x.cut;m.b=b;m.j=d;m.c=y.cut-1;','     ++full;')
        add('  apply(s,w,q);return true;', '  ++hits;multi+=q.m.b-q.m.a>1||q.m.c>q.m.j;')
        add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"FIVE %lld %lld %lld %lld %lld %lld\n",crossFour.calls,crossFour.joined,crossFour.pairs,crossFour.full,crossFour.hits,crossFour.multi);''')
