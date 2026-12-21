// An entering candidate depends on the existing successor of its tail.
// Recompute its displacement and its least expensive movable end using
// the same two signed prefix differences in either direction.
static int harbor,ballast,marker;
static void ports(const State&s,int v){
 int j=s.pos[v];
 int *row=invQ[v];
 int n=nr[v];
 double keys[12];
 double k=1./scal;
 for(int t=0;t<n;t++){
  int a=row[t],i=s.pos[a]+1;
  int b=i==N?N:s.p[i];
  ll o=s.PO[j]-s.PO[i],p=s.PP[j]-s.PP[i];
  double du=(o*PIN[a]-p*O[a])*(k*INV_B);
  double dv=(p*O[v]-o*PIN[v])*(k*INV_B);
  int lu=WindowPenalty::distance(a,j-(i<j));
  int lv=WindowPenalty::distance(v,i-(i>j));
  auto merit=[&](int x,int y){
   unsigned e=junction[x][y];
   return ((e&524287)*.001*s.invQG-(e>>19)*.000002-res[x]-bid[y])*k;
  };
  double score=merit(a,v);
  double paid=b==N?0.:merit(a,b);
  double m1=clamp(.65*du,-.55,1.75)+min(1.,.14*lu);
  double m2=clamp(.65*dv,-.55,1.75)+min(1.,.14*lv);
  double loss=.05*tax[a][v]*k+.52*paid+.67*min(m1,m2)+.35*abs(i-j)/N;
  if(harbor&1)loss+=.13*max(m1,m2)+.16*trust[a]/16.;
  if(harbor&2)loss*=.48;
  double mark=score-loss-(i==j?3.:0.);
  int z=t;
  while(z&&keys[z-1]<mark){
   row[z]=row[z-1];
   keys[z]=keys[z-1];--z;
  }
  row[z]=a;keys[z]=mark;
 }
}
