// Rank-constrained, entropy-smoothed assignment. Source and destination
// have separate weights in each band. Balance the two flows and give
// every job one unit of total mass. A small uniform term keeps each
// band connected despite pruning. Use the resulting log mass to rank
// candidate edges. No state ever depends on another problem instance.
struct BandPrices{
 static constexpr int K=12;
 using Row=double[K];
 Row a[505],b[505],x[505],y[505],p[505];
 float score[505][505];
 vector<pair<int,double>> out[505];
 double unit=0;
 bool active=false,rev=false;
 double at(int i,int j)const{return rev==mirrored?score[i][j]:score[j][i];}
 void compute(const State&s){
  double w=double(N)/K,t=.065;
  unit=.001+38*min(.01,s.invQG);
  auto add=[&](int i,int j){
   out[i].push_back({j,exp(clamp((weight[i][j]-res[i]-bid[j])/(unit*t),-18.,5.))});
  };
  for(int i=0;i<N;i++){
   out[i].clear();
   for(int j:preferred[i])add(i,j);
   fill_n(score[i],N,-20.723266f);
   int l=lo[i],r=hi[i];
   for(int j:pred[i])l=max(l,s.pos[j]+1);
   for(int j:succ[i])r=min(r,s.pos[j]-1);
   double best=1e30;
   for(int k=0;k<K;k++){
    int h=int(w*(k+.5));
    double z=(double(s.PO[h])*PIN[i]-double(s.PP[h])*O[i])*INV_B/unit;
    auto cost=[&](int d){return clamp(d/w-.5,0.,6.);};
    a[i][k]=.34*z+.091*min(6.,abs(s.pos[i]-h)/w)
         +min(6.,1.5*cost(max(lo[i]-h,h-hi[i])))+.26*cost(max(l-h,h-r));
    best=min(best,a[i][k]);
   }
   for(int k=0;k<K;k++)a[i][k]=b[i][k]=exp(-.5*min(27.,(a[i][k]-best)/t));
  }
  for(int j=0;j<N;j++)for(int h=0;h<nr[j];h++){
   int i=invQ[j][h];auto&v=preferred[i];
   if(find(v.begin(),v.end(),j)==v.end())add(i,j);
  }
  for(int step=0;step<15;step++){
   Row u{},v{},cap{};
   for(int i=0;i<N;i++)for(int k=0;k<K;k++){
    u[k]+=a[i][k];v[k]+=b[i][k];
   }
   for(int i=0;i<N;i++)for(int k=0;k<K;k++){
    x[i][k]=v[k]*.05/N;y[i][k]=u[k]*.05/N;
   }
   for(int i=0;i<N;i++)for(auto [j,h]:out[i])for(int k=0;k<K;k++){
    x[i][k]+=h*b[j][k];y[j][k]+=h*a[i][k];
   }
   for(int i=0;i<N;i++){
    double z=0;
    for(int k=0;k<K;k++){
     x[i][k]*=a[i][k];y[i][k]*=b[i][k];
     z+=p[i][k]=__builtin_sqrt(x[i][k]*y[i][k]);
    }
    for(int k=0;k<K;k++)cap[k]+=p[i][k]/=z;
   }
   for(int k=0;k<K;k++)cap[k]=__builtin_sqrt(w/cap[k]);
   for(int i=0;i<N;i++)for(int k=0;k<K;k++){
    double q=p[i][k]*cap[k];
    a[i][k]=clamp(a[i][k]*__builtin_sqrt(q/x[i][k]),1.e-12,1.e12);
    b[i][k]=clamp(b[i][k]*__builtin_sqrt(q/y[i][k]),1.e-12,1.e12);
   }
  }
  for(int i=0;i<N;i++)for(auto [j,h]:out[i]){
   double m=0;
   for(int k=0;k<K;k++)m+=a[i][k]*b[j][k];
   score[i][j]=log(1.e-9+m*h);
  }
  active=true;rev=mirrored;
 }
} bands;
