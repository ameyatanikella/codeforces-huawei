struct Bisection{
 double weightCut[505][505],left[505],pairCut[505][505],unit;
 int bit[505],seq[505],pinned[505],old[505],lead[505],predBits[505];
 vector<int> order;
 int nPass=0,moved=0,changes=0;
 double sizePenalty;
 void setup(const State&s){
  unit=.001+38./QG_EST;
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   double excess=max(0LL,O[i]*PIN[j]-O[j]*PIN[i])*INV_B/unit;
   weightCut[i][j]=isAnc(i,j)?1000:excess;
   double a=weight[i][j]-res[i]-bid[j],b=weight[j][i]-res[j]-bid[i];
   pairCut[i][j]=clamp(max(a,b)/unit+.115,0.,.35);
  }
 }
 double nearby,credit,scatter,price;
 int leaf;
 void divide(int l,int r,RNG&rng){
  int len=r-l;if(len<=leaf)return;
  int k=(l+r)/2+rng.range(max(1,len/4))-len/8;
  k=clamp(k,l+2,r-2);
  for(int i=l;i<r;i++){
   int v=order[i];bit[v]=i>=k;
   pinned[v]=lo[v]>=k||hi[v]<k;
   // A previously assigned side can be incompatible after higher-level changes.
   if(lo[v]>=k)bit[v]=1;
   if(hi[v]<k)bit[v]=0;
  }
  int count=k-l;
  for(int i=l;i<r;i++){
   int u=order[i];count-=!bit[u];double dc=0;
   for(int j=l;j<r;j++)if(i!=j){
    int v=order[j];
    double cut=nearby*pairCut[u][v]+(abs(old[u]-old[v])==1?credit:0.);
    dc+=bit[v]?-price*weightCut[u][v]-cut:price*weightCut[v][u]+cut;
   }
   // Change when u moves from left to right.
   left[u]=dc+scatter*(rng.uni()+rng.uni()-1.)+sizePenalty*(double(k)-old[u])/len;
  }
  double cur=0,lowest=count?1e50:0;
  int mark=0,stop=0,side=rng.range(2);
  while(stop<len){
   int pick=-1;
   double cost=1e90;
   int search=count?int(count>0):side;
   for(int j=l;j<r;j++){
    int u=order[j];if(pinned[u]||bit[u]!=search)continue;
    double d=bit[u]?-left[u]:left[u];
    if(d<cost)cost=d,pick=u;
   }
   if(pick<0)break;
   count+=bit[pick]?-1:1;cur+=cost;
   seq[stop++]=pick;pinned[pick]=1;
   bit[pick]^=1;
   for(int j=l;j<r;j++){
    int u=order[j];if(pinned[u])continue;
    double cut=nearby*pairCut[u][pick]+(abs(old[u]-old[pick])==1?credit:0.);
    double delta=price*(weightCut[u][pick]+weightCut[pick][u])+2*cut;
    left[u]+=bit[pick]?-delta:delta;
   }
   if(!count&&cur<lowest)mark=stop,lowest=cur;
   if(!count)side=rng.range(2);
  }
  if(lowest<1.e49){
   while(stop>mark)bit[seq[--stop]]^=1;
   int a=l,b=k,tmp[505];
   for(int j=l;j<r;j++){
    int v=order[j];
    if(bit[v])tmp[b++]=v;else tmp[a++]=v;
   }
   copy(tmp+l,tmp+r,order.begin()+l);
  }
  divide(l,k,rng);divide(k,r,rng);
 }
 struct Node{double val;int last;};
 Node f[256][8];
 int piece[505],where[505],trace[505][8][8],before[505][8];
 ll tokens[256];
 // One mask fixes the generated token sum. Consecutive leaves interact
 // only through their boundary jobs in the linearized objective.
 void link(const State&s,RNG&rng){
  int from=0,base=0,sizes[505],prev=1;
  for(int l=0;l<N;){
   int n=min(N-l,leaf-rng.range(3)),limit=1<<n;
   where[base]=l;sizes[base]=n;
   double edge[8][8],init[8];
   for(int i=0;i<n;i++){
    int u=order[l+i];
    int z=0;
    for(int j=0;j<n;j++){
     int v=order[l+j];
     if(isAnc(u,v))z|=1<<j;
     edge[j][i]=sv(v,u)*s.invQG-.002*rv(v,u);
    }
    predBits[i]=z;
    double best=-1e80;int b=0;
    for(int j=0;j<prev;j++){
     int v=base?order[from+j]:-1;
     double val=(base?f[(1<<prev)-1][j].val:0)+sv(v,u)*s.invQG-.002*rv(v,u);
     if(val>best)best=val,b=j;
    }
    init[i]=best;before[base][i]=b;
   }
   for(int mask=1;mask<limit;mask++){
    int j=__builtin_ctz(mask),u=order[l+j];
    tokens[mask]=tokens[mask&(mask-1)]+O[u];
    int pos=l+__builtin_popcount(mask)-1;
    for(int p=mask;p;p&=p-1){
     int v=__builtin_ctz(p),x=order[l+v],m=mask^(1<<v);
     Node &out=f[mask][v];out={-1.e80,-1};
     if((predBits[v]&m)!=predBits[v]||pos<lo[x]||pos>hi[x])continue;
     if(!m)out.val=init[v];
     for(int a=m;a;a&=a-1){
      int j=__builtin_ctz(a);double h=f[m][j].val+edge[j][v];
      if(h>out.val)out={h,j};
     }
     out.val-=tokens[m]*PIN[x]*INV_B;
    }
   }
   for(int i=0;i<n;i++){
    int v=i,mask=limit-1;
    for(int p=n-1;p>=0&&v>=0;p--){
     trace[base][i][p]=v;
     int t=f[mask][v].last;mask^=1<<v;v=t;
    }
   }
   from=l;prev=n;base++;l+=n;
  }
  int end=0;
  for(int i=1;i<prev;i++)if(f[(1<<prev)-1][i].val>f[(1<<prev)-1][end].val)end=i;
  for(int b=base-1;b>=0;b--){
   int a=where[b],tmp[8];
   for(int j=0;j<sizes[b];j++)tmp[j]=order[a+trace[b][end][j]];
   end=before[b][trace[b][end][0]];
   copy_n(tmp,sizes[b],order.begin()+a);
  }
 }
 void optimize(State&s,RNG&rng,double stop){
  if(N<50||s.cost>B||elapsed()>=stop)return;
  setup(s);double initial=s.F(),best=s.F();
  sizePenalty=atof(envs("LOCK",".03"));
  double scale=atof(envs("AMPL","1"));
  leaf=clamp(atoi(envs("LEAF","6")),4,8);
  int anchor=atoi(envs("LOCAL","0"));
  while(elapsed()<stop){
   order=s.p;
   for(int i=0;i<N;i++)old[order[i]]=i;
   nearby=scale*(.1+1.45*rng.uni());
   credit=nPass<5?0.:rng.uni()*.33;
   scatter=.18*rng.uni();price=.65+.8*rng.uni();
   int span=anchor&&nPass%12?min(N,20+rng.range(anchor)):N;
   int a=rng.range(N+1-span);
   divide(a,a+span,rng);
   if(!validOrder(order))order=repairToward(order);
   if(!validOrder(order)){nPass++;continue;}
   link(s,rng);
   nPass++;
   if(validOrder(order)&&fullCost(order)<=B){
    double h=scoreF(order);moved+=order!=s.p;
    if(h>best+1e-13){changes++;s.init(order);offerBest(s);best=s.F();}
   }
  }
  fprintf(stderr,"passes %d moved %d wins %d seed %.7f\n",nPass,moved,changes,100*(exp(best)-exp(initial))/U);
 }
};
static Bisection cutTree;
