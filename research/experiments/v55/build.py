from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s[:s.index('// A beam over arbitrary')]+Path('research/experiments/v55/dp.inc').read_text()+s[s.index('static void polish(State&s,double deadline){'):]
s=s.replace('    static Band w;\n    w.apply(cur,rng,TL*.98);','    if(narrow)frontierDP(cur,TL*.98,8192);')
s=s.replace('   double cutoff=.82;', '''   int width=0;for(int k=0;k<N;k++){
    int count=0;for(int v=0;v<N;v++)count+=lo[v]<=k&&k<=hi[v];
    width=max(width,count);
   }
   bool narrow=width<=30;
   double cutoff=narrow?.78:.974;''')
s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625;
 double onset=atof(envs("ON",".62")),cycle=atof(envs("CY",".085")),floorT=atof(envs("FT",".6"));
 double restart=onset;
 bool cyclic=mainPass&&soft&&N>=100;
 ''').replace('   if(soft&&dual.mode', '''   double age=frac;
   if(cyclic){
    frac=fraction=age<onset?age*.96/onset:.96;
    if(age>=restart&&!BEST.p.empty()){
     restart+=cycle;
     s=BEST;win.total=0;win.init(s);soft=true;
     control=max(control,.4);
     ema=-1;
    }
    if(age>=onset){
     double phase=clamp(1-(restart-age)/cycle,0.,1.);
     frac=fraction=.74+.259*phase;
    }
   }
   if(soft&&dual.mode''').replace('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(cyclic&&age>=onset)invT/=floorT;''')
Path('research/sources/former_names/solver_v55.cpp').write_text(s)
