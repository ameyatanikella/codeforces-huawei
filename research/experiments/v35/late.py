code=Path('project.inc').read_text().replace('sep[506],','')
rep('static State stash',code+'\nstatic State stash')
exec(Path('pfix.py').read_text())
rep('double deadline,double heat=1.0,double mu0=0.0){', 'double deadline,double heat=1.0,double mu0=0.0,double tail=0){')
rep(' double fraction=0;', ''' const int turns=atoi(envs("ROUNDS","2")),gap=(1<<atoi(envs("LOGP","14")))-1;
 const double boost=atof(envs("HEAT","2.2")),endTemp=atof(envs("LOW",".48")),early=atof(envs("EARLY",".96"));
 double anchor=0,anchorP=0,local=0,beforeF=0;
 int part=-1;
 double fraction=0;''')
rep('   if(t>deadline)break;\n   double frac=(t-start)*invDur;fraction=frac;', '''   if(t>(soft?max(tail,deadline):deadline))break;
   double frac=(t-start)*invDur;
   if(soft&&frac>=stopsoft&&tail>deadline&&!BEST.p.empty()){
    if(part<0){
     anchor=1/invT;anchorP=pressure;beforeF=BEST_F;
    }
    double z=turns*(t-(start+(deadline-start)*stopsoft))/(tail-start-(deadline-start)*stopsoft);
    local=z-int(z);
    if(int(z)!=part){
     part=int(z);
     s=BEST;win.total=0;win.init(s);
     feasibleSamples=0;
    }
    frac=stopsoft-.00001;
   }
   fraction=frac;''')
rep('    double u=frac/stopsoft;', '''    if((frac>=early||part>=0)&&win.total&&!(iters&gap))project(s,40,part>=0?tail:deadline);
    double u=frac/stopsoft;''')
rep('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(part>=0){
    invT=1/(anchor*boost*pow(endTemp/boost,local));
    pressure=anchorP*(.75+local*local*1.9);
   }''')
rep(' closeWindows();\n offerBest(s);',''' if(part>=0)project(s,80,tail+.001);
 closeWindows();
 offerBest(s);
 fprintf(stderr,"%d %d %d %.7g %.7g\\n",projections,paths,records,valueP,part<0?0:(exp(BEST_F)-exp(beforeF))*100/U);''')
rep('anneal(cur,rng,TL*(N<50?.962:cutoff),.7);','''double tail=atof(envs("TAIL",".956"));
   anneal(cur,rng,TL*(N<50?.962:cutoff),.7,0,tail*TL);''')
rep('    const double f=.949;', '    const double f=min(.970,max(.949,tail+.012));')
