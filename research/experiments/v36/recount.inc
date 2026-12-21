// Sample adjacency at regular intervals of the one trajectory.
// At renewal, open the row and column lists to connections that have
// actually occurred. Residence and separate arrivals get distinct votes.
// All weights here affect proposals only. Energy and constraints are exact.
struct Contact{
 int n=0;
 double wake=.16;
 int16_t visits[505][505],arrivals[505][505],last[505][505];
 uint8_t original[505][505];
 double freq[8192],hit[8192];
 void sample(const State&s,double part,int sh){
  if(part>.95)return;
  if(!n)for(int u=0;u<N;u++){
   for(int v:preferred[u])original[u][v]|=1;
   for(int j=0;j<nr[u];j++)original[invQ[u][j]][u]|=2;
  }
  if(n<8191){
   ++n;
   for(int k=0;k+1<N;k++){
    int u=s.p[k],v=s.p[k+1];
    arrivals[u][v]+=last[u][v]+1!=n||n==1;
    last[u][v]=n;visits[u][v]++;
   }
  }
  if(part<wake)return;
  wake=part+.135;
  for(int i=0;i<=n;i++){
   freq[i]=log1p(200.*i/n);
   hit[i]=log1p(260.*i/n);
  }
  double col[505][12];fill_n(nr,N,0);
  double unit=.001+38*min(.01,s.invQG);
  for(int u=0;u<N;u++){
   double best[24];int index[24];int size=0;
   for(int v=0;v<N;v++){
    int entry=original[u][v],cnt=visits[u][v];
    if(!(entry||cnt)||weight[u][v]<-1e6)continue;
    double x=.68*freq[cnt]+(1.-.68)*hit[arrivals[u][v]];
    advice0[u][v]=x;
    double used=1.72*(s.pos[u]+1==s.pos[v]);
    double q=(1.-.43)*((weight[u][v]-alpha*bid[v])*(5./unit))+.43*x-used;
    if(size<24||q>best[23]){
     int j=min(size,23);
     while(j&&q>best[j-1])best[j]=best[j-1],index[j]=index[j-1],--j;
     best[j]=q;index[j]=v;size=min(24,size+1);
    }
    double y=(1.-.43)*((weight[u][v]-alpha*res[u])*(5./unit))+.43*x-used;
    int &m=nr[v];
    if(m<12||col[v][11]<y){
     int j=min(m,11);
     while(j&&y>col[v][j-1])col[v][j]=col[v][j-1],invQ[v][j]=invQ[v][j-1],--j;
     col[v][j]=y;invQ[v][j]=u;m=min(12,m+1);
    }
   }
   preferred[u].assign(index,index+size);PREFN[u]=size;
   rerank(s,u);fillQ(u,sh);
  }
 }
} observed;
