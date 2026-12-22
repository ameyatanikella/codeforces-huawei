// Approximate occupancy at each position. Each window is a probability
// distribution. Its mass pays a price for competing for a crowded slot,
// for expected out-of-order pairs and for displacement from cheap slots.
// Supply the resulting uncertainty as an input to the edge predictor.
struct Calendar{
 static constexpr int K=24;
 using Row=array<float,K>;
 double unit,r,center[505],spread[505],slots[505][505],mass[505][505];
 double edge[505][505],d[505],a[505];
 double gap(int u,int v)const{
  return abs(center[u]+1.-center[v])/sqrt(1.+spread[u]+spread[v]);
 }
 void prepare(){
  double maxG=0;
  for(int u=0;u<N;u++){
   double best=0;
   for(int v=0;v<N;v++)if(weight[u][v]>-100.)best=max(best,sv(u,v));
   maxG+=best;
  }
  r=1./max(1.,Qsum+.917*maxG);unit=.001+38.*min(.01,r);
  double rent[505]={},use[505];
  for(int t=0;t<6;t++){
   fill_n(use,N,0.);
   for(int u=0;u<N;u++){
    auto *b=mass[u];
    int l=lowP[u],h=highP[u];
    double best=-1.e100;
    for(int j=l;j<=h;j++){
     double debt=0.;
     if(t){
      for(int x:pred[u])debt+=1.-slots[x][j];
      for(int x:succ[u])debt+=slots[x][j+1];
     }
     b[j]=-2.65*prof[u][j]*INV_B/unit-2.0*debt-rent[j];
     best=max(best,b[j]);
    }
    double z=0;
    for(int j=l;j<=h;j++)z+=b[j]=exp(max(-28.,b[j]-best));
    for(int j=l;j<=h;j++)use[j]+=b[j]/=z;
   }
   for(int j=0;j<N;j++)rent[j]+=.66*log(.005+use[j]);
   for(int u=0;u<N;u++){
    double avg=0,avg2=0;
    for(int j=0;j<N;j++){
     slots[u][j+1]=slots[u][j]+mass[u][j];
     avg+=j*mass[u][j];avg2+=j*j*mass[u][j];
    }
    center[u]=avg;spread[u]=max(0.,avg2-avg*avg);
   }
  }
  for(int u=0;u<N;u++){
   d[u]=a[u]=1;
   for(int v=0;v<N;v++){
    edge[u][v]=0;
    if(weight[u][v]<-100.)continue;
    double x=(sv(u,v)*r-.002*rv(u,v)-res[u]-bid[v]-.19*tax[u][v])/unit;
    edge[u][v]=exp(clamp(x*14.-.47*gap(u,v),-24.,14.));
   }
  }
  // A unit of outgoing and incoming probability per agent, with
  // a little mass left unallocated at both ends of the open path.
  for(int i=0;i<6;i++){
   for(int u=0;u<N;u++){
    double z=.0005;
    for(int v=0;v<N;v++)z+=edge[u][v]*a[v];
    d[u]=1./z;
   }
   double z[505];fill_n(z,N,.0005);
   for(int u=0;u<N;u++)for(int v=0;v<N;v++)z[v]+=edge[u][v]*d[u];
   for(int v=0;v<N;v++)a[v]=1./z[v];
  }
 }
 Row describe(int u,int v)const{
  double g=sv(u,v)*r/unit,e=-.002*rv(u,v)/unit;
  double x=g+e-(res[u]+bid[v])/unit,y=min(1.5,tax[u][v]/unit);
  double z=min(6.,gap(u,v)),delta=(center[v]-1-center[u])/N;
  double w=hi[u]-lo[u]+1,h=hi[v]-lo[v]+1;
  double p=clamp(edge[u][v]*d[u]*a[v],1e-11,.999999);
  double s=sqrt(spread[u]+spread[v]+1.)/N;
  double b=min(1.,abs(delta));
  double t[ ]={1.,g,e,x,min(.0,x),max(0.,x-.12),y,sqrt(y),z,z*z*.1,delta,b,
   min(w,h)/N,max(w,h)/N,sqrt(min(w,h)/N),s,(h-w)/N,log(p),p,sqrt(p),-log(1.-p),double(isAnc(v,u)),x*z,x*s};
  static_assert(sizeof(t)==K*sizeof(double));
  Row q;for(int i=0;i<K;i++)q[i]=float(t[i]);return q;
 }
};
