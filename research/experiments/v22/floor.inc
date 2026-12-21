// Smooth the loss of a weak link by giving the corresponding path ends a temporary outside option.
static uint32_t altScore[505][505];
static void relaxArcs(const State&s,double rank,double lambda,double scale){
 double r[505]={},c[505]={};
 for(int a=0;a<2*N;++a){
  double val[505];int n=0;
  for(int b=0;b<N;b++){
   int x=a<N?a:b,y=a<N?b:a-N;
   if(canBeAdj(x,y))val[n++]=sv(x,y)*s.invQG-.002*rv(x,y);
  }
  int k=min(n-1,int(rank*n));
  if(n)nth_element(val,val+k,val+n,greater<double>());
  (a<N?r[a]:c[a-N])=n?val[k]:-.005;
 }
 for(int i=0;i<N;i++)for(int j=0;j<N;j++){
  double v=sv(i,j)*s.invQG-.002*rv(i,j);
  double f=lambda*max(0.,.5*(r[i]+c[j])-v);
  unsigned l=unsigned(clamp(v*500000+16000.,0.,32766.));
  unsigned h=unsigned(clamp(f*500000,0.,32766.));
  altScore[i][j]=l+(h<<16);
 }
}
static inline double newValue(const State&s,const Move&m,double ratio){
 int a=m.a,b=m.b,c=m.c;
 int i=a?s.p[a-1]:N,j=s.p[b-1],k=s.p[c],x=s.p[a],y=s.p[b],z=c+1==N?N:s.p[c+1];
 int t=altScore[i][y]+altScore[j][z]+altScore[k][x]-altScore[i][x]-altScore[j][y]-altScore[k][z];
 int low=int16_t(t);
 return (low+ratio*((t-low)/65536))*2e-6;
}
