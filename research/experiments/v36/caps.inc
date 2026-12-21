// Diagnostic upper bound. Relax tile continuity using a multiplier on
// the difference between the two estimates of every occupied center.
struct Caps{
 static constexpr int M=505;
 double d[M][M],clip[M][M],buy[M],sell[M],xi[M],in[M],out[M];
 int perm[M];
 double assign(int n){
  // Minimum cost perfect matching, augment one row at a time.
  int column[M]={},from[M]={};
  fill_n(buy,n+1,0.);fill_n(sell,n+1,0.);
  for(int i=1;i<=n;i++){
   column[0]=i;int c=0;double g[M];bool alive[M]={};
   fill_n(g,n+1,1.e40);
   do{
    alive[c]=true;int u=column[c],b=0;
    double *cost=d[u-1];double base=buy[u],v=1.e30;
    for(int j=1;j<=n;j++)if(!alive[j]){
     double y=cost[j-1]-base-sell[j];
     if(y<g[j])g[j]=y,from[j]=c;
     if(g[j]<v)v=g[j],b=j;
    }
    for(int j=0;j<=n;j++){
     if(alive[j])buy[column[j]]+=v,sell[j]-=v;
     else g[j]-=v;
    }
    c=b;
   }while(column[c]);
   do{
    int b=from[c];column[c]=column[b];c=b;
   }while(c);
  }
  for(int j=1;j<=n;j++)perm[column[j]-1]=j-1;
  return -sell[0];
 }
 double price(const State&s,const Volume&v,int i,int j){
  if(i==j)return 1.e3;
  if(i==N){
   if(lo[j]>0||!pred[j].empty())return 1.e3;
   clip[i][j]=-.5;double z=-.5+v.mid[j];
   return -.5*v.merit(j,z)+xi[j]*z;
  }
  if(j==N){
   if(hi[i]<N-1||!succ[i].empty())return 1.e3;
   clip[i][j]=.5;double z=.5-v.mid[i];
   return -.5*v.merit(i,z)-xi[i]*z;
  }
  if(!canBeAdj(i,j))return 1.e3;
  double a=max(v.left[i]+v.mid[i],v.left[j]-v.mid[j]),b=min(v.right[i]+v.mid[i],v.right[j]-v.mid[j]);
  if(b+1.e-10<a)return 1.e3;
  double t=(v.y[i]+v.y[j]+2*(xi[i]-xi[j]))/v.kappa+v.x[i]*v.mid[i]-v.x[j]*v.mid[j];
  t=max(a,min(b,t/max(v.x[i]+v.x[j],1e-15)));clip[i][j]=t;
  double l=t-v.mid[i],r=t+v.mid[j];
  return -s.invQG*sv(i,j)+.002*rv(i,j)-.5*(v.merit(i,l)+v.merit(j,r))-xi[i]*l+xi[j]*r;
 }
 void go(const State&s,Volume &v){
  double incumbent=s.F();
  double points=100*exp(incumbent)/U;
  for(double k:{1.,2.,2.75,3.5,4.25,5.5}){
   v.bend=k;v.setup();
   double best=1.e10;
   fill_n(xi,N+1,0.);
   for(int t=0;t<9;t++){
    for(int i=0;i<=N;i++)for(int j=0;j<=N;j++)d[i][j]=price(s,v,i,j);
    double a=assign(N+1);
    double head=logq(s.G)-s.G*s.invQG+v.offset-v.loss;
    double bound=head-a;
    double relaxed=0,cost=0,token=0,center=-.5;
    int hits=0;
    for(int i=0;i<=N;i++){
     int u=i?s.p[i-1]:N,z=i<N?s.p[i]:N;hits+=perm[u]==z;relaxed+=d[u][z];
     cost+=d[u][perm[u]];
     if(u<N){
      double x=center+v.mid[u];token+=v.merit(u,x);center+=v.x[u];
     }
    }
    if(head-relaxed<incumbent-1e-9||abs(cost-a)>1e-9||relaxed+1.e-9<a)abort();
    best=min(best,bound);
    double extra=v.offset-v.loss+token+s.cost*INV_B;
    printf("%.3f %d %.7f %.7f %.7f %.7f %.7f %.7f %.7f\n",k,t,points,points*expm1(bound-incumbent),points*expm1(best-incumbent),points*expm1(head-relaxed-incumbent),points*(relaxed-a),points*extra,hits/double(N+1));
    for(int i=0;i<=N;i++){
     int j=perm[i];double z=clip[i][j];
     if(i<N)out[i]=z-v.mid[i];
     if(j<N)in[j]=z+v.mid[j];
    }
    for(int i=0;i<N;i++)xi[i]+=.62/sqrt(t+2.)*v.kappa*v.x[i]*(in[i]-out[i]);
    for(auto&e:v.arcs){
     int i=e.a,j=e.b;
     double travel=.5*(in[i]+out[i]-in[j]-out[j])+v.mid[i]+v.mid[j];
     double delta=max(-e.mu,.87/sqrt(t+1.)*e.rate*travel);
     e.mu+=delta;v.y[i]-=delta;v.y[j]+=delta;v.loss+=delta*(v.mid[i]+v.mid[j]);
    }
   }
  }
 }
} capStudy;
