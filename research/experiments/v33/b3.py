exec(open('base.py').read())
pre('static State stash[64];',Path('slide.inc').read_text())
pre(' const double lose=2.4;', ''' const int every=atoi(envs("EVERY","512")),span=atoi(envs("SPAN","1")),tries=atoi(envs("TRIES","6"));
 const double fuzz=atof(envs("FUZZ","1.2")),beginS=atof(envs("FROM",".3"));''')
rep('  if(shortlist&&iters%GRate==0){','''  if(soft&&(iters&(every-1))==7&&win.total&&fraction>=beginS){
   if(!slide(s,win,rng,m,1/invT,price,pressure,span,tries,fuzz))continue;
  }else if(shortlist&&iters%GRate==0){''')
put()
