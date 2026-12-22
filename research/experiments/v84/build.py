from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('static bool chainStep(', '''static double outRef[505],inRef[505];
static long nChain=0;
static bool chainStep(''').replace(' int old=w.before(m);\n oldKey',' ++nChain;\n int old=w.before(m);\n oldKey')
s=s.replace('double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001);','double z=(e&524287)*.001*s.invQG-.000002*(e>>19)-outRef[x]-inRef[y];')
s=s.replace(' double nextMerge=.625;', ''' const double learn=atof(envs("LEARN",".75"))*.5,emaW=atof(envs("EW",".065")),priorW=atof(envs("PRIOR","0"));
 for(int u=0;u<N;u++)outRef[u]=res[u]*priorW,inRef[u]=bid[u]*priorW;
 double nextMerge=.625;''')
s=s.replace('   if(mainPass&&shortlist&&frac>=.08','''   if(learn&&soft&&!(iters&8191)){
    double rate=iters?emaW:1.;
    for(int i=1;i<N;++i){
     int a=s.p[i-1],b=s.p[i];
     uint32_t h=junction[a][b];
     double edge=learn*((h&524287)*.001*s.invQG-(h>>19)*.000002);
     outRef[a]+=rate*(edge+priorW*res[a]-outRef[a]);
     inRef[b]+=rate*(edge+priorW*bid[b]-inRef[b]);
    }
   }
   if(mainPass&&shortlist&&frac>=.08''')
s=s.replace(' BADN=0;\n}', ''' if(getenv("TRACE84"))fprintf(stderr,"%ld %ld %ld\\n",iters,nChain,accepted);
 BADN=0;
}''')
Path('research/sources/former_names/solver_v84.cpp').write_text(s)
