from pathlib import Path
s=Path('candidate.cpp').read_text()
s=s.replace('static State stash',Path('gibbs.inc').read_text()+'\nstatic State stash')
s=s.replace(' const int chance=4;', ''' const int chance=4, GRate=atoi(envs("GR","128")),noise=atoi(envs("NOISE","1"));
 therm=atof(envs("GT","1"));baseNoise=atof(envs("GN","1"));lenG=atoi(envs("LEN","7"));keepG=atoi(envs("KEEP","5"));toss=atoi(envs("TOSS","0"));
 if(N>=50)for(double &d:shock){double u=(rng.range(1048576)+.5)/1048576.;d=noise?-log(-log(u)):-log(u);}''')
s=s.replace('  if(shortlist && (rng.s>>60)<(unsigned)mode){','''  if(shortlist&&iters%GRate==0){
   if(!heatBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;
  }else if(shortlist && (rng.s>>60)<(unsigned)mode){''')
Path('lab.cpp').write_text(s)
