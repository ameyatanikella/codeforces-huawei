exec(open('rolling.py').read())
exec(open('seal.py').read())
# Use the working center of the strongest early prototype.
clean(keep=1)
preset("1122110011110112212201",{0:3,2:2.34,3:.061,4:.74,5:.805,6:.49,7:.035,9:.987,10:.060,12:1,13:7,14:.779,15:.873,18:3,19:.75,20:270,21:17},dict(ROWS=2000,BEG=.52))
rep(' int size=2000,follow=0;', ' int size=atoi(envs("ROWS","2000")),follow=0;')
rep('double start=0.52,next=start;', 'double start=atof(envs("BEG",".52")),next=start;')
rep('   double cutoff=0.779;', '   double cutoff=atof(envs("STOP",".779"));')
rep('    if(net.n)net.solve(cur,min(TL*.945,tm+TL*.028));','    if(net.n)net.solve(cur,min(TL*.975,tm+TL*.028));')
rep('    w.apply(cur,rng,TL*.98);', '''    double now=BEST_F;
    if(atoi(envs("RUNB","1")))w.apply(cur,rng,TL*.98);
    fprintf(stderr,"SCAN %lld %lld %lld %.9f %.9f\\n",w.calls,w.visits,w.won,100*exp(now)/U,100*exp(BEST_F)/U);''')
