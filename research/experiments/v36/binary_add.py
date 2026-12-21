def binary(trace=True,ranks=True):
    if ranks:
        rep(' int next[505][16];',' int next[505][16];\n int16_t rank[505][16];')
        rep('next[s.p[i]][slot]=s.at(i+1);','next[s.p[i]][slot]=s.at(i+1),rank[s.p[i]][slot]=i;')
    add('static void anneal(State&s,RNG&rng,double deadline',inc('binary_move'))
    add(' for(;;iters++){',' Divide partition;RNG groupRng(rng.s^0x16579d56432ULL);')
    add('   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)memory0.update(s);','''   if(soft&&partition.policy&&frac>=partition.start&&frac<.982&&!(iters&(partition.step-1))
       &&partition.run(s,win,groupRng,price,pressure,invT))++accepted;''')
    if trace:
        add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"PARTITION %lld %lld %lld %lld %lld %lld %lld %lld\n",partition.runs,partition.anchors,partition.trials,partition.pay,partition.accepted,partition.first,partition.legal,partition.benefit);''')
