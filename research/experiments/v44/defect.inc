// The positional and transition relaxations distribute the whole difference
// between the linear upper bound and a legal route over its N+1 boundaries.
// Include one half of each endpoint's excess incident bill at the join.
// Every term is nonnegative (up to floating point) on legal routes.
 double slope;
 void prepare(const State&s) {
  slope=s.invQG;
  positions();
  arcs(slope,.5);
 }
 double endpoint(const State&s,int k)const{
  if(k<0||k>=N)return 0;
  int u=s.p[k];
  double sum=(s.PO[k]*PIN[u]+(s.PP[N]-s.PP[k+1])*O[u])*(.5*INV_B)-a[u]-b[k];
  return sum*.5;
 }
 double regret(const State&s,int k)const{
  int u=k?s.p[k-1]:N,v=k<N?s.p[k]:N;
  double w=u==N||v==N?0:-slope*sv(u,v)+.002*rv(u,v);
  return w-mu[u]-nu[v]+endpoint(s,k-1)+endpoint(s,k);
 }
 double memory[505]={},floor0[505]={};
 int periods=0,local[505],nl=0;
 void observe(const State&s,double unit){
  pair<double,int>q[505];
  nl=0;
  for(int k=1;k<N;k++){
   int u=s.p[k-1];
   double z=regret(s,k)/unit;
   if(!periods)memory[u]=floor0[u]=z;
   double d=min(1.65,max(-.2,z));
   double h=(z-memory[u]);
   q[nl++]={-(LEVEL*d+BURST*h+TAIL*(z-floor0[u])),u};
   floor0[u]=min(z,floor0[u]+.022);
   memory[u]+=.14*h;
  }
  periods++;
  nl=max(1,nl/CHOOSE);
  nth_element(q,q+nl-1,q+N-1);
  for(int i=0;i<nl;i++)local[i]=q[i].second;
 }
