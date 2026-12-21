// Maximize expected link value plus row entropy in a continuous assignment.
// A depot accounts for the first and final job. Zero entries remain zero.
// Potentials guide search only. No fractional assignment determines an answer.
struct Matching {
 double scale=atof(envs("FACTORQ",".089")),bias=atof(envs("COMMON",".6"));
 int repeat=atoi(envs("STEPSQ","8")),rule=atoi(envs("VARYQ","0"));
 double v[505],u[505],c[505],r[505],mass[505][505],temperature;
 double affinity(int i,int j)const{
  double w=min(hi[i],hi[j]-1)-max(lo[i],lo[j]-1)+1;
  return w>0?log(w/sqrt(double(hi[i]-lo[i]+1)*(hi[j]-lo[j]+1))):-60.;
 }
 void calc(double slope){
  int h=N;
  temperature=scale*(.001+38*min(.01,slope));
  if(rule){
   double sum=0,sz=0;
   for(int i=0;i<N;i++){
    double a[505];int n=0;
    for(int j=0;j<N;j++)if(weight[i][j]>-1e5)a[n++]=weight[i][j]-bid[j];
    if(n>=10){
     nth_element(a,a+9,a+n,greater<double>());
     sum+=min(4.,(*max_element(a,a+9)-a[9])/temperature);sz++;
    }
   }
   if(sz)temperature*=clamp(sum/(2.2*sz),.48,1.65);
  }
  for(int i=0;i<=h;i++){
   c[i]=1;
   double z=-1e80;
   for(int j=0;j<=h;j++){
    double x=-1e80;
    if(i==h){if(j<h&&!lo[j])x=-bid[j];}
    else if(j==h){if(hi[i]==N-1)x=0;}
    else if(weight[i][j]>-1e5)
     x=weight[i][j]-bid[j]+(bias==0?0:bias*temperature*affinity(i,j));
    mass[i][j]=x;z=max(z,x);
   }
   u[i]=z;
   for(int j=0;j<=h;j++)mass[i][j]=mass[i][j]<-1e70?0.:exp(max(-50.,(mass[i][j]-z)/temperature));
  }
  for(int k=0;k<repeat;k++){
   fill_n(v,h+1,0.);
   for(int i=0;i<=h;i++){
    double x=0;
    for(int j=0;j<=h;j++)x+=mass[i][j]*c[j];
    r[i]=1./max(1.e-60,x);
    for(int j=0;j<=h;j++)v[j]+=mass[i][j]*r[i];
   }
   for(int j=0;j<=h;j++)c[j]=1./max(1.e-60,v[j]);
  }
  double du=0,dv=0;
  for(int i=0;i<N;i++){
   u[i]=u[i]-temperature*log(r[i]);
   v[i]=bid[i]-temperature*log(c[i]);
   du+=u[i]-res[i];dv+=v[i]-bid[i];
  }
  for(int i=0;i<N;i++)u[i]-=du/N,v[i]-=dv/N;
 }
} matching;
