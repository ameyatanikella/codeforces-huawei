// Optimize a collection of disjoint adjacent-block exchanges. The partition
// is also unknown. A state at slot b remembers only the new tail of its
// most recent exchange, since the set and all its output tokens are fixed.
struct Intervals{
 static constexpr int W=32,Q=1000000;
 struct Cell{double value;short start,back;};
 Cell end[505][W+1];
 int charge[2*W+1][505],out[505],runs=0,connected=0;
 double chosen=0;
 int width=atoi(envs("WIDTH","15")),span=atoi(envs("SPAN","70")),every=atoi(envs("EVERY","32768"));
 double enter=atof(envs("BEGIN",".28")),until=atof(envs("FINISH",".95")),amp=atof(envs("HEAT",".32"));
 long long calls=0,moves=0,triple=0,doublets=0,solos=0,legal=0,hits=0;
 double solve(const State&s,const WindowPenalty&w,int l,int h,int window,double price,double pressure,double jitter,unsigned seed){
  int m=min(window,h-l);
  if(h<=l||m<1||m>W)return -1.e50;
  int ext[507],*p=ext+1;
  for(int j=l-1;j<=h;j++)p[j]=j>=0&&j<N?s.p[j]:N;
  auto value=[&](int a,int b){
   uint32_t x=junction[a][b];
   return (x&524287)*(.001*s.invQG)-(x>>19)*.000002+jitter*shock[((seed^unsigned(509*a+b))*2654435769u)>>16];
  };
  // A prefix sum for each possible shift. A single forbidden placement
  // dominates the maximum total payable displacement on 500 jobs.
  if(!w.freeAll)for(int d=1-m;d<m;d++){
   int *f=charge[W+d];f[l]=0;
   for(int k=l;k<h;k++){
    int x=WindowPenalty::distance(p[k],k+d);
    f[k+1]=f[k]+(x>8?Q:x*w.multiplier[p[k]]);
   }
  }
  for(int j=l;j<=h;j++)for(int k=0;k<m;k++)end[j][k].value=-1.e80;
  end[l][0]={0,-1,-1};
  for(int a=l;a<h;a++){
   int size=min(a-l+1,m),last=min(h,a+m);
   double before=value(p[a-1],p[a]);
   for(int i=a;i<last;i++){
    double best=-1.e70;int back=-1;
    for(int r=0;r<size;++r)if(end[a][r].value>-1.e60){
     double q=end[a][r].value+value(p[a-r-1],p[i]);
     if(q>best)best=q,back=r;
    }
    best-=before;
    if(i==a){end[a+1][0]={best,(short)a,(short)back};continue;}
    ll ao=s.PO[i]-s.PO[a],ap=s.PP[i]-s.PP[a];
    best-=value(p[i-1],p[i]);
    int prev=w.total?w.prefix[a]:0;
    for(int b=i+1;b<=last;++b){
     int z=p[b-1],maxPos=a-1;
     for(int v:pred[z])if(s.pos[v]<i)maxPos=max(maxPos,s.pos[v]);
     if(maxPos>=a)break;
     int delta=0,r=b-i;
     if(!w.freeAll){
      auto f=charge[W+r],g=charge[W+a-i];
      int x=f[i]-f[a]+g[b]-g[i];
      if(x>=Q)continue;
      delta=x-(w.total?w.prefix[b]-prev:0);
     }
     ll bill=(s.PO[b]-s.PO[i])*ap-(s.PP[b]-s.PP[i])*ao;
     double v=best+value(z,p[a])-price*bill*INV_B-pressure*delta;
     auto &d=end[b][r];
     if(v>d.value)d={v,(short)a,(short)back};
    }
   }
  }
  double ans=-1.e70;int id=0;
  for(int r=0;r<m;r++){
   double v=end[h][r].value+value(p[h-r-1],p[h])-value(p[h-1],p[h]);
   if(v>ans)ans=v,id=r;
  }
  int run=0;runs=connected=0;
  for(int b=h;b>l;){
   auto q=end[b][id];int a=q.start;
   if(!id)run=0;else ++runs,connected=max(connected,++run);
   for(int j=a;j<b;j++)out[j]=p[j<a+id?b-id+j-a:j-id];
   id=q.back;b=a;
  }
  return chosen=ans;
 }
 // Score the selected path once with the actual budget and pressure.
 bool apply(State&s,WindowPenalty&w,int l,int h,double coin,double price,double pressure){
  if(!runs)return false;
  Move m;m.a=l;m.c=h-1;int diff=-w.before(m);
  int old=l?s.p[l-1]:N,cur=old;ll vol=s.PO[l];
  for(int j=l;j<=h;j++){
   int y=j<N?s.p[j]:N,x=j<h?out[j]:y;
   unsigned z=junction[cur][x],t=junction[old][y];
   m.dGi+=int(z&524287)-int(t&524287);m.dEi+=int(z>>19)-int(t>>19);
   if(j==h)break;
   m.dC+=(vol-s.PO[j])*PIN[x]+s.PO[j]*(PIN[x]-PIN[y]);vol+=O[x];
   diff+=w.multiplier[x]*WindowPenalty::distance(x,j);
   old=y;cur=x;
  }
  if(deltaF(s,m,1,price)+coin<=pressure*diff)return false;
  copy(out+l,out+h,s.p.begin()+l);s.rebuild(l,h-1);s.cost+=m.dC;
  s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();w.update(s,m,diff);
  return true;
 }
 bool drive(State&s,WindowPenalty&w,RNG&r,double price,double pressure,double invT){
  int m=min(N,span),l=r.range(N-m+1);
  if(BADN&&r.range(4))l=clamp(s.pos[BADA[r.range(BADN)]]-r.range(m),0,N-m);
  ++calls;
  solve(s,w,l,l+m,width,price,pressure,amp/invT,r.next());
  if(!apply(s,w,l,l+m,coins[r.next()&4095]/invT,price,pressure))return false;
  ++moves;
  if(connected>=3)++triple;else if(connected==2)++doublets;else ++solos;
  double previous=BEST_F;
  if(!w.total)++legal,offerBest(s);
  hits+=BEST_F>previous;
  return true;
 }
};
