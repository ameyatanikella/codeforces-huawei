exec(open('post.py').read())
add('static void polish',inc('sparse'))
analyze('''static Cascade w;w.apply(st,rng,t+TL);printf("%lld %lld %lld %lld %lld",w.total,w.visits,w.legal,w.joins,w.won);''')
rep('    const double f=.949;', '''    static Cascade w;w.apply(cur,rng,TL*.954);
    const double f=.959;''')
rep('double cutoff=.925','double cutoff=atof(envs("CUT",".62"))')
