from pathlib import Path
s=Path('base.cpp').read_text()
s=s.replace('static void anneal(',Path('lean.inc').read_text()+'\nstatic void anneal(')
s=s.replace(' const bool adapt=', '''const int fast=atoi(envs("FAST","14"));
 const double frequent=atof(envs("RATE","1")),markup=atof(envs("UP","1")),chg=atof(envs("SOFT",".85"));
 const bool adapt=''')
s=s.replace(' bool soft=mainPass',' if(shortlist)prepare(shortlist);\n bool soft=mainPass')
s=s.replace('     rerank(s,(u+1)%N);','     rerank(s,(u+1)%N);refresh(u,shortlist);refresh((u+1)%N,shortlist);')
s=s.replace('  if(!propose(s,rng,m,shortlist))continue;', '''  if(shortlist&&int(rng.s>>60)<fast){
   if(!chooseFast(s,rng,m))continue;
  }else if(!propose(s,rng,m,shortlist))continue;''')
s=s.replace('double target=(shortlist?', 'double target=(mainPass?frequent:1)*(shortlist?')
s=s.replace('price=1.0+extra','price=1.0+markup*extra').replace('double u=frac/0.85;', 'double u=frac/chg;')
s=s.replace(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr," %ld/%ld",accepted,iters);\n BADN=0;\n}')
s=s.replace('   double coin=rng.uni();','   double coin=coinCost[rng.next()>>52]/invT;')
s=s.replace('if(coin>=fastAccept((d+pressure*old)*invT))','if(coin+d+pressure*old<=0)').replace('return coin>=fastAccept((d-pressure*x)*invT);','return coin+d<=pressure*x;')
s=s.replace('if(!(d>=0)&&!(rng.uni()<fastAccept(d*invT)))continue;', 'if(d<0&&d*invT+coinCost[rng.next()>>52]<=0)continue;')
s=s.replace('if(shortlist)prepare(shortlist);','prepare(shortlist);')
Path('lab.cpp').write_text(s)
