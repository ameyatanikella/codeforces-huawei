code=Path('project.inc').read_text().replace('sep[506],','')
rep('static State stash',code+'\nstatic State stash')
rep(' double fraction=0;', ''' const int wd=atoi(envs("WD","64")),pType=atoi(envs("PT","0")),mask=(1<<atoi(envs("LOGP","16")))-1;
 double fraction=0;''')
rep('    double u=frac/stopsoft;', '''    if((pType&1)&&frac>.48&&win.total&&!(iters&mask)){
     if(project(s,wd,deadline)&&(pType&2)){
      s=BEST;win.total=0;win.init(s);
     }
    }
    double u=frac/stopsoft;''')
rep('    const double f=.949;', '''    if(atoi(envs("PT","0"))<4){
     int wd=atoi(envs("WD","64"));
     for(int j=0;j<min(ns,64)&&elapsed()<TL*.94;j++)
      project(stash[(ns-1-j)%64],wd,TL*.94);
     cur=BEST;
    }
    fprintf(stderr,"%d %d %d %g\\n",projections,paths,records,valueP);
    const double f=.949;''')
