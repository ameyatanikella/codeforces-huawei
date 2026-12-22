// Each job pays, against each other job, the excess from putting the
// more expensive of the two first. A single job can minimize its incident
// sum by picking a set of predecessors. Two consecutive jobs must agree
// on that set (outside the pair), and can have only certain cardinalities.
// The additional lower bound is used only to rank proposed adjacencies.
struct Incident{
 static constexpr ll impossible=1LL<<61;
 int mode=0,computed=0,miss=0;
 double time=0;
 signed char required[505][505];
 ll base[505],diff[505][505];
 float extra[505][505];
 ll solve(int u,int v,int mask=-1){
  int width=1+(u!=v);
  int low=max(lo[u],lo[v]+1-width),high=min(hi[u],hi[v]+1-width);
  if(low>high)return impossible;
  ll value=2*max(0LL,-diff[u][v]);
  int used=0,n=0,neg=0;
  ll freeCost[505];
  for(int x=0;x<N;x++){
   if(x==u||x==v)continue;
   int a=required[u][x],b=required[v][x];
   bool left=a>0||b>0||hi[x]<low+width;
   bool right=a<0||b<0||lo[x]>=high;
   if(left&&right)return impossible;
   ll e=diff[u][x],f=u==v?0:diff[v][x],d=e+f;
   ll before=max(0LL,e)+max(0LL,f);
   if(left){value+=before;++used;}
   else if(right)value+=before-d;
   else{
    if(mask>=0){
     bool first=(mask>>x)&1;
     used+=first;
     value+=before-(first?0:d);
    }else{
     value+=before-d;
     freeCost[n++]=d;
     if(d<0)++neg,value+=d;
    }
   }
  }
  low=max(0,low-used);high=min(n,high-used);
  if(low>high)return impossible;
  int optimal=clamp(neg,low,high);
  if(optimal!=neg){
   nth_element(freeCost,freeCost+optimal,freeCost+n);
   for(int k=0;k<n;k++)value+=((k<optimal)-(freeCost[k]<0))*freeCost[k];
  }
  return value;
 }
 void init(){
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   required[i][j]=isAnc(i,j)?1:isAnc(j,i)?-1:0;
   diff[i][j]=O[j]*PIN[i]-O[i]*PIN[j];
  }
  for(int i=0;i<N;i++)base[i]=solve(i,i);
 }
 double joint(int u,int v){
  ll sum=solve(u,v);++computed;
  if(sum==impossible){++miss;return 1.e5;}
  return max(0LL,sum-base[u]-base[v])*INV_B;
 }
 void price(double inv){
  if(!mode)return;
  double t=elapsed();
  init();
  static double line[505],col[505];
  double mix=(mode&1)?.40:(mode&2)?1.:(mode&4)?.16:.69;
  if(!(mode&8)){
   int width=min(N-1,(mode&16)?32:60);
   double a[505];
   for(int i=0;i<N;i++)for(int d=0;d<2;d++){
    for(int j=0;j<N;j++){
     int u=d?j:i,v=d?i:j;
     a[j]=canBeAdj(u,v)?sv(u,v)*inv-.002*rv(u,v)-.15*tax[u][v]:-1.e6;
    }
    nth_element(a,a+width,a+N,greater<double>());
    (d?col:line)[i]=a[width];
   }
  }
  for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(canBeAdj(i,j)){
   double &old=tax[i][j];
   if(!(mode&8)&&sv(i,j)*inv-.002*rv(i,j)-.15*old<min(line[i],col[j]))continue;
   double joined=joint(i,j);
   if(joined>1.||old>1.){if(mode&32)old=1.e5;continue;}
   extra[i][j]=float(joined-old);
   if(!(mode&64))old+=mix*((mode&128?.50:mode&256?1.5:1.)*joined-old);
  }
  time+=elapsed()-t;
 }
} incident;
