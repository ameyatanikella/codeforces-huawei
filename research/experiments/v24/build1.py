exec(open('base.py').read())
pre('static State stash',Path('retry.inc').read_text())
pre(' const int liftR=', ''' nextK=atoi(envs("NK","12"));stepK=atoi(envs("SK","5"));
 const double lose=atof(envs("X","1.6")); const int branch=atoi(envs("BR","3"));''')
rep('   if(d+coin+pressure*old<=0)continue;', '''   if(d+coin+pressure*old<=0){
    if(!m.type&&int(rng.s>>43&15)<branch&&d+coin*lose>0&&pairStep(s,win,m,d+coin,price,pressure,rng)){
     ++accepted;if(!win.total)offerBest(s);
    }
    continue;
   }''')
pre(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr," %ld/%ld",retryOK,retryCnt);')
put('lab.cpp')
