// A schedule tiles [-.5,.5] by lengths x[u]. With normalized output
// a and price b, x=(a+b)/2 and y=a-b, pair differences are y_i*x_j-x_i*y_j.
// Its bill divided by the budget is a constant minus sum rho*y_i*z_i,
// z_i the center of tile i. The sum of x_i*z_i^2 is also constant.
struct Volume{
 struct Inequality {int a,b;double rate,mu;};
 vector<Inequality> arcs;
 double x[505],mid[505],y[505],target[505],left[505],right[505],top[505],raw[505];
 double rho,kappa,offset,loss,charge;
 double bend=atof(envs("BEND","3.9")),prior=atof(envs("VOL",".65")),scale=atof(envs("FAIR","1.3"));
 int cycles=atoi(envs("PASSES","6"));
 double merit(int i,double z)const{return z*(y[i]-.5*kappa*x[i]*z);}
 void setup(){
  double a=accumulate(O.begin(),O.end(),0.),b=accumulate(PIN.begin(),PIN.end(),0.);
  rho=a*b*INV_B;kappa=max(1.e-12,rho*bend);
  offset=-L0*b*INV_B-.5*rho;double sum=1.;
  int ids[505];arcs.clear();
  for(int i=0;i<N;i++){
   double p=a?O[i]/a:1./N,q=b?PIN[i]/b:1./N;
   x[i]=.5*(p+q);mid[i]=.5*x[i];sum-=x[i]*x[i]*x[i];
   y[i]=raw[i]=rho*(p-q);
   offset+=(.5*p*q*rho-POUT[i]*O[i]*INV_B);ids[i]=i;
  }
  offset+=kappa*sum/24;
  sort(ids,ids+N,[&](int i,int j){return x[i]<x[j];});
  for(int i=0;i<N;i++){
   double l=-.5+mid[i],r=.5-mid[i];int p=lo[i],q=N-1-hi[i],m=0;
   int available[505];
   for(int k=0;k<N;k++){
    int j=ids[k];if(i==j)continue;
    if(isAnc(i,j)||hi[j]<=lo[i])l+=x[j],--p;
    else if(isAnc(j,i)||hi[i]<=lo[j])r-=x[j],--q;
    else available[m++]=j;
   }
   for(int k=0;k<min(p,m);k++)l+=x[available[k]];
   for(int k=0;k<min(q,m);k++)r-=x[available[k]];
   left[i]=l-1.e-12;right[i]=r+1.e-12;
  }
  for(int v:topo)for(int u:pred[v]){
   left[v]=max(left[v],left[u]+mid[u]+mid[v]);
   arcs.push_back({u,v,kappa*x[u]*x[v]/max(x[u]+x[v],1.e-15),0.});
  }
  for(int k=int(topo.size())-1;k>=0;k--){
   int v=topo[k];for(int u:pred[v])right[u]=min(right[u],right[v]-mid[u]-mid[v]);
  }
  for(int i=0;i<N;i++)if(left[i]>right[i])left[i]=-.5,right[i]=.5;
  auto center=[&](int i){return clamp(y[i]/max(kappa*x[i],1.e-20),left[i],right[i]);};
  // Multiplier times the slack z_b-z_a-mid[a]-mid[b] majorizes profit.
  loss=0.;
  for(int pass=0;pass<cycles;pass++)for(auto&e:arcs){
   auto [a,b,rate,mu]=e;double d=mid[a]+mid[b];
   double change=max(-mu,1.12*rate*(center(a)+d-center(b)));
   y[a]-=change;y[b]+=change;e.mu+=change;loss+=d*change;
  }
  for(int i=0;i<N;i++){
   target[i]=center(i);top[i]=merit(i,target[i]);
  }
  charge=offset-loss+accumulate(top,top+N,0.);
 }
 double deficit(int i,int j)const{
  if(i==N)return .5*(top[j]-merit(j,-.5+mid[j]));
  if(j==N)return .5*(top[i]-merit(i,.5-mid[i]));
  double a=max(left[i]+mid[i],left[j]-mid[j]),b=min(right[i]+mid[i],right[j]-mid[j]);
  if(b<a-1.e-10)return 1.e4;
  double k=(y[i]+y[j])/max(kappa,1.e-14)+x[i]*mid[i]-x[j]*mid[j];
  k=max(a,min(b,k/max(x[i]+x[j],1.e-15)));
  return .5*(top[i]+top[j]-merit(i,k-mid[i])-merit(j,k+mid[j]));
 }
 void adjust(){
  setup();
  for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(i!=j&&tax[i][j]<1.e3)
   tax[i][j]=max(0.,tax[i][j]*(1.-prior)+scale*prior*deficit(i,j)/toll);
 }
} volume;
