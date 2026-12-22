// Reorder several short runs jointly, leaving every other position fixed.
static bool sparseOrder(State& s, vector<int> positions, double deadline) {
 sort(positions.begin(), positions.end());
 positions.erase(unique(positions.begin(), positions.end()), positions.end());
 const int k=positions.size(), end=(1<<k)-1;
 if(k<3||k>12)return false;
 int agent[12],required[12]={},allowed[12]={};
 ll output[1<<12]={},fixedOutput=0,fixedPrice=s.PP[N];
 double unary[12][12],edge[12][12];
 vector<int> index(N,-1);
 for(int j=0;j<k;++j){
  agent[j]=s.p[positions[j]];
  index[agent[j]]=j;
  fixedPrice-=PIN[agent[j]];
 }
 for(int j=0;j<k;++j){
  int a=agent[j],first=lo[a],last=hi[a];
  for(int b:pred[a]){
   if(index[b]<0)first=max(first,s.pos[b]+1);
   else required[j]|=1<<index[b];
  }
  for(int b:succ[a])if(index[b]<0)last=min(last,s.pos[b]-1);
  for(int d=0;d<k;++d){
   if(first<=positions[d]&&positions[d]<=last)allowed[d]|=1<<j;
   edge[j][d]=s.invQG*sv(a,agent[d])-.002*rv(a,agent[d]);
  }
 }
 for(int mask=1;mask<=end;++mask){
  int j=__builtin_ctz(mask);
  output[mask]=output[mask&(mask-1)]+O[agent[j]];
 }
 int expired[13]={};
 for(int d=0;d<k;++d){
  const int pos=positions[d],left=s.at(pos-1),right=s.at(pos+1);
  const bool hasLeft=d==0||positions[d-1]!=pos-1;
  const bool hasRight=d+1==k||positions[d+1]!=pos+1;
  ll before=s.PO[pos]-fixedOutput;
  ll after=fixedPrice-s.PP[pos];
  for(int j=0;j<d;++j)after+=PIN[agent[j]];
  for(int j=0;j<k;++j){
   const int a=agent[j];
   double gain=(hasLeft?sv(left,a):0)+(hasRight?sv(a,right):0);
   double risk=(hasLeft?rv(left,a):0)+(hasRight?rv(a,right):0);
   unary[d][j]=s.invQG*gain-.002*risk-INV_B*(before*PIN[a]+after*O[a]);
  }
  fixedOutput+=O[agent[d]];
 }
 int future=0;
 for(int d=k-1;d>=0;--d){
  expired[d+1]=end^future;
  future|=allowed[d];
 }
 const double bad=-1e100;
 vector<double> dp((end+1)*k,bad);
 vector<int8_t> back((end+1)*k,-1);
 for(int bits=allowed[0];bits;bits&=bits-1){
  int j=__builtin_ctz(bits),bit=1<<j;
  if(!required[j]&&!(expired[1]&~bit))dp[bit*k+j]=unary[0][j];
 }
 for(int mask=1;mask<end;++mask){
  if((mask&511)==0&&elapsed()>=deadline)return false;
  int d=__builtin_popcount((unsigned)mask);
  if(expired[d]&~mask)continue;
  bool consecutive=positions[d]==positions[d-1]+1;
  int previous=-1;
  double value=bad;
  if(!consecutive){
   for(int bits=mask;bits;bits&=bits-1){
    int i=__builtin_ctz(bits);
    if(dp[mask*k+i]>value)value=dp[mask*k+(previous=i)];
   }
   if(previous<0)continue;
  }
  int due=expired[d+1]&~mask;
  int choices=allowed[d]&~mask;
  if(due)choices&=due;
  for(int bits=choices;bits;bits&=bits-1){
   int j=__builtin_ctz(bits),bit=1<<j;
   if((required[j]&~mask)||(due&~bit))continue;
   int parent=previous;
   double top=value;
   if(consecutive){
    for(int left=mask;left;left&=left-1){
     int i=__builtin_ctz(left);
     double v=dp[mask*k+i]+edge[i][j];
     if(v>top)top=v,parent=i;
    }
   }
   if(parent<0)continue;
   int at=(mask|bit)*k+j;
   dp[at]=top+unary[d][j]-INV_B*output[mask]*PIN[agent[j]];
   back[at]=parent;
  }
 }
 int last=max_element(dp.begin()+end*k,dp.end())-(dp.begin()+end*k);
 if(dp[end*k+last]==bad)return false;
 auto order=s.p;
 for(int mask=end,d=k-1;d>=0;--d){
  order[positions[d]]=agent[last];
  int parent=back[mask*k+last];
  mask^=1<<last;
  last=parent;
 }
 double before=s.F();
 considerRoute(s,order);
 return s.F()>before+1e-12;
}

static void sparsePolish(State& s,RNG& rng,double deadline){
 if(N<16||s.cost>B)return;
 while(elapsed()<deadline){
  vector<int> positions;
  auto run=[&](int at,int count){
   at=max(0,min(N-count,at-count/2));
   for(int d=0;d<count;++d)positions.push_back(at+d);
  };
  int a=rng.range(N);
  auto weight=[&](int x,int y){return s.invQG*sv(x,y)-.002*rv(x,y);};
  for(int q=0;q<4;++q){
   int b=rng.range(N);
   if(weight(s.at(b),s.at(b+1))<weight(s.at(a),s.at(a+1)))a=b;
  }
  int b=a+int(rng.range(37))-18;
  if(rng.range(4)!=0){
   int x=s.p[a],best=-1;
   double strength=-1e100;
   for(int q=0;q<20;++q){
    int j=rng.range(N);
    if(abs(a-j)<4||j<lo[x]-4||j>hi[x]+4)continue;
    double improve=weight(x,s.p[j])-weight(s.at(j-1),s.p[j]);
    if(improve>strength)strength=improve,best=j;
   }
   if(best>=0)b=best;
  }
  int c=(a+b)/2+int(rng.range(27))-13;
  run(a+1,4);
  run(b,4);
  run(c,4);
  sparseOrder(s,positions,deadline);
 }
}
