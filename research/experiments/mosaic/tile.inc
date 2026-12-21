struct Tile {
 double edge[506][506],dp[506][506];
 int16_t cut[506][506],old[506][506];
 int minRight[506],maxLeft[506];
 int upper[506][506];
 // Each state represents the best prefix with a given final job.
 // Indices begin at 1 in the DP, job numbers remain zero-based.
 bool run(State&s,RNG&rng,int limit,double noise,double price,double penalty,double stop,bool exact){
  int n=N;
  double inv=s.invQG;
  // Position-indexed costs. With noise zero the DP uses the tangent objective.
  for(int i=0;i<=n;i++){
   double *e=edge[i];int u=i?s.p[i-1]:-1;
   for(int j=0;j<n;j++){
    int v=s.p[j];e[j]=sv(u,v)*inv-.002*rv(u,v);
    if(noise)e[j]+=noise*(rng.uni()+rng.uni()-1.);
   }
   e[n]=0;
  }
  for(int i=0;i<n;i++){
   int a=s.p[i];int minp=N;
   for(int v:succ[a])minp=min(minp,s.pos[v]);
   minRight[i]=minp;
   int mx=-1;for(int v:pred[a])mx=max(mx,s.pos[v]);
   maxLeft[i]=mx;
  }
  for(int i=0;i<=n;i++)fill(dp[i]+max(0,i-limit),dp[i]+i+1,-1e90);
  dp[0][0]=0;
  int radius=penalty==0?0:8;
  for(int i=0;i<n;i++){
   if((i&15)==0&&elapsed()>=stop)return false;
   int bot=max(0,i-limit);
   auto link=[&](int j,int&best){
    double w=-1.e90;
    for(int t=bot;t<=i;t++){
     double d=dp[i][t]+edge[t][j];
     if(d>w)w=d,best=t;
    }
    return w;
   };
   // Singletons represent every unchanged run with no redundant partitions.
   int b=0;double prev=link(i,b);
   int v=s.p[i];
   double lost=penalty*max({0,lo[v]-i,i-hi[v]});
   dp[i+1][i+1]=prev-lost;
   cut[i+1][i+1]=i;old[i+1][i+1]=b;
   int hiA=n,first=n;
   double internalA=0;
   int cap=min(n,i+limit);
   if(penalty){
    for(int d=1;d<=cap-i;d++)upper[i][d]=0;
   }
   for(int j=i+1;j<cap;j++){
    int z=s.p[j-1];
    first=min(first,minRight[j-1]);
    hiA=min(hiA,hi[z]-j+1+radius);
    if(j>i+1)internalA+=edge[j-1][j-1];
    if(hiA<1)break;
    int end=min({j+hiA,cap,first});
    // If a deadline or dependency blocks a short rotation, a later split may still work.
    if(penalty){
     for(int l=1;l<=hiA&&l<=cap-j;l++)upper[i][l]+=max(0,max(lo[z]-j+1-l,j-1+l-hi[z]));
    }
    if(end<=j||i+radius<lo[s.p[j]])continue;
    int p=0;
    double start=link(j,p)+internalA;
    ll oa=s.PO[j]-s.PO[i],pa=s.PP[j]-s.PP[i];
    double inB=0;
    int penB=0;
    for(int k=j+1;k<=end;k++){
     int y=s.p[k-1],newpos=k-1-j+i;
     if(newpos+radius<lo[y])break;
     if(k>j+1)inB+=edge[k-1][k-1];
     ll dc=(s.PO[k]-s.PO[j])*pa-(s.PP[k]-s.PP[j])*oa;
     double score=start+inB+edge[k][i]-price*INV_B*dc;
     if(penalty){
      penB+=max({0,lo[y]-newpos,newpos-hi[y]});
      score-=penalty*(penB+upper[i][k-j]);
     }
     if(score>dp[k][j]){
      dp[k][j]=score;cut[k][j]=i;old[k][j]=p;
     }
    }
   }
  }
  int t=n;for(int j=max(0,n-limit);j<n;j++)if(dp[n][j]>dp[n][t])t=j;
  vector<int>ans(n);
  for(int k=n;k;){
   int i=cut[k][t],p=old[k][t];
   copy(s.p.begin()+t,s.p.begin()+k,ans.begin()+i);
   copy(s.p.begin()+i,s.p.begin()+t,ans.begin()+i+k-t);
   k=i;t=p;
  }
  if(ans==s.p||fullCost(ans)>B)return false;
  if(exact&&scoreF(ans)<=s.F()+1.e-13)return false;
  if(!penalty&&!validOrder(ans))abort();
  s.init(ans);
  if(validOrder(ans))offerBest(s);
  return true;
 }
 void solve(State&s,RNG&rng,double stop){
  if(s.cost>B||N<3)return;
  double begin=elapsed(),unit=.001+38*s.invQG;
  int it=0,moves=0;
  if(getenv("DETERMINISTIC")){
   while(elapsed()<stop&&run(s,rng,N,0,1,0,stop,true))it++;
   return;
  }
  int len=atoi(envs("LEN","18"));double var=atof(envs("NOISE","1.1"));
  double extra=initialExtraPrice(s);
  while(elapsed()<stop){
   double f=(elapsed()-begin)/max(.0001,stop-begin);
   int extent=(it%31==0)?min(N,len*5):len;
   double noise=unit*var*(.07+.93*(1-f)*(1-f));
   double fee=unit*(.035+.7*f*f*f);
   if(it%8==7)noise=0;
   if(it%44==43&&f>.5)s=BEST;
   moves+=run(s,rng,extent,noise,1+extra*max(0.,.75-f),fee,stop,false);
   it++;
  }
  fprintf(stderr,"passes %d changes %d\\n",it,moves);
  s=BEST;
 }
};
