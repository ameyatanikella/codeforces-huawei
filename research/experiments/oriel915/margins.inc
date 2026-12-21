// Estimate the opportunity cost of taking an endpoint. A buyer uses
// the best competing link when pricing a possible match. Keep the top
// two bids so each edge can exclude its own message.
struct Markets {
 int mode=0,depth=6;
 double blend=.62,mix=.52,fee=.42,geo=.20,rate=.55,heat=.065;
 struct Pair{
  double one,two;
  int arg;
  inline double quote(int j)const{return arg==j?two:one;}
  inline void offer(double z,int j){
   if(z<=two)return;
   if(z>one)two=one,one=z,arg=j;
   else two=z;
  }
  inline void close(double fallback){
   if(one<-100){one=two=fallback;arg=-1;}
   if(two<-100){two=fallback;arg=-1;}
  }
 };
 Pair seller[505],buyer[505];
 double grid[505][505];
 double slack[505],taxIn[505];
 inline void init(const State&s){
  if(!mode)return;
  double inv=s.invQG,unit=.001+38*min(.01,inv);
  int left[505],right[505];
  for(int i=0;i<N;i++){
   int l=lo[i],r=hi[i];
   for(int j:pred[i])l=max(l,s.pos[j]+1);
   for(int j:succ[i])r=min(r,s.pos[j]-1);
   left[i]=l;right[i]=r;
   seller[i]={res[i],res[i],-1};buyer[i]={bid[i],bid[i],-1};
  }
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   if(weight[i][j]<-100.){grid[i][j]=-1.e9;continue;}
   double x=weight[i][j];
   if(mode&2){
    int a=s.pos[i],b=s.pos[j];
    auto charge=[&](int id,int old,int k){
     double z=INV_B*((s.PO[k]-s.PO[old])*PIN[id]-(s.PP[k]-s.PP[old])*O[id]);
     int p=k-(k>old);
     return clamp(z,-.32*unit,1.2*unit)+unit*min(.96,.16*max({0,left[id]-p,p-right[id]}));
    };
    double extra=min(charge(i,a,b),charge(j,b,a+1));
    x=sv(i,j)*inv-.002*rv(i,j)-.10*tax[i][j]-fee*extra-geo*unit*abs(a+1-b)/N;
   }
   grid[i][j]=x;
   if(mode&4)weight[i][j]=x;
  }
  for(int k=0;k<depth;k++){
   Pair next[505];fill_n(next,N,Pair{-1.e6,-1.e6,-1});
   for(int i=0;i<N;i++){
    Pair row{-1.e6,-1.e6,-1};
    for(int j=0;j<N;j++){
     double q=grid[i][j];
     if(q<-100.)continue;
     if(mode&8){
      row.offer(q-buyer[j].one,j);next[j].offer(q-seller[i].one,i);
     }else{
      row.offer(q-buyer[j].quote(i),j);next[j].offer(q-seller[i].quote(j),i);
     }
    }
    row.close(res[i]);
    relax(seller[i],row,unit);
   }
   for(int j=0;j<N;j++){next[j].close(bid[j]);relax(buyer[j],next[j],unit);}
  }
  for(int i=0;i<N;i++){
   auto price=[&](double x,Pair p){
    double best=p.one-mix*(p.one-p.two);
    return x+blend*clamp(best-x,-.6*unit,.6*unit);
   };
   res[i]=price(res[i],seller[i]);bid[i]=price(bid[i],buyer[i]);
  }
 }
 void relax(Pair&old,Pair n,double unit){
  double first=n.one;
  if(mode&8)n.one-=mix*(n.one-n.two);
  if(mode&16)n.two=max(n.two,first-heat*unit);
  double t=old.quote(n.arg);
  old.one+=rate*(n.one-old.one);old.two=t+rate*(n.two-t);old.arg=n.arg;
 }
} markets;
