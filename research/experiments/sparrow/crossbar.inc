// Select a whole sequence of disjoint exchanges X M Y -> Y M X.
// The length and location of each exchange, both outer block sizes,
// and the number of exchanges are all free. Each prefix uses exactly
// the original set of jobs. Only the last job affects the next join.
struct Crossbar{
 static constexpr int K=4,L=64;
 static constexpr double fail=-1e40;
 int mode=0;
 double due=.29,spent=0;
 RNG dice{783491726};
 struct Cell{double sum;short a,j,back;};
 Cell g[505][L+1];
 int out[505][K+1],in[505][K+1],bad[2*K+1][505],debt[2*K+1][505];
 double old[505];
 COUNTS
 bool sweep(State&s,WindowPenalty&w,int reach,int width,double invT,double price,double pressure,double stop,bool hard){
  const int limit=hard?0:8;
  const double slope=s.invQG*.001;
  const double noise=hard||!(mode&6)?0.:(mode&2?.55:1.)/invT;
  auto val=[&](int i,int j){
   if(i<0)return 0.;
   int x=s.p[i],y=s.p[j];
   uint32_t e=junction[x][y];
   return (e&524287)*slope-(e>>19)*.000002+
     ((!hard&&relief.strength&&!(mode&128))?relief.rebate[x][y]:0.);
  };
  for(int t=-width;t<=width;t++){
   auto d=debt[t+K],v=bad[t+K];v[0]=d[0]=0;
   for(int i=0;i<N;i++){
    int a=s.p[i],x=WindowPenalty::distance(a,i+t);
    d[i+1]=d[i]+(hard?0:w.multiplier[a]*x);
    v[i+1]=v[i]+(x>limit);
   }
  }
  for(int a=0;a<N;a++){
   old[a]=val(a-1,a);
   for(int p=1;p<=width&&a+p<=N;p++){
    int x=-1,y=N;
    for(int k=a;k<a+p;k++){
     for(int t:pred[s.p[k]])if(s.pos[t]<a)x=max(x,s.pos[t]);
     for(int t:succ[s.p[k]])if(s.pos[t]>=a+p)y=min(y,s.pos[t]);
    }
    in[a][p]=x;out[a][p]=y;
   }
  }
  for(int i=0;i<=N;i++)for(int j=0;j<=reach;j++)g[i][j].sum=fail;
  g[0][0].sum=0;
  auto put=[&](int r,int off,double z,int a,int j,int back){
   Cell &h=g[r][off];
   if(z>h.sum)h={z,(short)a,(short)j,(short)back};
  };
  for(int a=0;a<N;a++){
   if(!(a&15)&&elapsed()>=stop)return false;
   int last=min(N,a+reach);
   for(int j=a;j<last;j++){
    double best=fail;int arg=-1;
    for(int t=0;t<=min(reach-1,max(0,a-1));t++){
     double u=g[a][t].sum;
     if(u<=fail*.5)continue;
     u+=val(a-1-t,j)-old[a];
     if(u>best)best=u,arg=t;
    }
    if(arg<0)continue;
    if(j==a){put(a+1,0,best,a,j,arg);continue;}
    for(int p=1;p<=width&&a+p<=j;p++){
     int i=a+p;
     if(out[a][p]<=j)continue;
     double tail=best-old[i]+(i==j?0.:val(j-1,a)-old[j]);
     ll total=s.PO[j]-s.PO[a],pay=s.PP[j]-s.PP[a];
     for(int r=j+1;r<=min({last,j+width,out[a][p]});r++){
      int b=r-j,h=b-p+K;
      if(in[j][b]>=a)continue;
      if(bad[h][j]!=bad[h][i])continue;
      int amount=debt[h][j]-debt[h][i]-(debt[K][r]-debt[K][a]);
      bool ok=true;
      auto check=[&](int x,int end,int t){
       for(int k=x;k<end;k++){
        int u=s.p[k],y=WindowPenalty::distance(u,k+t);
        if(y>limit){ok=false;return;}
        if(!hard)amount+=w.multiplier[u]*y;
       }
      };
      check(a,i,r-i);if(!ok)break;
      check(j,r,a-j);if(!ok)continue;
      ll delta=(s.PO[r]-s.PO[i])*pay-(s.PP[r]-s.PP[i])*total;
      double z=tail+val(r-1,i==j?a:i)-price*delta*INV_B-pressure*amount;
      if(noise)z+=noise*(coins[dice.next()&4095]-1.);
      put(r,r-i,z,a,j,arg);
      VISIT
     }
    }
   }
  }
  int z=0;
  for(int t=1;t<reach;t++)if(g[N][t].sum>g[N][z].sum)z=t;
  if(g[N][z].sum<=1e-12)return false;
  auto answer=s.p;
  BEFORE
  for(int r=N;r;){
   auto h=g[r][z];
   int a=h.a,i=r-z,j=h.j;
   if(j!=a){
    int k=a;
    for(int t=j;t<r;t++)answer[k++]=s.p[t];
    for(int t=i;t<j;t++)answer[k++]=s.p[t];
    for(int t=a;t<i;t++)answer[k++]=s.p[t];
    CHOSEN
   }
   r=a;z=h.back;
  }
  if(fullCost(answer)>B)return false;
  int index[505],have=0;
  for(int k=0;k<N;k++){
   int x=answer[k],d=WindowPenalty::distance(x,k);
   if(d>limit)return false;
   index[x]=k;
   if(!hard)have+=w.multiplier[x]*d;
  }
  for(int i=0;i<N;i++)for(int v:succ[i])if(index[i]>=index[v])return false;
  AUDIT
  if(hard&&scoreF(answer)<=s.F()+1e-12)return false;
  s.init(answer);
  if(!hard){
   w.total=have;w.init(s);
   for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  }
  if(!have)offerBest(s);
  END
  return true;
 }
} crossbar;
