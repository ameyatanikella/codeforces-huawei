from pathlib import Path
d=Path('research/experiments/v66')
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
variant=Path('research/sources/former_names/solver_v64.cpp').read_text()
s=s.replace('static void polish(State&s,double deadline){',variant[variant.index('struct Band{'):variant.index('static void polish(')].replace('struct Band{','struct Learned{').replace(' Band(){',' Learned(){')+'static void polish(State&s,double deadline){')
s=s.replace('int main(){','''static void snapshot(State&s,RNG&r,bool dump){
 FILE*f=fopen(getenv(dump?"SNAP":"LOAD"),dump?"wb":"rb");
 auto io=[&](auto&v){if(dump)fwrite(&v,sizeof(v),1,f);else if(fread(&v,sizeof(v),1,f)!=1)abort();};
 if(!dump)s.p.resize(N);
 for(int&v:s.p)io(v);
 io(memory0);io(r);io(res);io(bid);io(shock);io(net.n);
 for(int k=max(0,net.n-1500);k<net.n;k++)
  for(int j=0;j<N;j++)io(net.p[k][j]);
 fclose(f);
 if(!dump){s.init(s.p);offerBest(s);initQ(10);}
}
int main(){''')
s=s.replace(' vector<pair<string,vector<int>>>seeds;', ''' if(getenv("LOAD")){
  State cur;snapshot(cur,rng,false);double old=cur.F();
  static Band a;static Learned b;
  double start=elapsed();
  if(getenv("ORIG"))a.apply(cur,rng,start+TL);
  else b.apply(cur,rng,start+TL);
  fprintf(stderr,"%.9f\\n",100*exp(old)/U*expm1(cur.F()-old));
  for(int v:cur.p)printf("%d ",v+1);
  return 0;
 }
 vector<pair<string,vector<int>>>seeds;''')
s=s.replace('    static Band w;', '''    if(getenv("SNAP"))snapshot(cur,rng,true);
    static Band w;''')
(d/'replay.cpp').write_text(s)
