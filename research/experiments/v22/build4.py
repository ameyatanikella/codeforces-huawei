from pathlib import Path
s=Path('base.cpp').read_text()
s=s.replace('static void anneal(',Path('floor.inc').read_text()+'\nstatic void anneal(')
s=s.replace(' const bool adapt=', ''' const double rank=atof(envs("RANK",".075")),lam=atof(envs("LAM",".8")),delay=atof(envs("START",".22")),hold=atof(envs("HOLD",".58")),end=atof(envs("END",".89"));
 double amp=0,inc=atof(envs("UP","1"));
 int stage=-1;
 const bool adapt=''')
s=s.replace('   if(N>=20&&(iters&16383)==0){','''   if(mainPass&&shortlist&&frac>=delay&&frac<end){
    if(int(frac*7)>stage){stage=int(frac*7);relaxArcs(s,rank,lam,scale);}
    amp=min(1.,(end-frac)/(end-hold));
   }else amp=0;
   if(N>=20&&(iters&16383)==0){''')
s=s.replace('  double d=deltaF(s,m,1,price);','''  double d;
  if(amp&&m.type==0){
   if(s.cost+m.dC>B&&m.dC>0)continue;
   d=newValue(s,m,amp)-price*m.dC*INV_B;
  }else d=deltaF(s,m,1,price);''')
s=s.replace('double target=(shortlist?', 'double target=(amp?inc:1)*(shortlist?')
s=s.replace('&&shortlist&&s.cost','&&shortlist&&s.cost')
s=s.replace(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr," %ld/%ld",accepted,iters);\n BADN=0;\n}')
Path('lab.cpp').write_text(s)
