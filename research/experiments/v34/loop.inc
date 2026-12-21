// A node is a possible interval [a,b). The edge i->j puts i in j's place.
// Strict separation leaves an untouched job between successive intervals.
static int kDepth=6,keepA=6,maxLen=5,wiggle=3;
static double cutOff=.23;
static double bestLoop,scaleLoop;
static long long searched,checked,reconstructed,improved;
static int histLoop[16];
struct Slot{
 int a,b,l,h,p,q,head,tail;
 ll o,w;
 double value;
};
static bool exchange(State&s,double end){
 const double price=1./max(1.,Qsum+s.G),unit=.001+38*price;
 scaleLoop=unit;
 auto val=[&](int i,int j){return sv(i,j)*price-.002*rv(i,j);};
 vector<Slot> a;
 int before[510],after[510];
 for(int i=0;i<N;i++){
  int x=s.p[i];before[i]=0;after[i]=N;
  for(int v:pred[x])before[i]=max(before[i],s.pos[v]+1);
  for(int v:succ[x])after[i]=min(after[i],s.pos[v]);
 }
 for(int i=0;i<=N;i++){
  int l=0,h=N,p=s.at(i-1),q=s.at(i);
  a.push_back({i,i,0,N,p,q,-1,-1,0,0,val(p,q)});
  for(int j=i;j<min(N,i+maxLen);j++){
   int v=s.p[j];
   l=max(l,lo[v]-(j-i));h=min(h,hi[v]-(j-i));
   if(before[j]<=i)l=max(l,before[j]);
   int bound=h;
   for(int k=i;k<=j;k++)if(after[k]>j)bound=min(bound,after[k]);
   a.push_back({i,j+1,l,bound,p,s.at(j+1),q,v,s.PO[j+1]-s.PO[i],s.PP[j+1]-s.PP[i],val(p,q)+val(v,s.at(j+1))});
  }
 }
 int n=a.size();
 auto arc=[&](const Slot&x,const Slot&y){
  double e=(x.head<0?val(y.p,y.q):val(y.p,x.head)+val(x.tail,y.q))-x.value;
  ll cost=x.w*(s.PO[y.a]-s.PO[x.a])-x.o*(s.PP[y.a]-s.PP[x.a]);
  return e-cost*INV_B;
 };
 struct Arc{double f;int to;};
 vector<array<Arc,16>> adj(n);vector<int> num(n);
 vector<int> active;int state[16];vector<int> answer;
 bestLoop=0;
 auto lower=[&](int p){return max(0,p)*(maxLen+1);};
 for(int i=0;i<n;i++){
  if(!(i&63)&&elapsed()>=end)return false;
  auto&x=a[i];auto&r=adj[i];int m=0;
  int stop=min(n,lower(x.h+wiggle+1));
  for(int j=min(n,lower(x.l-wiggle));j<stop;j++){
   auto&y=a[j];
   if(!(x.b<y.a||y.b<x.a)||(x.head<0&&y.head<0))continue;
   double f=arc(x,y);
   if(f<-cutOff*unit||(m==keepA&&r[m-1].f>=f))continue;
   int k=m<keepA?m++:m-1;
   while(k&&r[k-1].f<f)r[k]=r[k-1],k--;
   r[k]={f,j};
  }
  num[i]=m;
  if(m&&r[0].f>0.)active.push_back(i);
 }
 sort(active.begin(),active.end(),[&](int p,int q){return adj[p][0].f>adj[q][0].f;});
 auto check=[&](int k,double f){
  ++checked;
  // Prefix displacement terms neglected by the linearized arc prices.
  int sorted[16];for(int i=0;i<k;i++){
   int j=i;while(j&&state[sorted[j-1]]>state[i])sorted[j]=sorted[j-1],j--;
   sorted[j]=i;
  }
  ll left=0,d=0;int shift=0;
  for(int i=0;i<k;i++){
   int z=sorted[i];const Slot&x=a[state[z?z-1:k-1]],&y=a[state[z]];
   if(x.head>=0&&(y.a+shift<x.l||y.a+shift>x.h))return;
   d+=left*(x.w-y.w)-(x.o-y.o)*y.w;
   left+=x.o-y.o;shift+=x.b-x.a-y.b+y.a;
  }
  if(f-d*INV_B<=bestLoop+1e-12)return;
  ++reconstructed;
  vector<int> out;out.reserve(N);
  int pos=0;
  for(int i=0;i<k;i++){
   int z=sorted[i];const auto &x=a[state[z?z-1:k-1]],&y=a[state[z]];
   out.insert(out.end(),s.p.begin()+pos,s.p.begin()+y.a);
   out.insert(out.end(),s.p.begin()+x.a,s.p.begin()+x.b);
   pos=y.b;
  }
  out.insert(out.end(),s.p.begin()+pos,s.p.end());
  if(!validOrder(out)||fullCost(out)>B)return;
  double v=scoreF(out)-s.F();
  if(v>bestLoop+1e-12){bestLoop=v;answer=move(out);histLoop[k]++;}
 };
 int calls=0;
 auto search=[&](auto&&self,int k,double f)->void{
  if(!(++calls&2047)&&elapsed()>=end)calls=-10000000;
  if(calls<0)return;
  ++searched;
  int i=state[k-1];
  if(k>=3&&(kDepth>=k)){
   double net=f+arc(a[i],a[state[0]]);
   if(net>-.03*unit)check(k,net);
  }
  if(k>=kDepth)return;
  for(int t=0;t<num[i];t++){
   int j=adj[i][t].to;double score=f+adj[i][t].f;
   if(score<0)break;
   bool ok=true;
   for(int h=0;h<k;h++)if(a[j].a<=a[state[h]].b&&a[j].b>=a[state[h]].a){ok=false;break;}
   if(ok){state[k]=j;self(self,k+1,score);}
  }
 };
 for(int u:active){state[0]=u;search(search,1,0);if(calls<0)break;}
 if(answer.empty())return false;
 s.init(answer);offerBest(s);improved++;return true;
}
