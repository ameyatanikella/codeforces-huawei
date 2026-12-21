// How much of the potential cost saving would we lose if two neighbors
// had to stay together? For each single or pair, use a small grid of
// destination ranks consistent with its current predecessors/successors.
// Exact change of the token bill, excluding window costs of displaced jobs:
// (outputs crossed)*input price - (input prices crossed)*output length.
// This only orders proposals. All actual moves are checked from scratch.
struct Expense{
 int mode=0;
 double ratio=0,unit=0,phase=0;
 ll checks=0,count=0;
 double mass=0,dispute=0;
 void init(){mode=atoi(envs("MODE","0"));}
 void show(long it,long ac){
  fprintf(stderr,"expense %d %ld %ld %lld %lld %.6f %.6f\n",mode,it,ac,checks,count,mass,dispute);
 }
 double estimate(const State&s,int a,int n) {
  int low=0,high=N-n;
  for(int k=a;k<a+n;k++){
   int u=s.p[k];
   low=max(low,lo[u]+a-k);
   high=min(high,hi[u]+a-k);
   for(int v:pred[u])if(s.pos[v]<a)low=max(low,s.pos[v]+1);
   for(int v:succ[u])if(s.pos[v]>=a+n)high=min(high,s.pos[v]-n);
  }
  if(low>high)return 0;
  int steps=mode&1?4:mode&2?20:9;
  ll O0=s.PO[a+n]-s.PO[a],P0=s.PP[a+n]-s.PP[a],best=0;
  int arg=a;
  for(int j=0;j<=steps;j++){
   int x=low+(high-low)*j/steps,k=x+(x>a?n:0);
   ll z=(s.PP[k]-s.PP[a])*O0-(s.PO[k]-s.PO[a])*P0;
   if(z>best)best=z,arg=x;
  }
  if((mode&65536)&&best>0&&((++count&63)==1)){
   vector<int> p=s.p;
   auto b=p.begin();
   if(arg<a)rotate(b+arg,b+a,b+a+n);
   else rotate(b+a,b+a+n,b+arg+n);
   if(s.cost-fullCost(p)!=best)abort();
   State t;t.init(p);
   for(int j=0;j<N;j++){
    for(int v:succ[j])if(t.pos[j]>=t.pos[v])abort();
    if(t.pos[j]>=arg&&t.pos[j]<arg+n&&(t.pos[j]<lo[j]||t.pos[j]>hi[j]))abort();
   }
   ++checks;
  }
  return double(best)*INV_B;
 }
 double penalty[505]{};
 void recalc(const State&s,double t){
  phase=t;
  if(mode&262144)return;
  unit=.001+38*min(.01,s.invQG);
  double single[505],sum=0,dis=0;
  for(int i=0;i<N;i++)single[i]=estimate(s,i,1);
  for(int i=0;i+1<N;i++){
   double separate=single[i]+single[i+1],joint=separate>0?estimate(s,i,2):0;
   double loss=max(0.,separate-joint);
   if(mode&4)loss=separate;
   if(mode&8)loss=single[i];
   if(mode&16)loss=single[i+1];
   if(mode&32)loss=joint;
   if(mode&64)loss=max(0.,separate-.5*joint);
   penalty[s.p[i]]=min(loss,unit*(mode&128?3.5:1.25));
   sum+=separate;dis+=max(0.,separate-joint);
  }
  mass+=sum;dispute+=dis;
  double urgency=min(2.,dis/(.4*N*unit));
  ratio+=.25*(urgency-ratio);
 }
 double bias(int u)const{
  if(mode&1024)return 0.;
  double w=mode&256?.25:mode&512?1.6:.68;
  if(mode&2048)w=-w;
  if(mode&4096)w*=clamp((.72-phase)*5.,0.,1.);
  return w*penalty[u];
 }
} expense;
