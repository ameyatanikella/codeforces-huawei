// Approximate position marginals on a sparse directed factor graph.
// A left message includes incoming links, a right message outgoing links.
// Feeding left only into left (and right into right) excludes the join
// being evaluated. The two messages meet at neighbouring positions.
// Row and column scalings make popular successors compete for capacity.
struct Beliefs{
 static constexpr int R=32,H=40;
 struct Row{float x[R];};
 struct Join{float p;int v;};
 Join e[505][H];
 int d[505];
 Row prior[505],left[505],right[505],incoming[505],outgoing[505];
 float a[505],b[505],x[505],y[505],ranked[505][505];
 double unit=0,spent=0;int runs=0,mode=0;
 static void update(Row&to,const Row&from,const Row&p,float mix){
  float tot=0;
  for(int h=0;h<R;h++)tot+=p.x[h]*(from.x[h]+.001f);
  float m=mix/tot;
  for(int h=0;h<R;h++)to.x[h]=(1.f-mix)*to.x[h]+p.x[h]*(from.x[h]+.001f)*m;
 }
 static float dot(const Row&l,const Row&r,float shift){
  float z=0,g=0;
  for(int h=0;h<R;h++)z+=l.x[h]*r.x[h];
  for(int h=1;h<R;h++)g+=l.x[h-1]*r.x[h];
  return z+shift*(g-z)+.00003f;
 }
 void compute(const State&s,int plan){
  auto t=elapsed();
  unit=.001+38*min(.01,s.invQG);
  double temp=unit*(plan&1?.062:plan&2?.166:.103);
  float shift=min(1.,double(R)/N);
  int depth=plan&4?1:plan&8?8:4;
  for(int u=0;u<N;u++){
   int i=s.pos[u],low=lo[u],high=hi[u];
   if(!(plan&16)){
    for(int v:pred[u])low=max(low,s.pos[v]+1);
    for(int v:succ[u])high=min(high,s.pos[v]-1);
   }
   Row& p=prior[u];float peak=-1e30f,tot=0;
   for(int h=0;h<R;h++){
    int k=(2*h+1)*N/(2*R);
    int j=k+(k>i);
    double bill=((s.PO[j]-s.PO[i])*PIN[u]-(s.PP[j]-s.PP[i])*O[u])*INV_B;
    double dis=max({low-k,k-high,0});
    double walk=double(abs(i-k))/N;
    double val=(plan&32?.35:plan&64?1.45:.80)*bill+unit*((plan&128?0.:plan&256?2.42:.72)*walk+.044*dis);
    p.x[h]=float(-val/temp);peak=max(peak,p.x[h]);
   }
   for(float&v:p.x)tot+=v=expf(max(-16.f,v-peak));
   for(float&v:p.x)v/=tot;
   left[u]=right[u]=p;
   a[u]=b[u]=1;
   Join q[505];int n=0;
   for(int v=0;v<N;v++){
    ranked[u][v]=-22.f;
    if(weight[u][v]<-99.)continue;
    double raw=sv(u,v)*s.invQG-.002*rv(u,v)-res[u]-bid[v];
    double g=raw-.10*tax[u][v]-.28*unit*abs(i+1-s.pos[v])/N;
    q[n++]={float(g/temp),v};
   }
   int count=d[u]=min(H,n);
   if(n>H)nth_element(q,q+H,q+n,[](auto l,auto r){return l.p>r.p;});
   for(int i0=0;i0<count;i0++){
    int v=q[i0].v;
    double raw=sv(u,v)*s.invQG-.002*rv(u,v)-res[u]-bid[v];
    double bias=(plan&512)&&s.pos[v]==i+1?.15*unit:0.;
    e[u][i0]={float(exp(clamp((raw-bias)/temp,-14.,7.))),v};
   }
  }
  for(int iter=0;iter<=depth;iter++){
   for(int u=0;u<N;u++)x[u]=y[u]=.0004f,incoming[u]=outgoing[u]=Row{};
   for(int u=0;u<N;u++)for(int j=0;j<d[u];j++){
    auto [p,v]=e[u][j];
    float w=p*dot(left[u],right[v],shift);
    x[u]+=b[v]*w;y[v]+=a[u]*w;
    if(iter==depth){
     ranked[u][v]=logf(w*a[u]*b[v]);
     continue;
    }
    float c=p*a[u],f=p*b[v];
    for(int h=0;h<R;h++){
     incoming[v].x[h]+=c*left[u].x[h];
     outgoing[u].x[h]+=f*right[v].x[h];
    }
   }
   for(int u=0;u<N;u++){
    if(!(plan&1024)){
     a[u]=clamp(sqrtf(a[u]/x[u]),.003f,400.f);
     b[u]=clamp(sqrtf(b[u]/y[u]),.003f,400.f);
    }
    if(plan&2048)continue;
    Row&l=incoming[u];Row&r=outgoing[u];
    for(int h=R-1;h;h--){
     l.x[h]+=shift*(l.x[h-1]-l.x[h]);
     r.x[R-h-1]+=shift*(r.x[R-h]-r.x[R-h-1]);
    }
    update(left[u],l,prior[u],.64f);
    update(right[u],r,prior[u],.64f);
   }
  }
  spent+=elapsed()-t;++runs;
 }
} belief;
