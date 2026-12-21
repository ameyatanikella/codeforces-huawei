exec(open("base.py").read())
pre('static void assignFragments(',Path('shiftgraph.inc').read_text())
rep('   double cutoff=.925,until=.974;','''   glen=atoi(envs("LEN","4"));rounds=atoi(envs("K","5"));grace=atoi(envs("TOL","0"));
   double cutoff=atof(envs("CUT",".925")),until=atof(envs("UNTIL",".95"));''')
pre('   const double maomStop=TL*0.985;', '''   if(N>=50&&!BEST.p.empty()){
    int k=2;
    double end=TL*.98;
    while(elapsed()<end){
     if(!transfer(cur,k,end)&&++k>glen)break;
    }
   }''')
pre(' const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;', ''' if(getenv("LOG"))fprintf(stderr,"%d/%d/%.7f",nG,passesG,savedG);''')
put("lab.cpp")
