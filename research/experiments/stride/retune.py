inject('static double credit=', '''
static int freshLists=atoi(envs("FRESH","1")),frequency=atoi(envs("FREQ","1024")),nChain=atoi(envs("NCHAIN","5"));
static double fitTime=atof(envs("FIT",".5")),priceReg=atof(envs("PRICE",".6"));
static int inChoice[505][12],outChoice[505][12],inCount[505],outCount[505];
// A directed link can be made either by moving its tail to the head
// or its head to the tail. Compare marginal costs in these two places,
// taking into account the current neighbors displaced by the link.
static void revise(const State&s,int u,int side,double slope){
 int n=0,x=s.pos[u];int *dst=side?inChoice[u]:outChoice[u];
 double weight0[12];int lim=side?nr[u]:PREFN[u];
 for(int z=0;z<lim;++z){
  int v=side?invQ[u][z]:preferred[u][z];int y=s.pos[v];
  int a=side?v:u,b=side?u:v,i=side?y+1:x+1,j=side?x:y;
  if(i==j)continue;
  int r=s.at(i),l=s.at(j-1);
  double risk=rv(a,b)*.002,score=sv(a,b)*s.invQG-risk;
  double lost=side?sv(a,r)*s.invQG-rv(a,r)*.002-(r<0?0.:bid[r]):sv(l,b)*s.invQG-rv(l,b)*.002-(l<0?0.:res[l]);
  ll o=s.PO[j]-s.PO[i],p=s.PP[j]-s.PP[i];
  double left=double(o*PIN[a]-p*O[a])*slope+scal*.075*min(10,WindowPenalty::distance(a,j-(i<=j)));
  double right=double(p*O[b]-o*PIN[b])*slope+scal*.075*min(10,WindowPenalty::distance(b,i-(i>j)));
  double cost=clamp(min(left,right),-.28*scal,1.1*scal);
  double w=score-.4*lost-.55*(side?res[v]:bid[v])-fitTime*scal*abs(i-j)/N-priceReg*cost;
  if(n>=nChain&&w<=weight0[n-1])continue;
  int k=min(n,nChain-1);
  while(k&&weight0[k-1]<w){weight0[k]=weight0[k-1];dst[k]=dst[k-1];--k;}
  weight0[k]=w;dst[k]=v;n=min(nChain,n+1);
 }
 (side?inCount:outCount)[u]=n;
}''')
change('int n=min(invK,nr[v]);','''int n=min(invK,nr[v]);bool front=freshLists>=2&&outCount[u],back=freshLists&&inCount[v];
  if(front)limit=outCount[u];
  if(back)n=inCount[v];''')
change('if(z<limit)j=s.pos[PREF[u*24+z]&65535];\n   else i=s.pos[invQ[v][z-limit]]+1;', '''if(z<limit)j=s.pos[front?outChoice[u][z]:(PREF[u*24+z]&65535)];
   else i=s.pos[back?inChoice[v][z-limit]:invQ[v][z-limit]]+1;''')
inject('    if((iters&511)==0){','''    if(freshLists&&!(iters&(frequency-1))){
     int u=int((iters/frequency)*4%N);
     for(int j=0;j<4;j++,u=(u+1)%N){
      revise(s,u,1,INV_B*price);
      if(freshLists>1)revise(s,u,0,INV_B*price);
     }
    }''')
change('nextK=30;stepK=5;origin=.34;', 'nextK=6*nChain;stepK=nChain;origin=.34;')
