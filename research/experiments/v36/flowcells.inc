// Conditional rows and columns must also agree about the location of a job.
struct Cells{
 static constexpr int R=16,M=505*R;
 struct Part{uint16_t a,b;float p;};
 struct Pair{int a,b,last;double den;};
 vector<Part> x; vector<Pair> y;
 double A[M],B0[M],F[M],G[M],amount[505][505];
 double residual,capacity,head,tail;
 int size;
 void start(int groups,double fee){
  x.clear();y.clear();
  size=(N+groups-1)/groups;int h=(N+size-1)/size;
  head=0;tail=0;
  for(int i=0;i<=N;i++){
   for(int t=0;t<h;t++){
    double w=0;
    if(i<N&&fee>0){
     ll m=1LL<<60;
     for(int k=max(lowP[i],t*size);k<min(highP[i]+1,(t+1)*size);k++)m=min(m,prof[i][k]);
     w=max(-25.,-.5*fee*m*INV_B/matching.temperature);
    }
    A[i*R+t]=B0[i*R+t]=exp(w);
   }
   for(int j=0;j<=N;j++){
    double d=matching.mass[i][j]*matching.r[i]*matching.c[j];
    if(!(d>0))continue;
    if(i==N||j==N){
     x.push_back({uint16_t(i*R+(j==N?h-1:0)),uint16_t(j*R),float(d)});
    }else{
     int a=max(lo[i],lo[j]-1),r=min(hi[i],hi[j]-1);
     double unit=d/(r-a+1);
     while(a<=r){
      int t=a/size,s=(a+1)/size,b=min(r+1,s>t?a+1:(t+1)*size-1);
      x.push_back({uint16_t(i*R+t),uint16_t(j*R+s),float(unit*(b-a))});
      a=b;
     }
    }
    y.push_back({i,j,int(x.size()),d});
   }
  }
 }
 void pass(bool final,double tension){
  int h=(N+size-1)/size;
  fill_n(F,(N+1)*R,0.);fill_n(G,(N+1)*R,0.);
  int k=0;
  for(auto v:y){
   double s=0;
   for(;k<v.last;k++){
    auto part=x[k];double m=part.p*A[part.a]*B0[part.b];s+=m;
    F[part.a]+=m;G[part.b]+=m;
   }
   if(final)amount[v.a][v.b]=log(clamp(s/v.den,1.e-7,1.e7));
  }
  residual=capacity=0;
  double count[R]={},scale[505];
  for(int i=0;i<=N;i++){
   double s=0,job=0;
   for(int t=0;t<h;t++){
    int j=i*R+t;double p=F[j],q=G[j];
    s+=sqrt(p*q);job+=.5*(p+q);
    residual+=abs(p-q);
    if(i!=N)count[t]+=.5*(p+q);
   }
   residual+=abs(job-1);
   scale[i]=1./sqrt(max(1.e-100,s));
  }
  for(int t=0;t<h;t++){
   int z=min(size,N-t*size);
   capacity+=abs(z-count[t]);count[t]=tension>0?pow(z/max(1.e-12,count[t]),tension):1.;
  }
  if(final)return;
  for(int i=0;i<=N;i++)for(int t=0;t<h;t++){
   int j=i*R+t;double r=scale[i]*(i==N?1.:count[t]);
   if(F[j]<=0||G[j]<=0){A[j]=B0[j]=0.;continue;}
   double q=sqrt(sqrt(G[j]/F[j]));
   A[j]=clamp(A[j]*q*r,1.e-30,1.e30);B0[j]=clamp(B0[j]/q*r,1.e-30,1.e30);
  }
 }
} cells;
