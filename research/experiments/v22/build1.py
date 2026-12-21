from pathlib import Path
s=Path('base.cpp').read_text()
s=s.replace('static void anneal(',Path('tri.inc').read_text()+'\nstatic void anneal(')
s=s.replace(' const bool adapt=', ''' KT=atoi(envs("KT","6"));DT=atoi(envs("DT","5"));CM=atoi(envs("CHECK","1"));NR=atoi(envs("NR","4"));BI=atoi(envs("BI","6"));
 int every=atoi(envs("EVERY","256")),cursor=0;
 double ratef=atof(envs("RATE","1.25"));
 const bool adapt=''')
s=s.replace('    if((iters&511)==0){', '''    if(mainPass&&!(iters&(every-1))){triangle(s,cursor);cursor=(cursor+1)%N;}
    if((iters&511)==0){''')
s=s.replace('  if(!propose(s,rng,m,shortlist))continue;','''  if(mainPass&&shortlist&&int(rng.s>>60)<BI){
    if(!tryTri(s,rng,m))continue;
  }else if(!propose(s,rng,m,shortlist))continue;''')
s=s.replace('double target=(shortlist?', 'double target=(shortlist&&mainPass?ratef:1)*(shortlist?')
s=s.replace(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr," %ld/%ld",accepted,iters);\n BADN=0;\n}')
Path('lab.cpp').write_text(s)
