from pathlib import Path
s=Path('base.cpp').read_text()
s=s.replace('static void anneal(',Path('recall.inc').read_text()+'\nstatic void anneal(')
s=s.replace(' const bool adapt=', ''' flagH=atoi(envs("FLAG","3"));maxGap=atoi(envs("GAP","18"));capH=atoi(envs("CAP","4"));depthH=atoi(envs("DEPTH","3"));
 int hit=0;double step=atof(envs("RATE","1")),hold=atof(envs("SOFT",".85"));
 const bool adapt=''')
s=s.replace('      recent.save(peak);','''      for(int i=0;i<N;i++)invhist[peak.p[i]][recent.slot]=peak.at(i-1);
      recent.save(peak);''')
s=s.replace('  if(!propose(s,rng,m,shortlist))continue;', '''  bool via=shortlist&&recent.count==16&&int(rng.s>>60)<capH;
  if(via){if(!bridge(s,rng,m))continue;}
  else if(!propose(s,rng,m,shortlist))continue;''')
s=s.replace('  accepted++;','  hit+=via;accepted++;')
s=s.replace('double target=(shortlist?', 'double target=(mainPass?step:1)*(shortlist?')
s=s.replace('double u=frac/0.85;','double u=frac/hold;')
s=s.replace(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr," %d/%ld/%ld",hit,accepted,iters);\n BADN=0;\n}')
Path('lab.cpp').write_text(s)
