from pathlib import Path
root=Path('/Users/ameya/Downloads/files/routing');w=Path('/tmp/routing_direction_940');s=(root/'solver_v3_1.cpp').read_text()
s=s.replace('static bool BLOCK_MOVES = true;', (w/'blockswap.inc').read_text()+'\nstatic bool BLOCK_MOVES = true;')
s=s.replace('static bool propose(const State &s, RNG &rng, Move &m) {','''static bool propose(const State &s, RNG &rng, Move &m) {
    if(NEW_BLOCK_RATE>0 && N>=5 && rng.uni()<NEW_BLOCK_RATE) {
        int a=rng.range(N),la=1+rng.range(6),lb=1+rng.range(6),c;
        if(a>0 && !preferred[s.p[a-1]].empty() && rng.uni()<.6) {
            const auto&v=preferred[s.p[a-1]];c=s.pos[v[rng.range(1+rng.range(v.size()))]];
            if(c<a){swap(a,c);swap(la,lb);}
        } else c=a+la+1+pickDist(rng);
        int b=a+la,d=c+lb;if(b>=c||d>N)return false;
        m.type=2;m.a=a;m.b=b*N+c;m.c=d-1;deltaDistantBlocks(s,m);return true;
    }''')
s=s.replace('return m.type == 0 ? feasibleBlock(s, m) : feasibleSwap(s, m);','return m.type == 2 ? feasibleDistantBlocks(s,m) : m.type == 0 ? feasibleBlock(s, m) : feasibleSwap(s, m);')
s=s.replace('    if (m.type == 0)\n        applyBlock(s, m);','    if(m.type==2) applyDistantBlocks(s,m);\n    else if (m.type == 0)\n        applyBlock(s, m);')
s=s.replace('    BLOCK_MOVES = atoi(envs(', '    NEW_BLOCK_RATE=atof(envs("ROUTE_NEW_BLOCK","0"));\n    BLOCK_MOVES = atoi(envs(')
s=s.replace('            anneal(cur, rng, TL * 0.72, 0.7);','''            int restarts=atoi(envs("ROUTE_RESTARTS","1"));
            if(restarts<=1) anneal(cur,rng,TL*.72,.7);
            else {
                double start=elapsed(),finish=TL*.72;
                for(int round=0;round<restarts&&elapsed()<finish;++round) {
                    if(round && !BEST.p.empty())cur=BEST;
                    double share=round==0?.5:.5*round/(restarts-1);
                    double deadline=round==0?start+(finish-start)*.5:start+(finish-start)*(.5+share);
                    anneal(cur,rng,deadline,round==0?.7:.18);
                }
            }''')
(w/'experiment.cpp').write_text(s)
