// Periodic re-estimation of directed requests. The two rows are
// conditional-logit weights for an unseen outgoing or incoming choice.
// They affect proposal lists only. Both models were fit on synthetic
// training instances, using a separate run to label the next choice.
struct Observations{
 static constexpr double model[2][14]={
  VALUES
 };
 int n=0;double wake=.16;
 int16_t visits[505][505],arrivals[505][505],last[505][505],slots[505][505];
 int16_t sum[505][506];
 uint8_t original[505][505];
 double freq[8192],hit[8192],age[8192];
 void sample(const State&s,double part,int sh){
  if(part>.95||n==8191)return;
  if(!n)for(int u=0;u<N;u++){
   for(int v:preferred[u])original[u][v]|=1;
   for(int j=0;j<nr[u];j++)original[invQ[u][j]][u]|=2;
  }
  ++n;
  for(int k=0;k<N;k++){
   int u=s.p[k];++slots[u][k];
   if(k+1<N){
    int v=s.p[k+1];
    arrivals[u][v]+=last[u][v]+1!=n||n==1;
    last[u][v]=n;visits[u][v]++;
   }
  }
  if(part<wake)return;
  wake=part+.135;
  for(int i=0;i<=n;i++){
   freq[i]=log1p(200.*i/n);
   hit[i]=log1p(260.*i/n);
   age[i]=i?log(1.+16.*(n-i)/n):3.5;
  }
  for(int u=0;u<N;u++)for(int k=0;k<N;k++)sum[u][k+1]=sum[u][k]+slots[u][k];
  auto near=[&](int u,int k,int a){return freq[sum[u][min(N,k+a+1)]-sum[u][max(0,k-a)]];};
  double rank[505][12];
  fill_n(nr,N,0);
  double unit=.001+38*min(.01,s.invQG),inv=1./unit;
  for(int u=0;u<N;u++){
   double best[24];int index[24];int size=0;
   for(int v=0;v<N;v++){
    int entry=original[u][v],count=visits[u][v];
    if(!(count||entry)||weight[u][v]<-1e6)continue;
    int i=s.pos[u]+1,j=s.pos[v];
    double z=sv(u,v)*s.invQG-.002*rv(u,v);
    double reg=z-res[u]-bid[v];
    double a=near(u,j-1,3),b=near(v,i,3);
    float f[]={
     float(z*inv),float(reg*inv),float(max(0.,reg*inv)),float(min(1.,tax[u][v]*inv)),
     float(freq[count]),float(hit[arrivals[u][v]]),float(age[last[u][v]]),float(count==0),
     float(max(a,b)),float(min(a,b)),float(near(u,j-1,12)+near(v,i,12)),
     float(double(abs(i-j))/N),float(min(1.,.02*abs(i-j))),float(entry&1)
    };
    double x=0,y=0;
    for(int j=0;j<14;j++)x+=f[j]*model[0][j],y+=f[j]*model[1][j];
    if(entry&2)x+=INBOUND0,y+=INBOUND1;
    x+=(weight[u][v]-alpha*bid[v])*(5./unit);
    y+=(weight[u][v]-alpha*res[u])*(5./unit);
    if(size<24||best[23]<x){
     int j=min(size,23);
     while(j&&x>best[j-1])best[j]=best[j-1],index[j]=index[j-1],--j;
     best[j]=x;index[j]=v;size=min(24,size+1);
    }
    int &m=nr[v];
    if(m<12||rank[v][11]<y){
     int j=min(m,11);
     while(j&&y>rank[v][j-1])rank[v][j]=rank[v][j-1],invQ[v][j]=invQ[v][j-1],--j;
     rank[v][j]=y;invQ[v][j]=u;m=min(12,m+1);
    }
   }
   preferred[u].assign(index,index+size);PREFN[u]=size;
   rerank(s,u);fillQ(u,sh);
  }
 }
} observed;
