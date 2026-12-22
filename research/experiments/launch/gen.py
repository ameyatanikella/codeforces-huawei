from pathlib import Path
import sys
d=Path(__file__).parent
original=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=original
tag=sys.argv[1]
s=s.replace('static void anneal(','''static double skip0=0;
static void anneal(''')
s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625;
 int original[505],indexLog=0;
 for(int i=0;i<N;i++)original[s.p[i]]=s.at(i+1);
''')
s=s.replace('   double frac=(t-start)*invDur;fraction=frac;', '''   double share=(t-start)*invDur;
   double frac=skip0+(1.-skip0)*share;fraction=frac;
   if(share>=indexLog*.1){
    int both=0;for(int j=0;j<N;j++)both+=original[s.p[j]]==s.at(j+1);
    fprintf(stderr,"track %d %.6f %.6f %.5f %d\\n",indexLog,100*exp(s.F())/U,100*exp(BEST_F)/U,double(both)/N,win.total);++indexLog;
   }''')
s=s.replace('  if(frac<next||n>=size||n>=M-1)return;', '  if(frac<next||n>=size||n>=M-1)return;')
s=s.replace('   if(mainPass&&shortlist)net.save(s,frac);','   if(mainPass&&shortlist)net.save(s,share);')
s=s.replace('   double cutoff=.82;','''   double cutoff=.82;
   skip0=atof(envs("SKIP","0"));''')
if tag=='probe':
 s=s.replace('   double cutoff=.82;', '''   double cutoff=.82;
   fprintf(stderr,"seed %.8f %.5f\\n",100*exp(cur.F())/U,elapsed());
   if(!getenv("NONE")){
    vector<int> start(N);FILE*f=fopen(getenv("SAVED"),"r");
    if(!f)return 3;
    for(int &v:start){if(fscanf(f,"%d",&v)!=1)return 4;v--;}
    if(!validOrder(start)||fullCost(start)>B)return 5;
    cur.init(start);offerBest(cur);
   }''')
else:
 exec((d/(tag+'.py')).read_text())
Path('bin/launch/'+tag+'.cpp').write_text(s)
