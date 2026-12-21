def install121():
    lines=Path('cfstat/chain121_weights.csv').read_text().splitlines()
    coef={int(k):','.join(f'{float(x):.8g}' for x in v)for k,*v in (q.split(',')for q in lines)}
    for m in [14,16]:assert len(coef[m].split(','))==16
    part=inc('sequence_main').replace('UNARY121',coef[14]).replace('PAIRED121',coef[16])
    add('static void anneal(State&s,RNG&rng,double deadline',inc('sequence121')+part)
    rep('    if((iters&8191)==0)updateCoalitions(s,rng);','''    if((iters&8191)==0){
     updateCoalitions(s,rng);
     if(soft&&mainPass)pattern.update(s,win,frac);
    }''')
    add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"BREAKS %lld %lld %lld %.7g\n",pattern.calls,pattern.chosen,pattern.moves,pattern.mean);''')
