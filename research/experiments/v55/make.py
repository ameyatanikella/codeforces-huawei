from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s[:s.index('// A beam over arbitrary')]+Path('research/experiments/v55/dp.inc').read_text()+s[s.index('static void polish(State&s,double deadline){'):]
s=s.replace('    static Band w;\n    w.apply(cur,rng,TL*.98);','    frontierDP(cur,TL*.98,2048);')
s=s.replace(' vector<pair<string,vector<int>>>seeds;', ''' if(getenv("PROBE")){
  FILE* f=fopen(getenv("PROBE"),"r");vector<int>p(N);
  for(int&u:p){fscanf(f,"%d",&u);--u;}
  State s;s.init(p);double old=s.F();edgePrices(s.invQG);
  frontierDP(s,2,8192);
  fprintf(stderr,"%.5f %.3f\\n",100*exp(old)/U*expm1(s.F()-old),elapsed());
  for(int u:s.p)printf("%d ",u+1);
  return 0;
 }
 vector<pair<string,vector<int>>>seeds;''')
Path('research/experiments/v55/probe.cpp').write_text(s)
