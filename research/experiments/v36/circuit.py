exec(open('post.py').read())
add('static void polish',inc('circuit'))
analyze('''static Circuit w;w.run(st,rng,t+TL);printf("%lld %lld %lld %lld %lld",w.scans,w.seen,w.passed,w.legal,w.hits);''')
