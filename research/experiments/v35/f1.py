rep('static State stash',Path('fold.inc').read_text()+'\nstatic State stash')
rep(' double fraction=0;', ''' const int size=atoi(envs("SIZE","14")),interval=(1<<size)-1,steps=atoi(envs("STEPS","4096")),span=atoi(envs("SPAN","3"));
 const double hot=atof(envs("HOT",".135")),startF=atof(envs("BEGIN",".4"));
 int ok=0,total=0;
 double fraction=0;''')
rep('    double u=frac/stopsoft;', '''    if(!(iters&interval)&&frac>=startF&&frac<stopsoft){
     int m=min(N,20+rng.range(45)),n=min(N,m*(1+rng.range(span))),l=rng.range(N-n+1);
     ok+=fold(s,win,rng,l,l+n,m,steps,max(1.2/invT,hot*scale),price,pressure,deadline);total++;
    }
    double u=frac/stopsoft;''')
rep(' closeWindows();\n offerBest(s);',' fprintf(stderr,"%d %d %ld\\n",ok,total,iters);\n closeWindows();\n offerBest(s);')
