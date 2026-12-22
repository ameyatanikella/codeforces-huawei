from pathlib import Path
d=Path('research/experiments/v58')
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s[:s.index(' vector<pair<string,vector<int>>>seeds;')]+''' FILE* f=fopen(getenv("PROBE"),"r");vector<int>p(N);
 for(int&u:p){fscanf(f,"%d",&u);--u;}
 State s;s.init(p);double old=s.F();edgePrices(s.invQG);initQ(10);
 for(double &d:shock){double u=(rng.range(1048576)+.5)/1048576.;d=-log(-log(u));}
 static Band w;
 w.width=atoi(envs("W","244"));w.chance=atof(envs("C",".81"));w.span=atoi(envs("SP","112"));w.mix=0;
 double start=elapsed();
 for(int i=1;i<=4;i++){
  w.apply(s,rng,start+TL*i/4);
  fprintf(stderr,"%.7f ",100*exp(old)/U*expm1(s.F()-old));
 }
 for(int u:s.p)printf("%d ",u+1);
}'''
(d/'probe.cpp').write_text(s)
