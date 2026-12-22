from pathlib import Path
folder=Path('research/experiments/v57')
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('int main(){',(folder/'pool.inc').read_text()+'\nint main(){')
s=s[:s.index(' vector<pair<string,vector<int>>>seeds;')]+''' FILE* f=fopen(getenv("PROBE"),"r");vector<int>p(N);
 for(int&u:p){fscanf(f,"%d",&u);--u;}
 State s;s.init(p);double old=s.F();edgePrices(s.invQG);
 if(N>15)reinsert(s,rng,elapsed()+TL,atoi(envs("K","7")),atoi(envs("MODE","2")));
 fprintf(stderr,"%.7f\\n",100*exp(old)/U*expm1(s.F()-old));
 for(int u:s.p)printf("%d ",u+1);
}'''
(folder/'probe.cpp').write_text(s)
