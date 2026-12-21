// Order the jobs of A[l..r] by their appearance in D, regardless of where D put the others.
// Prefixes in A fix every interaction with the outside. DP from the right keeps a separator.
static int splice(State&s,const State&D,double stop,int limit,double mul){
 const auto&A=s.p;
 double z[506]={},base[505]={};
 ll swept[505]={};
 int next[505],prev[505],cut[505];
 auto w=[&](int a,int b){
  uint32_t x=sr(a,b);return (x&131071)*.001*s.invQG-(x>>17)*.000002;
 };
 for(int i=0;i<N;++i)base[i+1]=base[i]+w(s.at(i-1),A[i]);
 for(int l=N-1;l>=0;--l){
  if((l&15)==0&&elapsed()>stop)return 0;
  z[l]=z[l+1];cut[l]=-1;
  int H=-1,T=-1,end=min(N,l+limit);
  double q=0;
  for(int v:D.p)if(s.pos[v]>=l&&s.pos[v]<end){
   prev[v]=T;
   if(T<0)H=v;else next[T]=v,q+=w(T,v);
   T=v;
  }
  next[T]=-1;
  ll c=0;
  int x=A[l];
  for(int k=l+1;k<end;++k){
   int u=A[k];
   if(D.pos[u]<D.pos[x])swept[k]+=O[u]*PIN[x]-O[x]*PIN[u];
   c+=swept[k];
  }
  int a=s.at(l-1);
  for(int r=end-1;r>l;--r){
   int u=A[r],b=s.at(r+1);
   double d=z[r+2]+q+w(a,H)+w(T,b)-w(u,b)-(base[r+1]-base[l])-mul*c*INV_B;
   if(d>z[l]+1e-11){
    int v=H,i=l;
    while(v>=0&&lo[v]<=i&&hi[v]>=i)v=next[v],++i;
    if(v<0)cut[l]=r,z[l]=d;
   }
   int p=prev[u],n=next[u];
   q+=w(p,n)-w(p,u)-w(u,n);
   if(p<0)H=n;else next[p]=n;
   if(n<0)T=p;else prev[n]=p;
   c-=swept[r];
  }
 }
 if(z[0]<1e-11)return 0;
 auto out=A;
 int changes=0;
 for(int l=0;l<N;++l)if(cut[l]>=0){
  int r=cut[l],k=l;
  for(int v:D.p)if(s.pos[v]>=l&&s.pos[v]<=r)out[k++]=v;
  l=r+1;changes++;
 }
 double old=s.F();considerRoute(s,out);return s.F()>old?changes:0;
}
