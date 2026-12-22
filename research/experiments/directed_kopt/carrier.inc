// One contiguous string travels outside the visible permutation. Replacing
// a different length string changes the size of the visible route. Count
// internal transitions in both pieces, and charge only the visible bill.
struct Shuttle{
 int plan=0;
 long long roots=0,expanded=0,tested=0,accepted=0,deep=0,checked=0,changed=0,network=0;
 double spent=0;
 int p[505],at[505],m,locked[505]={},epoch=0;
 ll A[505]={},H[505]={};
 struct Block{
  int v[9],n=0;
  ll o=0,h=0,c=0;
  void add(int u){v[n++]=u;c+=o*PIN[u];o+=O[u];h+=PIN[u];}
 } x;
 struct Sum{
  int g=0,e=0;
  ll bill=0;
  double gift=0;
 } t;
 int node(int a)const{return a<0||a>=m?N:p[a];}
 void index(){
  for(int i=0;i<m;i++){
   int u=p[i];at[u]=i;A[i+1]=A[i]+O[u];H[i+1]=H[i]+PIN[u];
  }
  for(int i=0;i<x.n;i++)at[x.v[i]]=-1;
 }
 Sum propose(int a,int b,const Block&y)const{
  int u=node(a-1),v=node(b);
  auto arcs=[&](const Block&r){return r.n?junction[u][r.v[0]]+junction[r.v[r.n-1]][v]:junction[u][v];};
  auto rebate=[&](const Block&r){
   auto&z=relief.rebate;
   return r.n?z[u][r.v[0]]+z[r.v[r.n-1]][v]:z[u][v];
  };
  unsigned l=arcs(x),r=arcs(y);
  return {t.g+int(l&524287)-int(r&524287),t.e+int(l>>19)-int(r>>19),
          t.bill+x.c-y.c+(x.h-y.h)*A[a]+(x.o-y.o)*(H[m]-H[b]),
          t.gift+(relief.strength?rebate(x)-rebate(y):0.)};
 }
 void replace(int a,int b,const Block&y,const Sum&v){
  memmove(p+a+x.n,p+b,(m-b)*sizeof(int));
  for(int i=0;i<x.n;i++)locked[p[a+i]=x.v[i]]=epoch;
  m+=x.n-y.n;x=y;t=v;index();
 }
 void verify(const State&s){
  if(x.n+m!=N)abort();
  vector<int>q(p,p+m);
  if(fullCost(q)!=t.bill)abort();
  q.insert(q.end(),x.v,x.v+x.n);
  ll a,b;fullGEi(q,a,b);
  if(x.n){
   unsigned c=junction[p[m-1]][x.v[0]];
   a-=c&524287;b-=c>>19;
  }
  if(a!=s.Gi+t.g||b!=s.Ei+t.e)abort();
  bool used[505]={};
  for(int i=0;i<N;i++){
   int u=q[i];if(used[u]||at[u]!=(i<m?i:-1))abort();
   used[u]=true;
   if(i<m)for(int j:pred[u])if(at[j]>=i)abort();
  }
  ++checked;
 }
 bool run(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
  ++epoch;++roots;
  int root=BADN&&r.range(2)?s.pos[BADA[r.range(BADN)]]:r.range(N);
  int span=plan&2?6:plan&4?2:4;
  m=N;x=Block{};t={0,0,s.cost,0.};
  copy_n(s.p.data(),N,p);copy_n(s.PO.data(),N+1,A);copy_n(s.PP.data(),N+1,H);
  // The cut that joins the two exposed neighbours must be promising.
  int slot=0;
  Sum score;
  Block first;
  double high=-1e12;
  for(int j=0;j<((plan&8)?1:4);j++){
   int len=1+r.range(span),a=clamp(root+1-len+r.range(len),0,N-len);
   Block y;
   for(int i=0;i<len;i++)y.add(p[a+i]);
   Sum v=propose(a,a+len,y);
   double value=.001*s.invQG*v.g-.000002*v.e+v.gift+res[p[a+len-1]]+bid[p[a]]+.3*r.uni()/invT;
   if(value>high)high=value,first=y,score=v,slot=a;
  }
  replace(slot,slot+first.n,first,score);
  double coin=coins[r.next()&4095]/invT*(plan&16?.36:1.);
  bool different=false;
  for(int depth=0;depth<(plan&32?16:8);depth++){
   if(plan&65536)verify(s);
   int low=0,high=m,f=x.v[0],l=x.v[x.n-1];
   for(int i=0;i<x.n;i++){
    int u=x.v[i];
    for(int a:pred[u])low=max(low,at[a]+1);
    for(int b:succ[u])if(at[b]>=0)high=min(high,at[b]);
   }
   if(low>high+span)return false;
   int best=-1,finish=-1,pay=0;
   double value=-1.e12,opt=0;
   Sum step,end;
   Block out;
   int reach=plan&64?10:5;
   auto attempt=[&](int anchor,int back){
    Block y;
    for(int n=0;n<=span;n++){
     int a=anchor-back*n,b=a+n;
     if(a<0||b>m)break;
     if(n){
      int u=p[back?a:b-1];if(locked[u]==epoch)break;
      if(back){
       y=Block{};
       for(int q=a;q<b;q++)y.add(p[q]);
      }else y.add(u);
     }
     if(a>high||b<low||(!depth&&!n&&(a==slot||(plan&128))))continue;
     Sum v=propose(a,b,y);
     double edge=.001*s.invQG*v.g-.000002*v.e+v.gift+coin;
     if(!n){
      ++tested;
      double gain=dlogqFast(s.G,s.invQG,.001*v.g)-.000002*v.e+v.gift+coin-(v.bill-s.cost)*INV_B*price;
      if(gain+w.total*pressure<=opt||tide.at-tide.full[tide.index(v.bill,s.Gi+v.g,s.Ei+v.e)]<=32)continue;
      int d=0;
      if(!w.freeAll){
       for(int i=0;i<N;i++){
        int u=i<a?p[i]:i<a+x.n?x.v[i-a]:p[i-x.n];
        int h=w.distance(u,i);
        if(h>8){d=w.forbidden;break;}
        d+=w.multiplier[u]*h;
       }
      }
      gain-=pressure*(d-w.total);
      if(d!=w.forbidden&&gain>opt)opt=gain,finish=a,end=v,pay=d;
      continue;
     }
     ++expanded;
     double d=0;
     if(!w.freeAll)for(int i=0;i<x.n;i++){
      int u=x.v[i],off=a+i;
      d+=w.multiplier[u]*max({0,lo[u]-off-n,off-hi[u]});
     }
     // Project putting Y either before or after X. Use the better bill
     // while estimating the value of its missing links by dual prices.
     ll bill=t.bill+x.c+A[a]*x.h+(H[m]-H[b])*x.o+min(x.o*y.h,y.o*x.h);
     double key=edge+res[y.v[n-1]]+bid[y.v[0]]-price*INV_B*(bill-s.cost)-pressure*d;
     if(key<-(plan&256?1.5:.54)*scal)continue;
     key+=(plan&512?.8:.26)*r.uni()/invT;
     if(key>value)best=a,out=y,value=key,step=v;
    }
   };
   attempt(slot,0);
   if(low<=high)attempt(low,0),attempt(high,1);
   for(int i=0;i<min(reach,PREFN[l]);i++){
    int a=at[PREF[l*24+i]&65535];if(a>=0)attempt(a,1);
   }
   for(int i=0;i<min(reach,nr[f]);i++){
    int b=at[invQ[f][i]];if(b>=0)attempt(b+1,0);
   }
   if(finish>=0){
    replace(finish,finish,Block{},end);
    if(plan&65536)verify(s);
    copy_n(p,N,s.p.data());
    s.Gi+=end.g;s.Ei+=end.e;s.cost=end.bill;s.syncGE();s.rebuild(0,N-1);
    Move h;h.c=N-1;w.update(s,h,pay-w.total);
    tide.record(s);if(!w.total)offerBest(s);
    ++accepted;network+=depth>0;changed+=different;deep=max(deep,1LL+depth);
    if(plan&65536){
     int sum=0;
     for(int i=0;i<N;i++){
      int u=p[i],d=w.distance(u,i);sum+=w.multiplier[u]*d;
      if(d>8||s.pos[u]!=i||(!w.freeAll&&w.D[i]!=w.multiplier[u]*d))abort();
     }
     if(sum!=w.total||fullCost(s.p)!=s.cost)abort();
    }
    return true;
   }
   if(best<0)return false;
   different|=x.n!=out.n;
   slot=best+x.n;
   replace(best,best+out.n,out,step);
  }
  return false;
 }
 int batch(State&s,WindowPenalty&w,RNG&r,double frac,double invT,double price,double pressure){
  if(!plan||frac<((plan&2048)?.43:.065)||frac>.958)return 0;
  int v=0;
  for(int i=0;i<((plan&1024)?6:1);i++)v+=run(s,w,r,invT,price,pressure);
  return v;
 }
} shuttle;
