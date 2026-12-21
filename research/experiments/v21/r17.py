from pathlib import Path
s=Path("candidate.cpp").read_text()
s=s.replace('static void rerank(',Path('reprice.inc').read_text()+'\nstatic void rerank(')
s=s.replace(' const int local=1;', ''' const int local=1;
 const double mul=atof(envs("MUL",".42")),reach=atof(envs("REACH",".45"));
 int every=atoi(envs("EVERY","16")),morph=atoi(envs("MORPH","0")),id=0;''')
s=s.replace('     rerank(s,u);','''     if(!(iters&(every*512-1))){
      ballot(s,id,mul,reach,morph);id=(id+1)%N;
     }
     rerank(s,u);''')
Path('lab.cpp').write_text(s)
