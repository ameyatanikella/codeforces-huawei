 WindowPenalty*pen=nullptr;
 int minus0[M][9],plus0[M][9],old0[M];
 double penalty=0,tempInv=0,rate=1,tol=0,actual=0;
 bool moved=false;
 void soften(const State&s,int l,int r,bool rev){
  for(int i=0;i<units;i++){
   auto&b=job[i];auto L=minus0[i],R=plus0[i];fill_n(L,9,0);fill_n(R,9,0);
   // A range has one common start. Each of its original windows
   // translates to its own interval of starts. The two one-sided
   // deviations add even when those intervals have empty intersection.
   for(int k=b.at;k<b.to;k++){
    int v=s.p[k];int lo0=rev?r-b.to+k-hi[v]:lo[v]-l+b.at-k;
    int hi0=rev?r-b.to+k-lo[v]:hi[v]-l+b.at-k;
    int w=pen->multiplier[v];
    for(int d=1;d<=8;d++){
     L[d]+=w*max(0,d+lo0-b.early);
     R[d]+=w*max(0,d+b.late-hi0);
    }
   }
   b.early-=8;b.late+=8;
   old0[i]=due(i,pi[i]);
  }
 }
 int due(int i,int tm)const{
  const auto&b=job[i];int a=b.early+8-tm,c=tm+8-b.late;
  return minus0[i][max(0,a)]+plus0[i][max(0,c)];
 }
 void accept(State&s,const vector<int>&order){
  State v;v.init(order);
  int count=0,diff=0;
  for(int k=0;k<N;k++){
   int a=v.p[k],d=WindowPenalty::distance(a,k);
   if(d>8)abort();
   diff+=pen->multiplier[a]*d;
   if(v.at(k+1)!=s.at(s.pos[a]+1))count++;
   for(int u:pred[a])if(v.pos[u]>=k)abort();
  }
  double bill=(v.cost-s.cost)*INV_B*rate;
  double linear=(v.G-s.G)*s.invQG-.002*(v.E-s.E)-bill-(diff-pen->total)*penalty;
  if(abs(linear-actual*unit)>1.e-8)abort();
  if(v.cost>B)return;
  double f=v.F()-s.F();
  double net=f-(rate-1.)*(v.cost-s.cost)*INV_B-(diff-pen->total)*penalty;
  if(net < -unit*tol)return;
  ++swell.changes;swell.delta+=f/unit;swell.loss+=net/unit;swell.work+=count;
  if(net>0)swell.wins++;
  if(count>=9)swell.large++;
  moved=true;s=move(v);
  pen->init(s);
  for(int i=0;i<N;i++)pen->prefix[i+1]=pen->prefix[i]+pen->D[i];
  pen->total=pen->prefix[N];
  if(pen->total!=diff)abort();
  if(!pen->total)swell.legal++,offerBest(s);
 }
