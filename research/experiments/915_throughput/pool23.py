from pathlib import Path
s=Path('hyb3b.cpp').read_text()
s=s.replace('LX\nint main()', '''// Build a family of precedence-aware starts. Price each job by
// the unavoidable Smith-order inversion bill on the remaining set.
// Share support for arcs across constructions with different prices.
static int pool=atoi(envs("TUNE","1"));
static void draft(State&cur,RNG&r){
 static ll tab[505][505],base[505];
 static float votes[505][505];
 for(int i=0;i<N;i++)for(int j=0;j<N;j++)base[j]+=tab[i][j]=max(0LL,O[j]*PIN[i]-O[i]*PIN[j]);
 for(int t=0;t<18;t++){
  ll fee[505];copy_n(base,N,fee);
  double cost=pow(2.,(t*5%9-4)*.81);
  double u=1./QG_EST;
  auto p=listSchedule([&](int a,int v){
   double g=a<0?0:sv(a,v)*u-.002*rv(a,v)-.45*bid[v]+(t>=9?.00007*votes[a][v]:0);
   return g-cost*fee[v]*INV_B+.00018*r.uni();
  },[&](int i){for(int j=0;j<N;j++)fee[j]-=tab[i][j];});
  if(validOrder(p)){
   State b;b.init(p);
   for(int i=1;i<N;i++)votes[p[i-1]][p[i]]++;
   if(b.cost<=B&&(cur.cost>B||b.F()>cur.F()))cur=b;
  }
 }
 if(cur.cost<=B){
  offerBest(cur);
  WARM=pool==1?.12:pool==2?.25:.04;
  if(pool==3)for(int i=0;i<N;i++)for(int j=0;j<N;j++)weight[i][j]+=.00006*votes[i][j];
 }
}
LX
int main()''')
s=s.replace('if(N>=12&&!build(cur,TL*.5))for','if(N>=12&&!build(cur,TL*.5)){draft(cur,rng);for').replace('if(a.cost<cur.cost)cur=a;}','if(a.cost<cur.cost)cur=a;}}')
s=s.replace('scal=.001+38*min(.01,s.invQG);','scal=.001+38*min(.01,WARM<.4?1/QG_EST:s.invQG);')
Path('pool23.cpp').write_text(s)
