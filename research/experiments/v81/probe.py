from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
i=s.index(' vector<pair<string,vector<int>>>seeds;',s.index('int main('))
s=s[:i]+'''
 initQ(13);State cur;vector<int>p(N);
 FILE*fin=fopen(getenv("FILE"),"r");
 for(int &x:p){if(fscanf(fin,"%d",&x)!=1)return 1;--x;}fclose(fin);
 if(!validOrder(p))return 2;
 cur.init(p);offerBest(cur);double start=cur.F();
 static Cuts w;int tries=0,wins=0;
 double stop=elapsed()+TL;
 while(elapsed()<stop){
  wins+=w.run(cur,rng,tries%4);tries++;if(tries>wins)break;
 }
 printf("%d %d %.9f %ld %ld %ld %ld\\n",tries,wins,(exp(cur.F())-exp(start))*100/U,w.trials,w.checks,w.live,w.legal);
}
'''
s=s.replace('int main(',Path('research/experiments/v81/cuts.inc').read_text()+'\nint main(')
Path('research/experiments/v81/probe.cpp').write_text(s)
