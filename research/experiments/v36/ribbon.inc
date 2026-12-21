struct Ribbon{
 static constexpr int L=65;
 struct Part{
  int a,b,p,q,early,late,req,sz,pr,tail;
  ll P,O;
 };
 struct Msg{double x,y;unsigned char px,py;};
 Msg table[L][L];
 Part r[2][L];int mark[505],generation=0,gid[505];
 int count[2];
 int width=atoi(envs("WIDTH","24")),block=atoi(envs("BLOCK","4")),run=atoi(envs("RUN","8")),shape=atoi(envs("SHAPE","0"));
 int uphill=atoi(envs("UPHILL","1")),stale=atoi(envs("STALE","8192")),pinned=atoi(envs("PINNED","0"));
 double start=atof(envs("START","0.065")),finish=atof(envs("FINISH","0.016")),subsidy=atof(envs("SUBSIDY","0.25")),margin=atof(envs("MARGIN","0"));
 ll tries=0,accepted=0,won=0,nodes=0,altered=0;
 float add[2048];uint32_t odds[2048];
 Ribbon(){
  fill_n(mark,N,0);
  for(int i=0;i<2048;i++){double y=exp(-i/96.);add[i]=log1p(y);odds[i]=uint32_t(4294967296.*y/(1+y));}
 }
 inline double combine(double x,double y,double T,double K,RNG&rng,unsigned char &parent){
  parent=y>x;double d=abs(y-x);
  double w=max(x,y);
  if(uphill&&d<21*T){
   int z=int(d*K+.5);parent^=uint32_t(rng.next())<odds[z];
   w+=T*add[z];
  }
  return w;
 }
 // Interleave two lists of consecutive chunks. For each prefix length and last list,
 // sum over both possible preceding lists. A forward sample stores one predecessor.
 int join(State&s,RNG&rng,int l,int h,double T){
  int u=h-l;tries++;
  int k=1+rng.range(block),ng=1+rng.range(run),d=rng.range(2);
  if(shape==1)ng=max(2,u/k/2);
  if(shape==2)k=1;
  if(shape==3)ng=1;
  int end=h;
  generation++;count[0]=count[1]=0;
  int before=l?s.p[l-1]:N;
  for(auto&x:r)x[0]={0,0,before,before,0,0,0,0,0,0,0,0};
  for(int i=l;i<end;){
   int j=min(end,i+1+rng.range(2*k-1));
   if(count[d]>=L-1){end=i;break;}
   int m=++count[d];Part&c=r[d][m],&z=r[d][m-1];
   int a=0,b=N,req=0;
   for(int t=i;t<j;t++){
    int v=s.p[t];a=max(a,lo[v]+i-t);b=min(b,hi[v]+i-t);
    for(int p:pred[v])if(mark[p]==generation&&((gid[p]&1)!=d))req=max(req,gid[p]>>1);
    mark[v]=generation;gid[v]=2*m+d;
   }
   c={i,j,s.p[i],s.p[j-1],a,b,req,z.sz+j-i,i?s.p[i-1]:N,0,s.PP[j]-s.PP[i],z.O+s.PO[j]-s.PO[i]};
   i=j;
   if(!--ng){ng=1+rng.range(run);d^=1;}
  }
  int n=count[0],m=count[1];
  if(!n||!m)return 0;
  double inv=s.invQG*.001,K=T?96/T:0;
  auto val=[&](int a,int b){
   uint32_t e=junction[a][b];
   return (e&524287)*inv-(e>>19)*.000002;
  };
  constexpr double none=-1e30;
  double br=T*subsidy+margin;
  for(int i=0;i<=n;i++)for(int j=0;j<=m;j++){
   Msg&t=table[i][j];
   Part&a=r[0][i],&b=r[1][j];
   t.x=t.y=none;
   if(!i&&!j){t.x=0;continue;}
   if(i&&j>=a.req){
    int st=l+r[0][i-1].sz+b.sz;
    if(st>=a.early&&st<=a.late){
     auto&q=table[i-1][j];int p=r[0][i-1].q;
     double x=q.x+val(p,a.p)+(p!=a.pr)*br;
     double y=q.y+val(b.q,a.p)+(b.q!=a.pr)*br;
     t.x=combine(x,y,T,K,rng,t.px)-b.O*a.P*INV_B;
    }
   }
   if(j&&i>=b.req){
    int st=l+a.sz+r[1][j-1].sz;
    if(st>=b.early&&st<=b.late){
     auto&q=table[i][j-1];int p=r[1][j-1].q;
     double x=q.x+val(a.q,b.p)+(a.q!=b.pr)*br;
     double y=q.y+val(p,b.p)+(p!=b.pr)*br;
     t.y=combine(x,y,T,K,rng,t.py)-a.O*b.P*INV_B;
    }
   }
   nodes++;
  }
  int after=end<N?s.p[end]:N;
  auto&t=table[n][m];
  unsigned char side;
  combine(t.x+val(r[0][n].q,after),t.y+val(r[1][m].q,after),T,K,rng,side);
  int j=end,idx[L*2],a=0,changes=0;
  while(n||m){
   auto&x=table[n][m];
   int k=side?m--:n--;if(!k)abort();
   idx[a++]=2*k+side;
   auto&q=r[side][k];
   changes+=q.b!=j;
   j-=q.b-q.a;
   side=side?x.py:x.px;
  }
  if(!changes)return 0;
  altered+=changes;
  int temp[505];
  int w=l;
  ll C=0;uint32_t last=before;
  ll G=0,E=0,Z=0;
  for(int j=a-1;j>=0;j--){
   auto&q=r[idx[j]&1][idx[j]>>1];
   int i=q.a;
   C+=(Z-(s.PO[i]-s.PO[l]))*q.P;
   Z+=s.PO[q.b]-s.PO[i];
   uint32_t e=junction[last][q.p],o=junction[q.pr][q.p];
   G+=int(e&524287)-int(o&524287);E+=int(e>>19)-int(o>>19);last=q.q;
   for(;i<q.b;i++)temp[w++]=s.p[i];
  }
  uint32_t e=junction[last][after],o=junction[s.p[end-1]][after];
  G+=int(e&524287)-int(o&524287);E+=int(e>>19)-int(o>>19);
  if(s.cost+C>B)return 0;
  double gain=dlogqFast(s.G,s.invQG,.001*G)-C*INV_B-.000002*E;
  if(!uphill&&gain<=1e-12)return 0;
  if(uphill>1&&gain<0&&gain+T*coins[rng.next()&4095]<0)return 0;
  copy(temp+l,temp+end,s.p.begin()+l);s.rebuild(l,end-1);
  s.Gi+=G;s.Ei+=E;s.cost+=C;s.syncGE();
  accepted++;
  if(s.F()>BEST_F){
   if(!validOrder(s.p)||s.cost!=fullCost(s.p)||abs(scoreF(s.p)-s.F())>1e-9)abort();
   offerBest(s);won++;
   return 2;
  }
  return 1;
 }
 void apply(State&s,RNG&rng,double stop){
  if(s.p.empty()||N<4)return;
  double unit=.001+38*min(.01,s.invQG);
  double t=elapsed(),scale=1/max(1.e-8,stop-t);
  double T=start*unit;
  int last=0;
  for(int it=0;;it++){
   if(!(it&63)){
    double now=elapsed();if(now>=stop)break;
    double f=(now-t)*scale;T=unit*start*pow(finish/start,f);
    if(stale&&it-last>=stale){last=it;s=BEST;}
   }
   int l=rng.range(N),len=min(N,max(5,(width/2+rng.range(width))*(1+rng.range(block))));
   l=clamp(l-rng.range(len),0,N-len);
   if(join(s,rng,l,l+len,T)==2)last=it;
  }
  s=BEST;
 }
};
