// Directed cut assignments. A cut i denotes the outgoing link at p[i-1]
// and incoming link at p[i]. Choosing i -> j connects those two endpoints.
// Connect unused intervals by following a chain of targets. A closed
// exchange is accepted only if there is one path spanning every interval.
struct Circuit {
 static constexpr int K=20,W=96,C=505,L=48;
 struct Item{
  int16_t x[K];float rank;
  bool operator<(const Item&b)const{return rank>b.rank;}
 };
 struct Choice{int a,j;float f;bool operator<(const Choice&b)const{return f>b.f;}};
 int before[C],after[C],mark[C],gen=0,idx[C],ord[C],nr[C],sg;
 int16_t start[C][C],stop[C][C],anc[C][C];
 float g[C][C],me[C][C];
 double unit,slope,price;
 int polar;
 int top[C][L];
 ll seen=0,passed=0,legal=0,hits=0,scans=0;
 double temper=atof(envs("NOISE",".09")),owe=atof(envs("TACK",".47")),bill=atof(envs("BILL",".48")),gap=atof(envs("GAP",".13")),bonus=atof(envs("SLOT",".14")),rate=atof(envs("SAC",".62"));
 int cap=atoi(envs("CAP","23")),width=atoi(envs("WIDTH","20")),bmax=atoi(envs("DEPTH","11")),ax=atoi(envs("AX","0")),method=atoi(envs("TYPE","1"));
 Item t[W],y[W];
 Choice z[W*L];
 double arc(int a,int b){uint32_t q=junction[a][b];return (q&524287)*slope-(q>>19)*.000002;}
 void init(const State&s,RNG&r){
  for(int i=0;i<=N;++i)before[i]=i?s.p[i-1]:N,after[i]=i==N?N:s.p[i];
  double val[C],up[C];
  for(int i=0;i<=N;i++){
   int a=before[i],b=after[i];
   val[i]=arc(a,b);
   up[i]=a==N?0:b==N?0:.5*(val[i]+res[a]-bid[b]);
   up[i]=owe*up[i]+(1-owe)*(a==N?0.:res[a]);
  }
  for(int i=0;i<N;i++){
   int l=-1000,h=1000;
   for(int j=i;j<N;j++){
    int u=after[j];l=max(l,lo[u]-j);h=min(h,hi[u]-j);start[i][j+1]=l;stop[i][j+1]=h;
   }
   int16_t*p=anc[i+1],*q=anc[i];
   for(int j=1;j<=N;j++)p[j]=q[j];
   for(int v:succ[after[i]])p[s.pos[v]+1]++;
   for(int j=1;j<=N;j++)p[j]+=p[j-1]-q[j-1];
  }
  auto cost=[&](int u,int i,int j){return (s.PO[j]-s.PO[i])*PIN[u]-(s.PP[j]-s.PP[i])*O[u];};
  double x=gap*(.7+.6*r.uni());
  for(int i=0;i<=N;i++){
   int a=before[i];double e[L];int n=0;
   for(int j=0;j<=N;j++){
    int b=after[j];int d=abs(j-i);
    double f=(arc(a,b)-val[j]+up[j]-up[i])/unit;
    g[i][j]=f;
    if(i==j||i==j+1)continue;
    if(a<N&&b<N){
     if(weight[a][b]<-1e6)continue;
     double m=price*INV_B/unit;
     double l=m*cost(a,i,j)+bonus*min(10,WindowPenalty::distance(a,max(0,j-(i<j))));
     double h=m*cost(b,j,i)+bonus*min(10,WindowPenalty::distance(b,min(N-1,i-(i>j))));
     f-=bill*clamp(min(l,h),-.6,2.);
    }
    f-=x*min(3.,d*.022);
    me[i][j]=f;
    if(n==cap&&e[n-1]>=f)continue;
    int k=min(n,cap-1);while(k&&e[k-1]<f)e[k]=e[k-1],top[i][k]=top[i][k-1],--k;
    e[k]=f;top[i][k]=j;n=min(cap,n+1);
   }
   nr[i]=n;
  }
 }
 double high=0;int result[K],kbest=0;
 bool check(State&s,const int16_t*x,int k){
  int d[K];
  ++passed;
  for(int i=0;i<k;i++){
   int a=x[i],j=i;
   idx[a]=x[i==k-1?0:i+1];
   while(j&&d[j-1]>a)d[j]=d[j-1],j--;
   d[j]=a;
  }
  int from=d[0],to=d[k-1],at=from;
  for(int i=0;i+1<k;i++)ord[d[i]]=d[i+1];
  ll dc=0,sum=0;int place[K],seg=from;
  for(int i=0;i+1<k;i++){
   int a=idx[seg];if(a==to)return false;
   int b=ord[a],diff=at-a;
   if(diff<start[a][b]||diff>stop[a][b])return false;
   dc+=(s.PO[from]+sum-s.PO[a])*(s.PP[b]-s.PP[a]);
   sum+=s.PO[b]-s.PO[a];at+=b-a;
   seg=b;place[i]=a;
  }
  if(idx[seg]!=to||at!=to||s.cost+dc>B)return false;
  double f=-dc*price*INV_B;
  for(int i=0;i<k;i++)f+=g[x[i]][idx[x[i]]]*unit;
  if(f<high-1.e-8)return false;
  for(int i=0;i+1<k;i++)for(int j=i+1;j+1<k;j++)if(place[i]>place[j]){
   int a=place[j],b=ord[a],c=place[i],d=ord[c];
   if(anc[b][d]-anc[b][c]-anc[a][d]+anc[a][c])return false;
  }
  legal++;
  uint32_t dg=0,de=0;
  for(int i=0;i<k;i++){
   int a=x[i],b=idx[a];auto e=junction[before[a]][after[b]],h=junction[before[a]][after[a]];
   dg+=(e&524287)-(h&524287);de+=(e>>19)-(h>>19);
  }
  f=logq(s.G+int(dg)*.001)-logq(s.G)-int(de)*.000002-dc*price*INV_B;
  if(f<high+1e-12)return false;
  high=f;for(int i=0;i<k;++i)result[i]=x[i];kbest=k;
  return true;
 }
 void use(State&s){
  for(int i=0;i<kbest;i++)idx[result[i]]=result[i+1==kbest?0:i+1];
  sort(result,result+kbest);int at=result[0],j=at;
  for(int i=0;i+1<kbest;i++)ord[result[i]]=result[i+1];
  auto p=s.p;
  for(int i=0;i+1<kbest;i++){
   int a=idx[j];j=ord[a];
   copy(s.p.begin()+a,s.p.begin()+j,p.begin()+at);at+=j-a;
  }
  if(!validOrder(p)||fullCost(p)>B||scoreF(p)<=s.F())abort();
  hits++;s.init(p);offerBest(s);
 }
 void run(State&s,RNG&r,double end){
  price=1.;
  while(elapsed()<end&&N>=3){
   unit=.001+38*min(.01,s.invQG);slope=s.invQG*.001;
   init(s,r);++scans;high=0;kbest=0;
   int first=r.range(N+1);
   for(int u=0;u<=N&&elapsed()<end;u++){
    int root=(u+first)%(N+1),m=1;
    t[0].x[0]=root;t[0].rank=0;
    double tmp=temper*(.25+1.3*r.uni());
    for(int k=1;k<bmax&&m;k++){
     int n=0;
     for(int j=0;j<m;j++){
      auto*q=t[j].x;int i=q[k-1];gen++;
      for(int h=0;h<k;h++)mark[q[h]]=gen;
      for(int v=0;v<nr[i];v++){
       int a=top[i][v];if(mark[a]==gen)continue;
       ++seen;
       float val=t[j].rank+me[i][a];
       if((k&1)==0&&a!=root+1&&val+g[a][root]>-rate){
        q[k]=a;check(s,q,k+1);
       }
       if(k+1<bmax){
        double f=val+tmp*shock[r.next()&65535];
        if(k%2&&method==2)f+=.3*min(.5f,max(-1.f,g[a][root]));
        z[n++]={j,a,(float)f};
       }
      }
     }
     m=min(width,n);if(m<n)nth_element(z,z+m,z+n);
     for(int j=0;j<m;j++){
      int h=z[j].a;
      y[j]=t[h];y[j].x[k]=z[j].j;
      y[j].rank=t[h].rank+me[t[h].x[k-1]][z[j].j];
     }
     copy_n(y,m,t);
    }
   }
   if(kbest)use(s);
  }
 }
};
