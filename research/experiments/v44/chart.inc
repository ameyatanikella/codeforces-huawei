// A chart of recursively joined intervals. At each split concatenate
// the two subroutes in either order. All token cross charges are fixed
// by the two sets, independent of permutations inside the subroutes.
struct Chart{
 static const int M=42,W=16;
 struct Node{double f;short a,b,l,h;Node*x,*y;};
 struct Cell{
  int n;
  Node q[W+1];
  void add(Node v,int k){
   if(n>=k&&q[n-1].f>=v.f)return;
   int d=n;
   for(int i=0;i<n;i++)if(v.a==q[i].a&&v.b==q[i].b){
    if(v.l>=q[i].l&&v.h<=q[i].h&&v.f<=q[i].f)return;
    if(v.l<=q[i].l&&v.h>=q[i].h&&v.f>=q[i].f){d=i;break;}
   }
   if(d==n){if(n<k)++n;else --d;}
   while(d&&q[d-1].f<v.f)q[d]=q[d-1],--d;
   q[d]=v;
  }
 } z[M][M];
 int t[M],reach[M][M];
 double edge[M][M];
 void write(const Node&r,const State&s,int*&p){
  if(!r.x){
   for(int i=t[r.a];i<t[r.b+1];++i)*p++=s.p[i];
  }else{write(*r.x,s,p);write(*r.y,s,p);}
 }
 void go(const State&s,int m,int keep,double price,double jitter,unsigned seed,int slack,double start,int *out,int&l,int&h,double&score){
  double scale=.001+38*min(.01,s.invQG);
  int left[M],right[M];
  double a[M],b[M];
  auto val=[&](int u,int v){return (sv(u,v)*s.invQG-.002*rv(u,v))/scale;};
  for(int i=0;i<=m;i++){
   int u=left[i]=s.at(t[i]-1),v=right[i]=s.at(t[i]);
   double g=val(u,v);
   a[i]=.5*g;
   if(u>=0&&v>=0)a[i]+=.5*(res[u]-bid[v])/scale;
   b[i]=g-a[i];
  }
  for(int i=0;i<=m;i++)for(int j=0;j<=m;j++){
   seed=seed*1664525+1013904223;
   edge[i][j]=i==j?0:val(left[i],right[j])-a[i]-b[j]+jitter*shock[seed>>16];
  }
  for(int k=1;k<m;k++){
   int limit=N;
   for(int i=k-1;i>=0;i--){
    for(int p=t[i];p<t[i+1];p++)
     for(int v:succ[s.p[p]])if(s.pos[v]>=t[k])limit=min(limit,s.pos[v]);
    reach[i][k]=limit;
   }
  }
  for(short i=0;i<m;i++){
   int low=-N,high=N;
   for(int p=t[i];p<t[i+1];p++){
    int u=s.p[p];low=max(low,lo[u]-p-slack);high=min(high,hi[u]-p+slack);
   }
   z[i][i+1].n=1;
   z[i][i+1].q[0]={0.,i,i,(short)low,(short)high,nullptr,nullptr};
  }
  double rate=price*(INV_B/scale);
  Node win{};score=start;l=h=0;
  for(int len=2;len<=m;len++)for(int i=0,j=len;j<=m;i++,j++){
   auto&d=z[i][j];d.n=0;
   for(int k=i+1;k<j;k++){
    int L=t[k]-t[i],R=t[j]-t[k];
    auto&X=z[i][k];auto&Y=z[k][j];
    bool reverse=reach[i][k]>=t[j];
    double charge=((s.PO[t[j]]-s.PO[t[k]])*(s.PP[t[k]]-s.PP[t[i]])-(s.PP[t[j]]-s.PP[t[k]])*(s.PO[t[k]]-s.PO[t[i]]))*rate;
    auto record=[&](Node&x,Node&y,double f,int w,int v){
     int low=max(int(x.l)-w,int(y.l)-v),high=min(int(x.h)-w,int(y.h)-v);
     if(low>high||t[i]+high<t[0]||t[j]+low>t[m])return;
     Node e{f,x.a,y.b,(short)low,(short)high,&x,&y};
     if(low<=0&&high>=0){
      double value=f+edge[i][x.a]+edge[y.b+1][j];
      if(value>score+1.e-10)score=value,l=t[i],h=t[j],win=e;
     }
     d.add(e,keep);
    };
    for(int r=0;r<X.n;r++)for(int u=0;u<Y.n;u++){
     auto&x=X.q[r];auto&y=Y.q[u];
     double f=x.f+y.f;
     record(x,y,f+edge[x.b+1][y.a],0,0);
     if(reverse)record(y,x,f+edge[y.b+1][x.a]-charge,-L,R);
    }
   }
  }
  if(h){int*p=out+l;write(win,s,p);}
 }
 int pick(const State&s,RNG&r,int n,int maxlen){
  int width=min(N,n*(maxlen+1)/2),start=r.range(N-width+1);
  if(BADN&&r.range(8)<4)start=clamp(s.pos[BADA[r.range(BADN)]]-r.range(width),0,N-width);
  if(!r.range(8))start=r.range(2)?0:N-width;
  t[0]=start;
  int m=0;
  while(m<n&&start<N){
   start+=maxlen==1?1:min(1+r.range(maxlen),coalFwd[s.p[start]]>0?coalFwd[s.p[start]]:1);
   t[++m]=min(start,N);
  }
  return m;
 }
};
