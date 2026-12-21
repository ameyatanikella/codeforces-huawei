struct Weave {
 struct Item{int l,r,x,y,w,need; ll sum,price;};
 Item t[2][505];
 struct Entry{double v[2]; unsigned char src[2];};
 Entry table[505][505];
 int count=0;
 bool run(State&s,RNG&r,int mode){
  int n[2]={},group[505],idx[505],k0=r.range(N);
  double prob=.15+.7*r.uni(),q=.2+.8*r.uni();
  for(int j=0;j<2;j++)t[j][0]={0,N,0,0,0,0,0,0};
  for(int i=0;i<N;){
   int e=i+1;
   while(e<N&&r.uni()>q)e++;
   int a=mode==0?int(r.uni()<prob):mode==1?int(i>=k0):mode==2?int((i/(k0%32+1))&1):int((s.PO[e]-s.PO[i])*s.PP[N]<2*prob*(s.PP[e]-s.PP[i])*s.PO[N]);
   int h=++n[a];
   auto &b=t[a][h];auto &p=t[a][h-1];
   b={s.p[i],s.p[e-1],0,N,p.w+e-i,0,p.sum+s.PO[e]-s.PO[i],s.PP[e]-s.PP[i]};
   for(int j=i;j<e;j++){
    int u=s.p[j];group[u]=a;idx[u]=h;
    b.x=max(b.x,lo[u]+e-j);b.y=min(b.y,hi[u]+e-j);
    for(int v:pred[u])if(group[v]!=a)b.need=max(b.need,idx[v]);
   }
   i=e;
  }
  if(!n[0]||!n[1])return false;
  auto w=[&](int u,int v){auto g=junction[u][v];return (g&524287)*(.001*s.invQG)-(g>>19)*.000002;};
  table[0][0].v[0]=table[0][0].v[1]=0;
  for(int i=0;i<=n[0];i++)for(int j=0;j<=n[1];j++){
   if(!(i|j))continue;
   auto&d=table[i][j];d.v[0]=d.v[1]=-1e9;
   int k=t[0][i].w+t[1][j].w;
   for(int b=0;b<=1;b++){
    int at=b?j:i,other=b?i:j;
    auto&u=t[b][at];
    if(!at||u.x>k||u.y<k||other<u.need)continue;
    int x=i-!b,y=j-b;
    auto&f=table[x][y];
    if(max(f.v[0],f.v[1])< -1e5)continue;
    double a=f.v[0]+w(t[0][x].r,u.l),c=f.v[1]+w(t[1][y].r,u.l);
    d.v[b]=max(a,c)-(t[0][x].sum+t[1][y].sum)*u.price*INV_B;
    d.src[b]=c>a;
   }
  }
  auto&z=table[n[0]][n[1]];
  int side=z.v[1]>z.v[0],k=N;auto p=s.p;
  while(k){
   int prev=table[n[0]][n[1]].src[side];
   auto&u=t[side][n[side]--];int l=s.pos[u.l],e=s.pos[u.r]+1;
   k-=e-l;copy(s.p.begin()+l,s.p.begin()+e,p.begin()+k);side=prev;
  }
  if(p!=s.p&&fullCost(p)<=B&&scoreF(p)>s.F()+1e-12&&validOrder(p)){
   s.init(p);offerBest(s);return true;
  }
  return false;
 }
};
