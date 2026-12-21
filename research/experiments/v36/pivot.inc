// Enumerate the two boundaries of a new join at a fixed slot h.
// A B | C D  ->  B A | D C. The bill, precedences and window charges
// on opposite sides are independent. Only the new central join couples
// the two rotations. Use an upper bound for the concave quality term.
struct Pivot{
 int mode=atoi(envs("SIDES","1")),extent=atoi(envs("REACH","12")),outer=atoi(envs("BLOCKS","5"));
 int every=atoi(envs("EVERY","2048")),bias=atoi(envs("PIVOT","5"));
 double heat=atof(envs("TOSS",".35")),start=atof(envs("BEGIN",".28"));
 struct Option{ll cost;double key;int cut,gain,risk,diff;};
 struct List{
  Option a[16];int n,edge;
  void put(Option q){
   int j=n++;while(j&&a[j-1].key<q.key)a[j]=a[j-1],--j;
   a[j]=q;
  }
 };
 struct Pick{Move m;int mid=0,diff=0;double value=0,key=0;};
 long long calls=0,examined=0,combos=0,admissible=0,both=0,single=0,positive=0,more=0,paid=0;
 static double jitter(double amp,unsigned seed,int u,int v){
  return amp*shock[((seed^unsigned(u*509+v))*0x9e3779b9u)>>16];
 }
 bool choose(const State&s,const WindowPenalty&w,int h,double price,double pressure,double coin,double scatter,unsigned seed,Pick&ans){
  List left[41],right[41];int sizes[2]={};
  const double slope=s.invQG*.001;
  const bool clean=Qsum+s.G>=1.;
  const int f=s.p[h-1],t=s.p[h];
  unsigned base=junction[f][t];
  ++calls;
  for(int side=0;side<2;side++){
   int n=side?N-h:h;
   auto groups=side?right:left;
   for(int shift=0;shift<=min(n-1,extent);shift++){
    int i=side?h+shift:h-shift;
    int u=side?s.p[i]:s.p[i-1];
    if(WindowPenalty::distance(u,h-1+side)>8||(!shift&&mode==2))continue;
    auto&q=groups[sizes[side]];q.n=0;q.edge=u;
    if(!shift)q.put({0,0,h,0,0,0});
    else for(int len=1;len<=min(n-shift,outer);len++){
     int c=side?i+len:i-len;
     Move m;m.a=side?h:c;m.b=i;m.c=(side?c:h)-1;
     if(!precedenceBlock(s,m))break;
     int diff=w.delta(s,m,w.before(m),[](int){return false;});
     if(diff==w.forbidden)continue;
     int p=c?s.p[c-1]:N,d=c<N?s.p[c]:N;
     unsigned old=junction[p][d]+junction[s.p[i-1]][s.p[i]];
     unsigned fresh=side?junction[p][t]+junction[s.p[i-1]][d]:junction[p][s.p[i]]+junction[f][d];
     int g=int(fresh&524287)-int(old&524287),r=int(fresh>>19)-int(old>>19);
     ll money=(s.PO[m.c+1]-s.PO[i])*(s.PP[i]-s.PP[m.a])-
              (s.PP[m.c+1]-s.PP[i])*(s.PO[i]-s.PO[m.a]);
     q.put({money,g*slope-r*.000002-money*price*INV_B-diff*pressure,c,g,r,diff});
    }
    if(q.n)++sizes[side];
   }
  }
  for(int a=0;a<sizes[0];a++)for(int b=0;b<sizes[1];b++){
   auto&x=left[a];auto&y=right[b];int u=x.edge,v=y.edge;
   if((u==f&&v==t)||(mode==3&&u!=f&&v!=t))continue;
   ++examined;
   unsigned e=junction[u][v];
   int g=int(e&524287)-int(base&524287),r=int(e>>19)-int(base>>19);
   double center=g*slope-r*.000002+coin;
   double noise=jitter(scatter,seed,u,v);
   double cutoff=max(0.,ans.key-noise)-center-1.e-12;
   for(int i=0;i<x.n;i++){
    auto&l=x.a[i];if(clean&&l.key+y.a[0].key<cutoff)break;
    for(int j=0;j<y.n;j++){
     auto&z=y.a[j];if(clean&&l.key+z.key<cutoff)break;
     ++combos;
     Move m;m.a=l.cut;m.c=z.cut-1;m.b=s.pos[u]+1;m.j=s.pos[v];
     m.dGi=g+l.gain+z.gain;m.dEi=r+l.risk+z.risk;m.dC=l.cost+z.cost;
     int diff=l.diff+z.diff;
     double d=deltaF(s,m,1,price)-pressure*diff;
     if(d+coin<=0)continue;
     ++admissible;
     double total=d+coin+noise;
     if(total>ans.key)ans={m,h,diff,d,total},cutoff=max(0.,ans.key-noise)-center-1.e-12;
    }
   }
  }
  return ans.mid!=0;
 }
 static void apply(State&s,WindowPenalty&w,const Pick&ans){
  auto&m=ans.m;int h=ans.mid;
  auto b=s.p.begin();
  if(m.b<h)rotate(b+m.a,b+m.b,b+h);
  if(m.j>h)rotate(b+h,b+m.j,b+m.c+1);
  s.rebuild(m.a,m.c);s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
  w.update(s,m,ans.diff);
 }
 bool drive(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
  int h=1+r.range(N-1);
  if(BADN&&r.range(8)<bias)h=min(N-1,s.pos[BADA[r.range(BADN)]]+1);
  Pick a;
  unsigned seed=r.next();
  if(!choose(s,w,h,price,pressure,coins[seed&4095]/invT,heat/invT,seed,a))return false;
  if(a.m.b<h&&a.m.j>h)++both;else ++single;
  paid+=a.diff<0;positive+=a.value>0;
  double prev=BEST_F;
  apply(s,w,a);if(!w.total)offerBest(s);more+=BEST_F>prev;
  return true;
 }
};
