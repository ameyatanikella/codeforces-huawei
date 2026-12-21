// Population annealing. Each particle is one whole order. At a checkpoint
// the offspring compete at a common budget price and common window charges.
// Resample a bounded number of complete orders and resume in random order.
struct Colony {
 static constexpr int K=12;
 State pool[K],kids[K];
 int n=0,slot=0;
 bool done=false;
 RNG dice{7129875123ULL};
 CFG
 COUNTERS
 void switchAt(State&s,WindowPenalty&w,double frac,double price,double pressure,
               double temp,int*hist,double&high){
  if(done||frac<start)return;
  if(!n){
   if(frac>=finish)return;
   n=size;
   for(int i=0;i<n;i++)pool[i]=s;
   return;
  }
  kids[slot++]=s;
  if(slot==n){
   double f[K],mass[K],top=-1e100;
   int pick=0;
   for(int j=0;j<slot;j++){
    auto&z=kids[j];int bill=0;
    for(int k=0;k<N;k++){
     int u=z.p[k];
     bill+=WindowPenalty::distance(u,k)*w.multiplier[u];
    }
    f[j]=z.F()-(price-1)*z.cost*INV_B-pressure*bill;
    if(f[j]>top)pick=j,top=f[j];
   }
   double tot=0;
   for(int j=0;j<slot;j++)tot+=mass[j]=exp((f[j]-top)/(temp*width));
   // Preserve one elite. Stratified resampling bounds sampling variance.
   pool[0]=kids[pick];
   double u=dice.uni(),sum=mass[0];
   int a=0;
   for(int j=1;j<n;j++){
    double q=(j-1+u)*tot/(n-1);
    while(a+1<slot&&sum<q)sum+=mass[++a];
    pool[j]=kids[a];
   }
   NICHE
   RECORD
   done=frac>=finish;
   if(!done)for(int j=n-1;j>0;j--)swap(pool[j],pool[dice.range(j+1)]);
   slot=0;
  }
  // Keep the global random stream. Even identical parents therefore create
  // different children. Do not count a switch as an accepted search move.
  s=pool[slot];
  w.init(s);
  for(int k=0;k<N;k++){
   w.prefix[k+1]=w.prefix[k]+w.D[k];
   int u=s.p[k];
   flow.place[u]=k;
   flow.prev[u]=k+1==N?N:s.p[k+1];
   hist[u]=s.at(k+1);
  }
  w.total=w.prefix[N];
  high=-numeric_limits<double>::infinity();
  refreshBad(s);
 }
};
