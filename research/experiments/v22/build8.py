from pathlib import Path
exec(Path('setup_four.py').read_text().split("insert(' const bool adapt")[0])
insert('static inline bool four(',Path('pair.inc').read_text())
rep(' if((r&24)&&PREFN[u])',''' if(int(r>>60)<blend&&pairsN[u])y=s.pos[opp[u][rng.range(pairsN[u])]];
 else if((r&24)&&PREFN[u])''')
rep(' const bool adapt=', ''' const int mode=atoi(envs("MODE","3")),width=atoi(envs("WIDTH","4")),bias=atoi(envs("BIAS","6"));
 take=atoi(envs("TAKE","2"));blend=atoi(envs("BLEND","13"));presort=atoi(envs("PRE","1"));
 const double stopsoft=atof(envs("SOFT",".85")),ch=atof(envs("CH","1"));
 long yes=0;
 const bool adapt=''')
rep('    double u=frac/0.85;', '    double u=frac/stopsoft;')
rep('control*exp(.10*(.18-', 'control*exp(.10*(.18*ch-')
rep('     rerank(s,(u+1)%N);', '''     rerank(s,(u+1)%N);
     if(blend){paired(s,u);paired(s,(u+1)%N);}''')
rep('  if(!propose(s,rng,m,shortlist))continue;', '''  if(shortlist&&int(rng.s>>60)<mode){
   if(!four(s,rng,m,width,bias))continue;
  }else if(!propose(s,rng,m,shortlist))continue;''')
rep('  accepted++;','  if(m.type==2)++yes;\n  accepted++;')
rep(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr," %ld/%ld/%ld",yes,accepted,iters);\n BADN=0;\n}')
Path("lab.cpp").write_text(s)
