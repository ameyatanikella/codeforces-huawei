// Join two runs and move the pair as one job to any admissible gap,
// including a gap outside both old positions. The residual sequence
// keeps its full order, making the bill affine in two prefix sums.
struct Meeting{
 int mode=0;
 bool insert(State&s,WindowPenalty&w,RNG&r,double price,double pressure,double invT){
  int u=BADN&&r.range(4)==0?BADA[r.range(BADN)]:r.range(N);
  int v=tableQ[u][r.range(32)]&65535;
  int b=s.pos[u]+1,c=s.pos[v];
  if(b==c||u==v)return false;
  if((mode&1)&&b<c)return false;
  int l=min(b,(mode&2)?1:r.range(2)?coalBwd[u]:1+r.range(5));
  int h=min(N-c,(mode&2)?1:r.range(2)?coalFwd[v]:1+r.range(5));
  int a=b-l,d=c+h;
  if(!(b<c||d<a))return false;
  int low=0,high=N-l-h;
  auto resident=[&](int i){return i-l*(i>=b)-h*(i>=d);};
  auto part=[&](int i){return a<=i&&i<b?1:c<=i&&i<d?2:0;};
  for(int j=0;j<l+h;j++){
   int x=s.p[j<l?a+j:c+j-l];
   low=max(low,lo[x]-j-8);high=min(high,hi[x]-j+8);
   for(int y:pred[x]){
    int i=s.pos[y];if(!part(i))low=max(low,resident(i)+1);
    else if(j<l&&part(i)==2)return false;
   }
   for(int y:succ[x]){
    int i=s.pos[y];if(!part(i))high=min(high,resident(i));
   }
   if(low>high)return false;
  }
  ll X=s.PO[b]-s.PO[a],Y=s.PO[d]-s.PO[c],P=s.PP[b]-s.PP[a],Q=s.PP[d]-s.PP[c];
  ll m0=d<a?X*Q-Y*P:0;
  m0+=(s.PP[a]-Q*(d<a))*X-(s.PO[a]-Y*(d<a))*P;
  m0+=(s.PP[c]-P*(b<c))*Y-(s.PO[c]-X*(b<c))*Q;
  int i=a?s.p[a-1]:N,j=d<N?s.p[d]:N,A=s.p[a],F=b<N?s.p[b]:N,T=c?s.p[c-1]:N,Z=s.p[d-1];
  unsigned fresh=junction[i][F]+junction[T][j]+junction[u][v];
  unsigned old=junction[i][A]+junction[u][F]+junction[T][v]+junction[Z][j];
  double coin=coins[r.next()&4095]/invT;
  double best=(mode&4?-.16:0.)*scal;
  int pos=-1,tax=0;
  Move chosen;
  auto rel=[&](int i,int j){return relief.strength&&!(mode&8)?relief.rebate[i][j]:0.f;};
  double credit=rel(i,F)+rel(T,j)+rel(u,v)-rel(i,A)-rel(u,F)-rel(T,v)-rel(Z,j);
  for(int k=low;k<=min(N,high+l+h);k++){
   if((k>=a&&k<=b)||(k>=c&&k<=d))continue;
   if((mode&16)&&b<c&&k>b&&k<c)continue;
   int t=resident(k);
   if(t<low||t>high)continue;
   int p=k?s.p[k-1]:N,q=k<N?s.p[k]:N;
   unsigned sc=fresh+junction[p][A]+junction[Z][q],sub=old+junction[p][q];
   Move m;
   m.dGi=int(sc&524287)-int(sub&524287);m.dEi=int(sc>>19)-int(sub>>19);
   m.dC=m0+(s.PO[k]-X*(k>b)-Y*(k>d))*(P+Q)-(s.PP[k]-P*(k>b)-Q*(k>d))*(X+Y);
   double bonus=credit+rel(p,A)+rel(Z,q)-rel(p,q);
   double value=deltaF(s,m,1,price)+bonus+coin;
   if(value+pressure*w.total<=best||tide.avoid(s,m,value))continue;
   int charge=0;
   if(!w.freeAll){
    auto update=[&](int x,int y){
     int n=s.p[x],u=w.distance(n,y);
     if(u>8)return false;
     charge+=u*w.multiplier[n];return true;
    };
    bool ok=true;
    int left=min({a,c,k}),right=max({b,d,k});
    m.a=left;m.c=right-1;
    charge=-w.before(m);
    for(int x=left;x<right;x++){
     int y=part(x)==1?t+x-a:part(x)==2?t+l+x-c:resident(x)+(x>=k)*(l+h);
     if(!update(x,y)){ok=false;break;}
    }
    if(!ok)continue;
   }
   value-=charge*pressure;
   if(value>best)best=value,pos=k,chosen=m,tax=charge;
  }
  if(pos<0)return false;
  int p[505],count=0;
  for(int t=0;t<=N;t++){
   if(t==pos){
    for(int x=a;x<b;x++)p[count++]=s.p[x];
    for(int x=c;x<d;x++)p[count++]=s.p[x];
   }
   if(t<N&&!part(t))p[count++]=s.p[t];
  }
  chosen.a=0;chosen.c=N-1;chosen.b=1;chosen.type=3;
  State was;
  if(best<=0)was=s;
  copy_n(p,N,s.p.begin());s.rebuild(0,N-1);
  s.Gi+=chosen.dGi;s.Ei+=chosen.dEi;s.cost+=chosen.dC;s.syncGE();w.update(s,chosen,tax);
  // CHECK
  if(best<=0){
   double weak=-1e8;int cut=0;
   for(int i=1;i<N;i++)if(was.pos[p[i-1]]+1!=was.pos[p[i]]){
    int x=p[i-1],y=p[i];double z=res[x]+bid[y]-sv(x,y)*s.invQG+.002*rv(x,y);
    if(z>weak)weak=z,cut=i;
   }
   prevDepth=layers;oldKey[layers]={was.cost,was.Gi,was.Ei};chosen.j=cut;
   if(!cut||!chainStep(s,w,chosen,best,price,pressure,layers)){
    s=move(was);w.update(s,chosen,-tax);return false;
   }
  }
  if(!w.total)offerBest(s);tide.record(s);return true;
 }
} meeting;
