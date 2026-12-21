// Minimum incident bill when a contiguous pair is treated as a single
// piece. Other jobs only choose before or after the piece. Each repeated
// internal charge corresponds to one endpoint's independent lower bound.
struct Joint{
 int mode=0;
 long long single[505],allP;
 unsigned char before[505][505];
 double power=0,fee=0,priorTax[505][505];
 int count=0,extra=0;
 ll bill(int a,int b){
  int w=a==b?1:2;
  ll o=O[a]+(w==2?O[b]:0),p=PIN[a]+(w==2?PIN[b]:0);
  ll cost=o*(allP-p)+(w==2?2*O[a]*PIN[b]:0);
  int l=w==1?lo[a]:max(lo[a],lo[b]-1),h=w==1?hi[a]:min(hi[a],hi[b]-1);
  int fixed=0,n=0,t=0;ll q[505],neg=0;
  for(int x=0;x<N;x++){
   if(x==a||x==b)continue;
   bool left=before[a][x]|before[b][x];
   bool right=before[x][a]|before[x][b];
   if(!(mode&32))left|=hi[x]<=l+w-1,right|=lo[x]>=h;
   ll d=O[x]*p-PIN[x]*o;
   if(left){if(right)return -1;fixed++;cost+=d;}
   else if(!right){
    if(d<0)neg+=d,t++;
    q[n++]=d;
   }
  }
  l=max(0,l-fixed);h=min(n,h-fixed);
  if(h<l)return -1;
  int k=clamp(t,l,h);
  if(k==t)return cost+neg;
  if(k&&k<n)nth_element(q,q+k,q+n);
  for(int i=0;i<k;i++)cost+=q[i];
  return cost;
 }
 void build(){
  mode=atoi(envs("MODE","0"));
  if(N<50)return;
  double start=elapsed();allP=accumulate(PIN.begin(),PIN.end(),0LL);
  int lim=mode&256?16:mode&512?72:36;
  double mix=mode&16?.45:1.;
  double price=mode&1?.05:mode&2?.38:mode&4?.74:mode&8?1.20:.15;
  fee=mode&64?.55:mode&128?.22:.05;
  power=mode&1024?.24:mode&2048?.70:mode&4096?-.38:0.;
  for(int v=0;v<N;v++)for(int x=0;x<N;x++)
   before[v][x]=isAnc(v,x)||hi[x]<=lo[v];
  for(int v=0;v<N;v++)single[v]=bill(v,v);
  for(int i=0;i<N;i++){
   int idx[505];int n=0;
   for(int j=0;j<N;j++)if(weight[i][j]>-1e6)idx[n++]=j;
   n=min(n,505);
   auto cmp=[&](int a,int b){return weight[i][a]-.72*bid[a]>weight[i][b]-.72*bid[b];};
   if(n>lim){nth_element(idx,idx+lim,idx+n,cmp);n=lim;}
   for(int k=0;k<n;k++){
    int j=idx[k];++count;
    ll c=bill(i,j);
    if(c<0){extra++;tax[i][j]=100;continue;}
    double value=max(0.,(c-single[i]-single[j])*INV_B);
    if(mode&8192)value=min(value,.001+42.0/QG_EST);
    tax[i][j]+=mix*(value-tax[i][j]);
   }
  }
  toll=price;edgePrices(1.0/QG_EST);
  fprintf(stderr,"joint %d %d %.6f\n",count,extra,elapsed()-start);
 }
 inline double adjust(int x,int y,double base,double unit)const{
  return power==0?base:base+power*min(.57*unit,tax[x][y]);
 }
} joint;
