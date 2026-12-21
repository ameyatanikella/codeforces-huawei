// Entropic assignment prices. Every vertex supplies and consumes one
// unit. The additional vertex supplies the first and absorbs the last.
struct Transport{
 int mode=0;
 double matrix[505][505],from[505],to[505],x[505],y[505],u[505],v[505];
 int left[505],right[505],pivot[505];
 double unit,price;
 void prepare(const State&s,double cst){
  unit=.001+38*min(.01,s.invQG);price=cst*INV_B;
  for(int a=0;a<N;a++){
   int l=lo[a],h=hi[a];
   if(!(mode&128)){
    for(int b:pred[a])l=max(l,s.pos[b]+1);
    for(int b:succ[a])h=min(h,s.pos[b]-1);
   }
   left[a]=l;right[a]=h;
   int best=s.pos[a];
   double mn=1.e100;
   for(int k=0;k<N;k++){
    double q=((s.PO[k]-s.PO[s.pos[a]])*PIN[a]-(s.PP[k]-s.PP[s.pos[a]])*O[a])*price;
    q+=unit*.09*max({0,l-k,k-h});
    if(q<mn)mn=q,best=k;
   }
   pivot[a]=best;
  }
 }
 double bill(const State&s,int a,int k){
  int j=s.pos[a];
  double fee=((s.PO[k]-s.PO[j])*PIN[a]-(s.PP[k]-s.PP[j])*O[a])*price;
  int pos=k-(k>j);
  return clamp(fee,-.55*unit,1.6*unit)+unit*(.10*min(7,max({0,left[a]-pos,pos-right[a]}))+.18*abs(pos-j)/N);
 }
 void solve(const State&s,double cst){
  prepare(s,cst);
  double temp=unit*(mode&1?.045:mode&2?.175:.09);
  double mix=mode&4?.45:mode&8?1.:.79;
  double qmax=0.;
  for(int i=0;i<N;i++){
   x[i]=res[i];y[i]=bid[i];qmax+=x[i]+y[i];
  }
  double avg=qmax/N;
  x[N]=y[N]=-.5*avg;
  for(int a=0;a<=N;a++){
   for(int b=0;b<=N;b++){
    double w;
    if(a==N||b==N){
     if(a==b||(a==N?lo[b]!=0:hi[a]!=N-1))w=-100;
     else w=0.;
    }else{
     w=sv(a,b)*s.invQG-.002*rv(a,b);
     if(weight[a][b]<-1.e5)w=-100;
     else if(mode&16)w-=.15*tax[a][b];
     else{
      int i=s.pos[a],j=s.pos[b];
      double base=min(bill(s,a,j),bill(s,b,i+1));
      if(mode&32){
       int h=(pivot[a]+pivot[b])/2;
       double joint=bill(s,a,h)+bill(s,b,h);
       base=min(base,joint);
      }
      if(i+1==j)base=mode&64?.09*unit:.0;
      w-=(mode&256?.28:mode&512?.94:.58)*base+.05*tax[a][b];
     }
    }
    matrix[a][b]=w<-10?0:exp(clamp((w-x[a]-y[b])/temp,-28.,28.));
   }
   u[a]=v[a]=1.;
  }
  int passes=mode&1024?14:6;
  for(int t=0;t<passes;t++){
   fill_n(to,N+1,0.);
   for(int a=0;a<=N;a++){
    double val=0;
    for(int b=0;b<=N;b++)val+=matrix[a][b]*v[b];
    double z=u[a]=clamp(1./max(1.e-16,val),1.e-10,1.e10);
    for(int b=0;b<=N;b++)to[b]+=matrix[a][b]*z;
   }
   for(int a=0;a<=N;a++)v[a]=clamp(1./max(1.e-16,to[a]),1.e-10,1.e10);
  }
  double cap=mode&2048?1.25:.70;
  for(int a=0;a<N;a++){
   double p=-log(u[a])*temp-(mode&4096?0:cap*temp);
   double q=-log(v[a])*temp-(mode&4096?0:cap*temp);
   res[a]+=mix*clamp(p,-.6*unit,.6*unit);
   bid[a]+=mix*clamp(q,-.6*unit,.6*unit);
  }
 }
} transport;
