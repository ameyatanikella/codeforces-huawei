// Eject a few linked segments. Optimize every order and insertion of all
// those segments while keeping the other vertices in relative order.
// A subset fixes the prefix length and the total output tokens exactly.
struct Deck {
 static const int W=7,L=1<<W;
 struct Piece{int a,b,len,l,h,first,last,after,until,pre;ll out,in;};
 Piece q[W+1];
 int t,wid=5,kmax=4,mode=0,degree=7;
 int pos[505],base[505],label[505],idx[505],need[505],gate[L],size[L];
 ll bill[505],tokens[L];
 double live[505],left[505][W+1],right[505][W+1],link[W+1][W+1];
 double dp[L][505][W+1];
 int8_t bt[L][505][W+1];
 int runs=0,wins=0,attempt=0;
 double cost=1.,slope;
 inline double wt(int u,int v){
  auto h=junction[u][v];return (h&524287)*slope-(h>>19)*.000002;
 }
 inline double val(int u,int v){
  if(u==N||v==N)return 0.;
  return wt(u,v)-res[u]-bid[v];
 }
 void choose(const State&s,RNG&r){
  t=0;
  auto at=[&](int k){return k<0||k>=N?N:s.p[k];};
  for(int k=0;k<=N;k++)live[k]=val(at(k-1),at(k));
  fill_n(label,N,0);
  auto weak=[&](int degree){
   int a=r.range(N-1)+1;
   for(int k=1;k<degree;++k){
    int b=r.range(N-1)+1;
    if(live[b]<live[a])a=b;
   }
   return a;
  };
  int g=weak(16);
  for(int z=0;z<10*wid&&t<wid;z++){
   bool dir=r.range(2);int p=g;
   if(t){
    int i=1+r.range(t);
    int u=q[i].first,v=q[i].last;
    if((mode&1)&&r.range(2))p=dir?q[i].a:q[i].b;
    else if((mode&2)&&r.range(4)==0)p=weak(8);
    else{
     if(r.range(2))u=at(q[i].b),v=at(q[i].a-1);
     if(dir&&v!=N&&PREFN[v])p=s.pos[PREF[v*24+r.range(min(degree,PREFN[v]))]&65535];
     else if(!dir&&u!=N&&nr[u])p=s.pos[invQ[u][r.range(min(degree,nr[u]))]]+1;
     else p=weak(4);
    }
   }
   int maxlen=1+r.range(kmax);
   if(mode&4)maxlen=kmax;
   double val0=1.e5;int a=-1,b=0;
   for(int k=1;k<=maxlen;k++){
    int v=dir?p+k-1:p-k;
    if(v<0||v>=N||label[s.p[v]])break;
    int lo=dir?p:p-k,hi=dir?p+k:p;
    double gap=live[dir?hi:lo];
    if(gap<val0||((mode&8)&&k==maxlen))val0=gap,a=lo,b=hi;
   }
   if(a<0)continue;
   ++t;
   Piece&x=q[t];x={a,b,b-a,0,N,s.p[a],s.p[b-1],0,N,0,s.PO[b]-s.PO[a],s.PP[b]-s.PP[a]};
   for(int k=a;k<b;k++){
    int v=s.p[k];label[v]=t;x.l=max(x.l,lo[v]-(k-a));x.h=min(x.h,hi[v]-(k-a));
   }
  }
 }
 bool run(State&s,RNG&r){
  ++runs;slope=.001*s.invQG;choose(s,r);
  if(t<2)return false;
  int n=0;
  for(int v:s.p)if(!label[v])idx[v]=n,base[n++]=v;
  for(int i=0;i<t;i++){
   auto &x=q[i+1];
   for(int k=x.a;k<x.b;k++){
    int u=s.p[k];
    for(int v:pred[u]){
     int j=label[v];
     if(!j)x.after=max(x.after,idx[v]+1);
     else if(j!=i+1)x.pre|=1<<(j-1);
    }
    for(int v:succ[u])if(!label[v])x.until=min(x.until,idx[v]);
   }
   for(int j=1;j<=t;j++)link[i+1][j]=wt(q[i+1].last,q[j].first);
  }
  int full=(1<<t)-1;
  for(int j=0;j<=n;j++){
   int a=j?base[j-1]:N,v=j<n?base[j]:N;
   need[j]=0;
   if(j<n){
    bill[j+1]=bill[j]+O[v];
    for(int u:pred[v])if(label[u])need[j]|=1<<(label[u]-1);
   }
   for(int i=1;i<=t;i++)left[j][i]=wt(a,q[i].first),right[j][i]=wt(q[i].last,v);
   right[j][0]=wt(a,v);
  }
  double price=INV_B*cost;
  gate[0]=N;
  constexpr double neg=-1e40;
  for(int m=0;m<=full;m++){
   if(m){
    int bit=m&-m,i=__builtin_ctz(bit)+1;
    tokens[m]=tokens[m^bit]+q[i].out;
    size[m]=size[m^bit]+q[i].len;
   }
   int h=n,l=0;
   for(int i=1;i<=t;i++){
    if(m>>(i-1)&1)l=max(l,q[i].after);
    else h=min(h,q[i].until);
   }
   for(int j=l;j<=h;j++){
    double *d=dp[m][j];auto *from=bt[m][j];
    int at=j+size[m];
    d[0]=neg;
    if(!j&&!m)d[0]=0.;
    else if(j>l&&!(need[j-1]&~m)&&lo[base[j-1]]<at&&hi[base[j-1]]>=at-1){
     double *p=dp[m][j-1];
     double x=p[0]+right[j-1][0];int par=0;
     for(int b=m;b;b&=b-1){
      int i=__builtin_ctz(b)+1;double y=p[i]+right[j-1][i];
      if(x<y)x=y,par=i;
     }
     d[0]=x-price*tokens[m]*PIN[base[j-1]];from[0]=par;
    }
    for(int b=m;b;b&=b-1){
     int bit=b&-b,i=__builtin_ctz(bit)+1;auto &x=q[i];
     d[i]=neg;
     if(j>x.until||at-x.len<x.l||at-x.len>x.h||(x.pre&~m))continue;
     int p=m^bit;
     double *prev=dp[p][j];
     double f=prev[0]+left[j][i];int u=0;
     for(int y=p;y;y&=y-1){
      int k=__builtin_ctz(y)+1;double z=prev[k]+link[k][i];
      if(f<z)f=z,u=k;
     }
     d[i]=f-price*(bill[j]+tokens[p])*x.in;from[i]=u;
    }
   }
  }
  int k=0,m=full,j=n;
  for(int i=1;i<=t;i++)if(dp[full][n][i]>dp[full][n][k])k=i;
  if(dp[full][n][k]<-1e20)return false;
  int a=N;static vector<int> out;out.resize(N);
  while(j||m){
   int prev=bt[m][j][k];
   if(!k)out[--a]=base[--j];
   else{
    m^=1<<(k-1);auto&x=q[k];a-=x.len;
    copy_n(s.p.begin()+x.a,x.len,out.begin()+a);
   }
   k=prev;
  }
  if(out==s.p)return false;
  ++attempt;
  if(!validOrder(out))abort();
  if(fullCost(out)>B){cost=min(4.,cost*1.2);return false;}
  cost=max(1.,cost*.92);
  if(scoreF(out)>s.F()+1.e-12){s.init(out);offerBest(s);++wins;return true;}
  return false;
 }
} deck;
