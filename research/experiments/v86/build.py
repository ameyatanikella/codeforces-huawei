from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('static void anneal(',Path('research/experiments/v86/meet.inc').read_text()+'\nstatic void anneal(')
s=s.replace(' double nextMerge=.625;', ''' Meet meet;RNG sep(rng.s^78127893);
 meet.span=atoi(envs("SPAN","4"));meet.tries=atoi(envs("COUNT","4"));
 int each=atoi(envs("FREQ","256"));
 double nextMerge=.625;''')
s=s.replace('  extension=recovery/invT;', '''  if(soft&&fraction>.05&&!(iters&(each-1))&&meet.run(s,win,sep,invT,price,pressure))++accepted;
  extension=recovery/invT;''')
s=s.replace(' BADN=0;\n}', ''' if(getenv("CHECK86"))fprintf(stderr,"%ld %d %d %d\\n",iters,meet.calls,meet.valid,meet.applied);
 BADN=0;
}''')
Path('research/sources/former_names/solver_v86.cpp').write_text(s)
