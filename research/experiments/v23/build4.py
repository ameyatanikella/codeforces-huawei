from pathlib import Path
exec(Path("build1.py").read_text().split("rep('static void polish")[0])
rep('static void anneal(',Path('pocket.inc').read_text().replace('a>=b&&a<=c','(a>=b&&a<=c)')+'\nstatic void anneal(')
rep(' const bool adapt=', ''' bw=atoi(envs("BW","12"));bl=atoi(envs("BL","12"));recv=atof(envs("PAY",".49"));deleteW=atof(envs("GAIN",".24"));reachW=atof(envs("RW",".43"));
 const int rateB=atoi(envs("PART","4")),interval=atoi(envs("REFRESH","256"));
 long hit=0,chosen=0;
 const double heatB=atof(envs("TEMP","1"));
 const bool adapt=''')
rep(' bool soft=mainPass',''' if(shortlist){
  double inv=1./QG_EST;
  for(int i=0;i<N;i++){
   nb[i]=0;
   for(int j=0;j<N;j++)ee[i][j]=clamp(int((sv(i,j)*inv-.002*rv(i,j)+.002)*52000/(100*inv+.002)),0,65535);
  }
 }
 bool soft=mainPass''')
rep('    if((iters&511)==0){','''    if(iters%interval==0)refreshBridges(s,(iters/interval)%N);
    if((iters&511)==0){''')
rep('  if(!propose(s,rng,m,shortlist))continue;','''  bool probing=shortlist&&int(rng.s>>60)<rateB;
  if(probing){if(!bridgeMove(s,rng,m))continue;chosen++;}
  else if(!propose(s,rng,m,shortlist))continue;''')
rep('double target=(shortlist?', 'double target=heatB*(shortlist?')
rep('  accepted++;','  accepted++;hit+=probing;')
rep(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr," %ld/%ld %ld/%ld",hit,chosen,accepted,iters);\n BADN=0;\n}')
Path('lab.cpp').write_text(s)
