exec(open('post.py').read())
add('static void polish',inc('ribbon'))
analyze('''for(int i=0;i<4096;i++)coins[i]=-log((i+.5)/4096.);
  Ribbon w;w.apply(st,rng,t+TL);printf("%lld %lld %lld %lld %lld",w.tries,w.nodes,w.altered,w.accepted,w.won);''')
rep('    const double f=.949;', '''    Ribbon w;w.apply(cur,rng,TL*.954);
    const double f=.959;''')
rep('double cutoff=.925','double cutoff=atof(envs("CUT",".62"))')
