static int invK,invQ[505][12],nr[505];
struct Wings{
 int mode,base[505][24],len[505],pick[505][32];
 int l[505],h[505];
 void reset(){
  copy(lo.begin(),lo.end(),l);copy(hi.begin(),hi.end(),h);
  for(int v=0;v<N;v++){
   int n=0;double k[24];
   for(int u=0;u<N;u++){
    if(weight[u][v]<-1.e6)continue;
    double q=weight[u][v]-alpha*res[u];
    if(n==24&&q<=k[23])continue;
    int m=min(n,23);
    while(m&&q>k[m-1])k[m]=k[m-1],base[v][m]=base[v][m-1],m--;
    k[m]=q;base[v][m]=u;n=min(24,n+1);
   }
   len[v]=n;nr[v]=min(n,12);
   copy_n(base[v],nr[v],invQ[v]);
   for(int i=0;i<32;i++)pick[v][i]=n?invQ[v][slotsQ[min(n,12)][i]]:v;
  }
 }
 void watch(const State&s){
  for(int u=0;u<N;u++){
   int a=lo[u],b=hi[u];
   if(mode&4){
    for(int v:pred[u])a=max(a,s.pos[v]+1);
    for(int v:succ[u])b=min(b,s.pos[v]-1);
   }
   l[u]=a;h[u]=b;
  }
 }
 void order(const State&s,int id,bool reverse){
  int n=reverse?len[id]:PREFN[id],out[24];double k[24];
  const double beta=(.001+38*min(.01,s.invQG)),scale=1./beta,inv=INV_B*scale;
  auto w=[&](int i,int j){
   unsigned q=junction[i][j];
   return ((q&524287)*.001*s.invQG-(q>>19)*.000002);
  };
  for(int t=0;t<n;t++){
   int u=reverse?base[id][t]:id,v=reverse?id:preferred[id][t];
   int i=s.pos[u]+1,j=s.pos[v];
   int x=i==N?N:s.p[i],y=j?s.p[j-1]:N;
   ll o=s.PO[j]-s.PO[i],p=s.PP[j]-s.PP[i];
   double ca=clamp((o*PIN[u]-p*O[u])*inv,-.6,2.),cb=clamp((p*O[v]-o*PIN[v])*inv,-.6,2.);
   auto penalty=[&](int a,int pos){
    int gap=max(0,max(l[a]-pos,pos-h[a]));
    return .17*min(gap,6);
   };
   double a=penalty(u,j-(i<=j))+ca,b=penalty(v,i-(i>j))+cb;
   double delta=w(u,v),z=delta*scale,reg=(delta-res[u]-bid[v])*scale;
   double leave=reverse? (x==N?0:(w(u,x)-bid[x]-res[u])*scale):(y==N?0:(w(y,v)-res[y]-bid[v])*scale);
   int stable=reverse?trust[u]:(y<N?trust[y]:0);
   double val=.28*z+.72*reg-.41*clamp(leave,-.7,.65)-.22*stable/16.;
   double pain=(mode&8?.90:.53)*min(a,b)+(mode&16?.3:.085)*max(a,b);
   val-=pain+.23*abs(i-j)/N+.065*tax[u][v]*scale;
   if(mode&32){
    // Rate both one-job rotations by the two best retained arcs.
    auto loss=[&](int a,int b){return a==N||b==N?0.:(res[a]+bid[b]-w(a,b))*scale;};
    double peak=-2.;
    if(i!=j&&j+1!=i)for(int side=0;side<2;side++){
     int k0=side?j+1:i-1;if(k0==j||k0==i)continue;
     int t=k0?s.p[k0-1]:N,r=k0<N?s.p[k0]:N;
     double q=loss(t,r),L=loss(y,r),R=loss(t,x);
     peak=max(peak,reg+q-L-R+.88*min(1.,max(L,R))-(side?b:a));
    }
    val=.51*val+.49*peak;
   }
   val+=.12*(t==0)-2.4*(i==j);
   int e=(reverse?u:v)|((a<b?1:2)<<16),m=t;
   while(m&&k[m-1]<val)k[m]=k[m-1],out[m]=out[m-1],m--;
   k[m]=val;out[m]=e;
  }
  if(reverse){
   for(int i=0;i<nr[id];i++)invQ[id][i]=out[i]&65535;
   for(int i=0;i<32;i++)pick[id][i]=n?out[slotsQ[min(n,12)][i]]:id;
  }else copy_n(out,n,PREF.data()+24*id);
 }
} wings;
static void prepareIncoming(){wings.reset();}
