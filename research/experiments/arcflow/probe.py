from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
i=s.index(' vector<pair<string,vector<int>>>seeds;',s.index('int main('))
s=s[:i]+'''
 initQ(13);State cur;vector<int>p(N);
 FILE*fin=fopen(getenv("FILE"),"r");
 for(int &x:p){if(fscanf(fin,"%d",&x)!=1)return 1;--x;}fclose(fin);
 if(!validOrder(p))return 2;
 if(getenv("DAMAGE"))for(int j=0;j<N*5;j++){
   int a=rng.range(N-2),b=min(N-1,a+1+rng.range(14));
   swap(p[a],p[b]);if(!validOrder(p)||fullCost(p)>B)swap(p[a],p[b]);
 }
 cur.init(p);offerBest(cur);double start=cur.F();
 static ThreadDP w;int tries=0,wins=0;
 double stop=elapsed()+TL;
 while(elapsed()<stop){
  wins+=w.run(cur,rng,tries%5);tries++;
 }
 printf("%d %d %.9f %lld %lld\\n",tries,wins,(exp(cur.F())-exp(start))*100/U,w.tests,w.valid);
}
'''
s=s.replace('int main(',Path('research/experiments/arcflow/thread.inc').read_text()+'\nint main(')
Path('research/experiments/arcflow/probe.cpp').write_text(s)
