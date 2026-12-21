// Enumerate both lengths of a rotation around a sampled cut. The possible
// displacements form a staircase under the window and precedence limits.
// The two outer joins have unary prices. The middle join and the token
// cross product couple the choices.
static bool compass(const State&s,RNG&r,Move&m,double invT,double price,double&carry){
 int b=1+r.range(N-1);
 if(BADN&&r.range(16)<BIAS)b=1+s.pos[BADA[r.range(BADN)]];
 if(b>=N)return false;
 int u=s.p[b-1],v=s.p[b];
 int length[2][20],n[2]={},radius=RANGE;
 for(int side=0;side<2;++side){
  int maxd=side?N-b:b;
  auto put=[&](int j){
   if(j<=0||j>maxd||j>radius)return;
   int h=n[side];for(int k=0;k<h;k++)if(length[side][k]==j)return;
   length[side][h]=j;n[side]++;
  };
  for(int a=1;a<=NEAR;a++)put(a);
  put(side?coalFwd[v]:coalBwd[u]);
  int nz=side?PREFN[u]:nr[v];
  for(int t=0;t<min(SCAN,nz);++t){
   int id=side?PREF[24*u+t]&65535:invQ[v][t];
   put(side?s.pos[id]-b:b-1-s.pos[id]);
  }
  if(radius>NEAR)put(1+r.range(min(maxd,radius)));
 }
 double best=-1e5,T=1/invT,alpha=s.invQG*.001;
 auto val=[&](int i,int j){
  uint32_t g=junction[i][j];return (g&524287)*alpha-(g>>19)*.000002;
 };
 int seed=r.next()&65535;
 double old=val(u,v);
 int a=-1,c=-1;
 struct End{int k,id;double delta,tax,q,p;};
 End y[20];int ny=0;
 auto rent=[&](int i,int j,double q){return i==N||j==N?0.:max(0.,res[i]+bid[j]-q);};
 for(int j=0;j<n[1];j++){
  int z=b+length[1][j],x=z==N?N:s.p[z],d=s.p[z-1];
  if(z-1>hi[u]+8)continue;
  double q=val(u,x);
  y[ny++]={z,d,q-val(d,x)-old,rent(u,x,q),(s.PO[z]-s.PO[b])*(price*INV_B),(s.PP[z]-s.PP[b])*(price*INV_B)};
 }
 for(int i=0;i<n[0];i++){
  int k=b-length[0][i],x=k?s.p[k-1]:N,d=s.p[k];
  if(k<lo[v]-8)continue;
  double t=val(x,v),dt=t-val(x,d),w=rent(x,v,t),P=s.PP[b]-s.PP[k],Q=s.PO[b]-s.PO[k];
  for(int j=0;j<ny;++j){
   auto& e=y[j];
   double mid=val(e.id,d);
   double f=dt+e.delta+mid+Q*e.p-P*e.q;
   double slack=coins[seed&4095]*T,noise=shock[(seed+7919)&65535]*T;
   seed=(seed+497)&65535;
   double room=max({w,e.tax,rent(e.id,d,mid)});
   double key=f+min(room,CAP*scal)*REBATE+HEAT*noise+BASE*slack;
   if(key<=best)continue;
   Move tmp;tmp.a=k;tmp.b=b;tmp.c=e.k-1;
   if(!precedenceBlock(s,tmp))continue;
   a=k;c=e.k;best=key;carry=slack;
  }
 }
 if(a<0)return false;
 m.a=a;m.b=b;m.c=c-1;deltaBlock(s,m);return true;
}
