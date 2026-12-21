exec(open('post.py').read())
add('static void polish',inc('band'))
analyze('''static Band w;w.apply(st,rng,t+TL);printf("%lld %lld %lld %lld %lld",w.calls,w.visits,w.checked,w.joined,w.won);''')
rep('    const double f=.949;', '''    static Band w;w.apply(cur,rng,TL*.954);
    const double f=.959;''')
rep('double cutoff=.925','double cutoff=atof(envs("CUT",".62"))')
