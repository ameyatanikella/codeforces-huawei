// An exchange is a single cycle of cut destinations. A cut after
// position i-1 points to the piece beginning at the next cut in
// this cycle. The route is valid only if it visits every piece.
struct Rings{
 static constexpr int K=8;
 short choices[505][K],n[505],L[505][505],H[505][505];
 double g[505][505];
 int p[6];
 void apply(State&s,double stop){
  auto val=[&](int a,int b){return sv(a,b)*s.invQG-.002*rv(a,b);};
  double best=s.F();
  for(int i=0;i<=N;i++){
   double r[K];int k=0,u=s.at(i-1);
   int x=-N,y=N;
   for(int j=i;j<N;j++){
    int t=s.p[j];x=max(x,lo[t]-j);y=min(y,hi[t]-j);
    L[i][j+1]=x;H[i][j+1]=y;
   }
   for(int j=0;j<=N;j++){
    int v=s.at(j);
    double z=g[i][j]=val(u,v)-val(u,s.at(i));
    if(i==j||u==v||(u>=0&&v>=0&&!canBeAdj(u,v)))continue;
    z-=v<0?0.:bid[v];
    if(k==K&&z<=r[K-1])continue;
    int h=min(K-1,k);
    while(h&&r[h-1]<z)r[h]=r[h-1],choices[i][h]=choices[i][h-1],--h;
    r[h]=z;choices[i][h]=j;
    k=min(k+1,K);
   }
   n[i]=k;
  }
  auto close=[&](int m,double change){
   int cur=0,at=p[0],order[6];
   ll ctx=s.PO[at],bill=0;
   // Walk the new connections, accumulating the exact cross-piece
   // bill and checking all the time windows with range intersections.
   for(int j=1;j<m;j++){
    int l=p[(cur+1)%m],next=-1,r=N+1;
    for(int q=0;q<m;q++)if(p[q]>l&&p[q]<r)next=q,r=p[q];
    if(next<0||at-l<L[l][r]||at-l>H[l][r])return;
    order[j]=l;
    bill+=(ctx-s.PO[l])*(s.PP[r]-s.PP[l]);
    ctx+=s.PO[r]-s.PO[l];
    at+=r-l;cur=next;
   }
   if(s.cost+bill>B||s.F()+change-bill*INV_B<=best-1e-12)return;
   vector<int>v=s.p;
   at=p[0];
   for(int j=1;j<m;j++){
    int l=order[j],r=N+1;
    for(int q=0;q<m;q++)if(p[q]>l)r=min(r,p[q]);
    copy(s.p.begin()+l,s.p.begin()+r,v.begin()+at);at+=r-l;
   }
   if(!validOrder(v))return;
   double f=scoreF(v);
   if(f>best+1e-12){
    State a;a.init(v);
    if(a.cost!=s.cost+bill)abort();
    offerBest(a);best=f;
   }
  };
  auto visit=[&](auto&rec,int m,int u,double gain)->void{
   if(m==3||m==5)close(m,gain+g[u][p[0]]);
   if(m==5)return;
   for(int i=0;i<n[u];i++){
    int j=choices[u][i];if(j<=p[0])continue;
    int a=1;while(a<m&&p[a]!=j)++a;
    if(a<m)continue;
    p[m]=j;rec(rec,m+1,j,gain+g[u][j]);
   }
  };
  for(p[0]=0;p[0]<N&&elapsed()<stop;++p[0])visit(visit,1,p[0],0.);
  s=BEST;
 }
};
