exec(open('core.py').read())
pre('static State stash[64];',Path('holes.inc').read_text())
pre(' const double lose=2.4;', ''' stepH=atoi(envs("LEN","6"));reachH=atoi(envs("K","8"));detour=atof(envs("LOSS",".7"));penaltyH=atof(envs("P","1"));
 const int hStep=atoi(envs("STEP","128"));const double hStart=atof(envs("AT",".36"));''')
pre('  if(shortlist&&iters%GRate==0){','''  if(soft&&fraction>hStart&&iters%hStep==13){
   int i=BADN&&rng.range(2)?s.pos[BADA[rng.range(BADN)]]+rng.range(2):rng.range(N);
   if(i<N&&hole(s,win,i,coins[rng.next()&4095]/invT,price)){
    accepted++;if(!win.total)offerBest(s);
   }
   continue;
  }''')
put("lab.cpp")
