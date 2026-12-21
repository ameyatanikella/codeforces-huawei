from pathlib import Path
s=Path('base.cpp').read_text()
s=s.replace('static void anneal(',Path('eject.inc').read_text()+'\nstatic void anneal(')
s=s.replace(' const bool adapt=', ''' const unsigned mode=atoi(envs("MODE","5"));int lim=atoi(envs("LIM","3")),rad=atoi(envs("RAD","0"));
 long use=0;
 const bool adapt=''')
s=s.replace('  Move m;\n  if(!propose(s,rng,m,shortlist))continue;', '''  if(shortlist&&mainPass&&(rng.s>>58)<mode){
   Chain t;
   if(!t.pick(s,rng,lim,rad))continue;
   double v=deltaF(s,t.m,1,price)-log(rng.uni()+1e-25)/invT;
   if(v+(soft?win.before(t.m)*pressure:0)<0||!t.shift(s,win,soft,v,pressure))continue;
   ++accepted;++use;
   if(!win.total&&s.cost<=B)offerBest(s);
   continue;
  }
  Move m;
  if(!propose(s,rng,m,shortlist))continue;''')
s=s.replace(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr," %ld/%ld/%ld",use,accepted,iters);\n BADN=0;\n}')
Path('lab.cpp').write_text(s)
