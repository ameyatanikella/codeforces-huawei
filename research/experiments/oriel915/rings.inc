// A node is an occupied interval. Its outgoing arcs replace the interval
// with an entire interval from somewhere else in the route. A simple cycle
// gives a permutation of disjoint blocks. Do not charge any transient gap.
struct Rings{
 static const int LEN=12, MAX=505*LEN, K=16;
 struct Arc{int to;float gain,rank;};
 struct Cell{
  int a,b,left,first,last,right,low,high;
  ll o,p;
  double fixed,prior;
  int n;
  Arc options[K];
 } cells[MAX];
 int head[506],ids[MAX],n=0;
 int H=8,branch=6,reach=5,flex=3,degree=21,flags=0;
 int loops=0,tried=0,valid=0,gains=0,hits[12]={};
 int chosen[16];
 double inv,unit,px,slope,gate=.08;
 double best=0,stop=0;
 vector<int> result;
 const State*s;
 inline double w(int u,int v){auto h=junction[u][v];return (h&524287)*slope-(h>>19)*.000002;}
 inline double gain(const Cell&x,const Cell&y){
  ll m=(s->PO[x.a]+s->PO[x.b])*y.p-(s->PP[x.a]+s->PP[x.b])*y.o;
  return w(x.left,y.first)+w(y.last,x.right)-x.fixed-m*inv*.5+y.prior;
 }
 inline int distance(const Cell&x,const Cell&y){
  int dest=x.a<y.a?x.a:x.b-(y.b-y.a);
  return max(0,max(y.low-dest,dest-y.high));
 }
 void prepare(RNG&r){
  n=0;
  for(int i=0;i<N;i++){
   int low=0,high=N;
   head[i]=n;
   for(int j=i;j<min(N,i+H);j++){
    int u=s->p[j];
    low=max(low,lo[u]+i-j);high=min(high,hi[u]+i-j);
    Cell&z=cells[n];z.a=i;z.b=j+1;z.first=s->p[i];z.last=u;
    z.left=i?s->p[i-1]:N;z.right=j+1<N?s->p[j+1]:N;
    z.low=low;z.high=high;
    z.o=s->PO[j+1]-s->PO[i];z.p=s->PP[j+1]-s->PP[i];
    z.fixed=w(z.left,z.first)+w(z.last,z.right);
    z.prior=(s->PO[i]*z.p-s->PP[i]*z.o)*inv;
    z.n=0;ids[n]=n;n++;
   }
  }
  head[N]=n;
  for(int i=1;i<n;i++)swap(ids[i],ids[r.range(i+1)]);
 }
 void extend(Cell&x,RNG&r){
  auto add=[&](int id){
   Cell &y=cells[id];
   if(!(x.b<y.a||y.b<x.a))return;
   int h=distance(x,y);if(h>flex)return;
   double g=gain(x,y);
   double pot=(x.fixed-y.fixed)*.50;
   double f=g+pot;
   if(flags&1)f-=.45*(res[y.last]+bid[y.first]-res[x.last]-bid[x.first]);
   f-=unit*(h*.06+.009*abs(x.b-x.a-y.b+y.a));
   if(flags&2)f+=unit*.03*shock[r.next()&65535];
   if((x.n==branch&&f<=x.options[branch-1].rank)||f<-gate*unit)return;
   for(int q=0;q<x.n;q++)if(x.options[q].to==id)return;
   int j=min(x.n,branch-1);while(j&&x.options[j-1].rank<f)x.options[j]=x.options[j-1],j--;
   x.options[j]={id,(float)g,(float)f};x.n=min(branch,x.n+1);
  };
  if(x.left<N){
   int u=x.left;
   for(int z=0;z<min(degree,PREFN[u]);++z){
    int i=s->pos[PREF[u*24+z]&65535];
    for(int id=head[i];id<head[i+1];id++)add(id);
   }
  }
  if(x.right<N){
   int v=x.right;
   for(int z=0;z<min(degree,nr[v]);++z){
    int j=s->pos[invQ[v][z]]+1;
    for(int i=j-1;i>=max(0,j-H);--i)add(head[i]+j-i-1);
   }
  }
  if(flags&4)for(int i=max(0,x.a-10);i<min(N,x.b+10);i++)for(int id=head[i];id<head[i+1];id++)add(id);
 }
 bool close(int t,double g){
  ++tried;
  int ids0[16];
  for(int i=0;i<t;i++){
   int j=i;while(j&&chosen[ids0[j-1]]>chosen[i])ids0[j]=ids0[j-1],j--;
   ids0[j]=i;
  }
  int shift=0;
  ll dO=0,dc=0;
  for(int j=0;j<t;j++){
   int k=ids0[j];const auto &x=cells[chosen[k]],&y=cells[chosen[k+1==t?0:k+1]];
   int a=x.a+shift;if(a<y.low||a>y.high)return false;
   shift+=y.b-y.a-x.b+x.a;
   ll deltaO=y.o-x.o,deltaP=y.p-x.p;
   dc+=deltaP*(s->PO[x.a]+dO)-deltaO*s->PP[x.b];
   dO+=deltaO;
  }
  if(s->cost+dc>B)return false;
  double f=-dc*INV_B;
  for(int j=0;j<t;j++){
   const auto &x=cells[chosen[j]],&y=cells[chosen[j+1==t?0:j+1]];
   f+=w(x.left,y.first)+w(y.last,x.right)-x.fixed;
  }
  if(f<=best+1e-13)return false;
  int i=0;a0.clear();
  for(int j=0;j<t;j++){
   int k=ids0[j];const auto &x=cells[chosen[k]],&y=cells[chosen[k+1==t?0:k+1]];
   a0.insert(a0.end(),s->p.begin()+i,s->p.begin()+x.a);
   a0.insert(a0.end(),s->p.begin()+y.a,s->p.begin()+y.b);i=x.b;
  }
  a0.insert(a0.end(),s->p.begin()+i,s->p.end());
  if(!validOrder(a0))return false;
  valid++;
  if(fullCost(a0)!=s->cost+dc)abort();
  double val=scoreF(a0)-s->F();
  if(val>best+1.e-13){best=val;result=a0;hits[t]++;return true;}
  return false;
 }
 vector<int> a0;
 void visit(int t,double g,double q){
  int u=chosen[t-1];auto&x=cells[u],&a=cells[chosen[0]];
  for(int j=0;j<x.n;j++){
   auto e=x.options[j];int id=e.to;
   auto&y=cells[id];
   double r=q+e.rank;if(r<-gate*unit)break;
   bool ok=true;
   for(int k=0;k<t-1;k++){
    const auto&z=cells[chosen[k]];
    if(y.b>=z.a&&z.b>=y.a){ok=false;break;}
   }
   if(!ok)continue;
   chosen[t]=id;
   double total=g+e.gain;
   if(distance(y,a)<=flex&&total+gain(y,a)>best-(t==1?1.e-9:.09*unit))close(t+1,total);
   if(t+1<reach)visit(t+1,total,r);
  }
 }
 bool scan(State&cur,RNG&r,double end){
  loops++;stop=end;s=&cur;slope=s->invQG*.001;unit=.001+38*min(.01,s->invQG);inv=INV_B;best=0.;
  prepare(r);
  for(int i=0;i<n;i++)extend(cells[i],r);
  for(int i=0;i<n;i++){
   if((i&63)==0&&elapsed()>stop)break;
   chosen[0]=ids[i];visit(1,0.,0.);
  }
  if(best>0){cur.init(result);offerBest(cur);gains++;return true;}
  return false;
 }
} rings;
