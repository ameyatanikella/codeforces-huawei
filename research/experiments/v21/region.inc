// Relax a moving interval. Prefix/suffix and total resources of the interval stay fixed.
static void patchWalk(RNG&rng,double stop,double heat,double scale){
 if(BEST.p.empty()||N<30)return;
 const int K=atoi(envs("K","24576")),W=atoi(envs("W","64")),flags=atoi(envs("FLAGS","1"));
 int tries=0,good=0;
 double before=BEST_F;
 static int old[505],next[505],cx[505][8],n[505];
 State s;
 for(;elapsed()<stop;tries++){
  s=BEST;
  int w=min(N,W/2+rng.range(W)),a=rng.range(N-w+1),b=a+w;
  double hf=BEST_F;
  for(int k=a;k<b;++k){
   int u=s.p[k];
   old[u]=s.at(k+1);
   n[u]=0;
   for(int v:preferred[u])if(s.pos[v]>=a&&s.pos[v]<b){
    cx[u][n[u]++]=v;
    if(n[u]>=8)break;
   }
  }
  WindowPenalty wp;
  fill_n(wp.multiplier,N,1);wp.init(s);
  double rate=scale*heat*(.68+.62*rng.uni()),it=1/rate,press=0;
  int z=(flags&2)?K*w/60:K;
  bool soft=flags&1;
  for(int r=0;r<z;r++){
   if(!(r&511)){
    if(elapsed()>stop)return;
    double t=double(r)/z;
    it=exp(1.35*t)/rate;press=(0.38+5*t*t)/it;
    if(soft&&t>.82&&wp.total==0)soft=false;
    for(int k=a;k<b;k++)next[BEST.p[k]]=BEST.at(k+1);
   }
   Move m;uint64_t rand=rng.next();
   int i=a+rng.range(w),j=a+rng.range(w),u=s.p[i];
   if((rand&7)<5&&n[u])j=s.pos[cx[u][rng.range(n[u])]];
   else if((rand&7)==5){
    int v=(rand&8)?next[u]:old[u];if(v<0||s.pos[v]>=b)continue;
    j=s.pos[v];
   }
   if(i==j||j==i+1)continue;
   int gap=1+rng.range(1+rng.range(7));
   bool rt=rand&32;
   if(i<j){
    m.a=rt?i+1:max(a,i-gap+1);
    m.b=rt?j:i+1;m.c=rt?min(b-1,j+gap-1):j-1;
   }else{
    m.a=j;m.b=rt?min(i,j+gap):max(j+1,i-gap+1);m.c=i;
   }
   deltaBlock(s,m);
   double d=deltaF(s,m,1);
   double coin=rng.uni();
   if(soft){
    int prev=wp.before(m);
    if(coin>=fastAccept((d+prev*press)*it))continue;
    auto reject=[&](int x){return coin>=fastAccept((d-press*x)*it);};
    int diff=wp.delta(s,m,prev,reject);
    if(diff>=wp.forbidden||reject(diff)||!precedenceBlock(s,m))continue;
    applyMove(s,m);wp.update(s,m,diff);
   }else{
    if(coin>=fastAccept(d*it)||!feasibleBlock(s,m))continue;
    applyMove(s,m);
   }
   if(!wp.total&&s.cost<=B)offerBest(s);
  }
  if(BEST_F>hf)good++;
 }
 if(getenv("LOG"))fprintf(stderr," region %d/%d g%.6f ",good,tries,BEST_F-before);
}
