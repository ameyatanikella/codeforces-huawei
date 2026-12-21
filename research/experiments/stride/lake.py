# A record-to-record controller that bounds cumulative score loss and
# changes the heat supply according to the recent feasible frontier.
inject('static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){', '''
static double lakeOpen=atof(envs("OPEN",".41")),water=atof(envs("WATER","7")),steep=atof(envs("STEEP",".52")),thaw=atof(envs("THAW",".75"));
static int archiveK=atoi(envs("ARCH","64")),rebootK=atoi(envs("REBOOT","0"));
''')
change('double nextMerge=.625;', '''double nextMerge=.625;
 static double stored[1024];
 static State banked;
 static WindowPenalty savedWin;
 double highWater=-1e9,bankFee=0.,bankPressure=0.;
 int days=0,age=0;
''')
change('invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));', '''invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&frac>=lakeOpen){
    // Draw heat from a finite reservoir, measured in units of the
    // current temperature. A sustained drawdown cools the search.
    double now=s.F()-pressure*win.total-(price-1)*s.cost*INV_B;
    if(days){
     highWater-=(price-bankFee)*banked.cost*INV_B+(pressure-bankPressure)*savedWin.total;
    }
    bankFee=price;bankPressure=pressure;
    if(now>highWater){
     banked=s;savedWin=win;age=0;highWater=now;
    }
    double margin=max(1.,water*(1+2*(1-frac)));
    double draw=(highWater-now)*invT;
    if(rebootK&&++age>rebootK&&draw>margin*1.2){
      s=banked;win=savedWin;age=0;draw=0;
    }
    int i=days++%archiveK;
    double slack=(days<=archiveK?0.:(now-stored[i])*invT);
    stored[i]=now;
    double credit=clamp(1.-draw/margin,-2.,1.);
    double swing=clamp(slack/margin,-1.,1.);
    invT*=exp(-steep*(thaw*credit+(1-thaw)*swing));
   }''')
change('double cutoff=.82;', '''int mobility=0;
   for(int i=0;i<N;++i)mobility+=hi[i]-lo[i];
   double cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;''')
change('static double stored[1024];','static double stored[1024],bill[1024],fine[1024];')
change('double slack=(days<=archiveK?0.:(now-stored[i])*invT);\n    stored[i]=now;', '''double slack=days<=archiveK?0.:(now-stored[i]+pressure*fine[i]+(price-1)*bill[i])*invT;
    stored[i]=s.F();bill[i]=s.cost*INV_B;fine[i]=win.total;''')
