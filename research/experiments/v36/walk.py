exec(open("post.py").read())
add('static void polish',inc('linked'))
analyze('''Walker w;w.search(st,rng,t+TL);printf("%lld %lld %lld %lld %lld %d",w.inspected,w.started,w.steps,w.pivots,w.won,w.bestdepth);''')
rep('    const double f=.949;', '''    Walker w;w.search(cur,rng,TL*.954);
    const double f=.959;''')
rep('double cutoff=.925','double cutoff=atof(envs("CUT",".62"))')
