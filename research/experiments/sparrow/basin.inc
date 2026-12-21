// Entropy-smoothed cycle covers inside overlapping bands of ranks.
// An agent supplies one unit across all bands and must take the same
// incoming as outgoing mass within each band. Every band has a capacity.
// Finite iterations give a ranking only. The true route stays intact.
struct Basin{
 static constexpr int K=12,L=505;
 struct Arc{int v;double k;};
 int mode=0,rounds=0,n=0;
 double charge=0,temp=0,unit=0,massError=0,flowError=0,spent=0;
 double a[L][K],b[L][K],f[L][K],g[L][K],prior0[L][K],prob[L][K],sum[K];
 float probEdge[L][L];
 vector<Arc> out[L];
 bool active=false,reverse=false;
 void init(int m){
  mode=m;active=false;
  temp=m&1?.065:m&2?.205:.114;
  charge=m&4?.0:m&8?.77:.34;
  rounds=m&16?7:m&32?27:15;
  if(m&64)rounds=0;
 }
 void add(const State&s,int i,int j){
  double w=weight[i][j];
  if(w<-1.e3)return;
  if(mode&128)w+=toll*tax[i][j];
  double z=(w-res[i]-bid[j])/unit;
  if((mode&256)&&s.pos[j]==s.pos[i]+1)z-=.16;
  if((mode&512)&&s.pos[j]==s.pos[i]+1)z+=.18;
  out[i].push_back({j,exp(clamp(z/temp,-18.,5.))});
 }
 void solve(const State&s){
  double t=elapsed();
  unit=.001+38*min(.01,s.invQG);
  const double width=double(N)/K,leak=(mode&1024)?.004:(mode&2048)?.37:.05;
  for(int i=0;i<N;i++){
   out[i].clear();
   for(int j:preferred[i])add(s,i,j);
   auto l=lo[i],r=hi[i];
   int h=l,q=r;
   for(int j:pred[i])h=max(h,s.pos[j]+1);
   for(int j:succ[i])q=min(q,s.pos[j]-1);
   double x[K],best=1.e30;
   for(int k=0;k<K;k++){
    int p=min(N-1,int(width*(k+.5)));
    double c=(double(s.PO[p])*PIN[i]-double(s.PP[p])*O[i])*INV_B/unit;
    double delta=max(0.,max(l-p,p-r)-.5*width)/width;
    double constr=max(0.,max(h-p,p-q)-.5*width)/width;
    double d=abs(s.pos[i]-p)/width;
    double prior=mode&4096?0.:(mode&8192?.28:.091)*min(6.,d);
    if(!(mode&16384))prior+=min(6.,1.5*delta)+.26*min(6.,constr);
    x[k]=charge*c+prior;best=min(best,x[k]);
   }
   if(mode&32768)fill_n(x,K,0.),best=0.;
   for(int k=0;k<K;k++){
    double value=exp(-.5*min(27.,(x[k]-best)/temp));
    a[i][k]=b[i][k]=prior0[i][k]=value;
   }
   fill_n(probEdge[i],N,0.f);
  }
  // Include inbound alternatives missed by the current outgoing list.
  for(int j=0;j<N;j++)for(int k=0;k<nr[j];k++){
   int i=invQ[j][k];auto&v=preferred[i];
   if(find(v.begin(),v.end(),j)==v.end())add(s,i,j);
  }
  for(int step=0;step<=rounds;step++){
   double x[K]={},y[K]={};
   for(int i=0;i<N;i++)for(int k=0;k<K;k++){
    x[k]+=a[i][k];y[k]+=b[i][k];
   }
   // Diffuse background accounts for connections across bands and for
   // arcs that have been pruned. Multiplication costs O(K * candidates).
   for(int i=0;i<N;i++)for(int k=0;k<K;k++){
    f[i][k]=leak*y[k]/N;g[i][k]=leak*x[k]/N;
   }
   for(int i=0;i<N;i++)for(auto e:out[i]){
    int j=e.v;double w=e.k;
    for(int k=0;k<K;k++){
     f[i][k]+=w*b[j][k];g[j][k]+=w*a[i][k];
    }
   }
   fill_n(sum,K,0.);massError=flowError=0.;
   for(int i=0;i<N;i++){
    double z=0.,r=0.,h=0.;
    for(int k=0;k<K;k++){
     f[i][k]*=a[i][k];g[i][k]*=b[i][k];
     r+=f[i][k];h+=g[i][k];
     z+=prob[i][k]=sqrt(f[i][k]*g[i][k]);
     flowError+=abs(f[i][k]-g[i][k]);
    }
    massError+=abs(r-1.)+abs(h-1.);
    for(int k=0;k<K;k++){
     prob[i][k]/=z;sum[k]+=prob[i][k];
    }
   }
   if(step==rounds)break;
   for(int k=0;k<K;k++)sum[k]=(mode&65536)?1.:sqrt(width/sum[k]);
   for(int i=0;i<N;i++)for(int k=0;k<K;k++){
    // Simultaneous damped projections to shared band mass, and then
    // toward each band's capacity. All scalings remain strictly positive.
    double h=prob[i][k]*sum[k];
    a[i][k]=clamp(a[i][k]*sqrt(h/f[i][k]),1.e-12,1.e12);
    b[i][k]=clamp(b[i][k]*sqrt(h/g[i][k]),1.e-12,1.e12);
   }
  }
  massError*=.5/N;flowError*=.5/N;
  for(int i=0;i<N;i++)for(auto e:out[i]){
   int j=e.v;double z=0;
   for(int k=0;k<K;k++)z+=a[i][k]*b[j][k];
   double x=e.k*z;
   if(!(x>=0&&x<1.e40))abort();
   probEdge[i][j]=x;
  }
  active=true;reverse=mirrored;
  ++n;spent+=elapsed()-t;
 }
 double belief(int i,int j)const{
  if(!active)return 0.;
  double p=reverse==mirrored?probEdge[i][j]:probEdge[j][i];
  return log(1.+80.*p);
 }
 void show(long it,long accepted){
  fprintf(stderr,"basin %ld %ld %d %.6f %.5f %.5f\n",it,accepted,n,spent,massError,flowError);
 }
} basin;
