// The old assignment of successors on a set of tails is a permutation
// of its new assignment. To drop an old decision, find every subsequent
// decision using one of its changed tails, propagating the dependence
// forward. Drop those as well and keep all the independent ones.
struct Rewind{
 int mode=0;
 static constexpr int M=512;
 struct Arc{short u,old,x;};
 struct Change{int n;double improvement;Arc a[505];} ring[M];
 int succ0[505],mark[505]{},stamp=0,total=0;
 int temp[505],blocked[505],index[505];
 double quality;
 long next=0;
 RNG r{44772361};
 State h;
 TEST
 void save(const State&s){
  auto &c=ring[total%M];
  c.n=0;
  c.improvement=s.F()-quality;
  quality=s.F();
  int u=N;
  for(int i=0;i<=N;i++){
   int v=i==N?N:s.p[i];
   if(succ0[u]!=v){
    c.a[c.n++]={(short)u,(short)succ0[u],(short)v};
    succ0[u]=v;
   }
   u=v;
  }
  if(c.n)total++;
 }
 bool take(State&s,WindowPenalty&w,int q,double invT,double price,double pressure){
  if(total<=5||q<next)return false;
  next=q+(mode&2?256:mode&4?4096:1024);
  int range=min(total-1,mode&8?384:mode&16?32:112);
  for(int t=0;t<(mode&32?14:5);t++){
   int age=3+r.range(range-2);
   if(!(mode&64)){
    for(int x=0;x<3;x++){
     int j=3+r.range(range-2);
     if(ring[(total-j)%M].improvement<ring[(total-age)%M].improvement)age=j;
    }
   }
   ++stamp;
   int edits=0;
   copy_n(succ0,N+1,temp);
   for(int i=total-age;i<total;i++){
    auto &c=ring[i%M];int k=0;
    if(i>total-age){
     while(k<c.n&&mark[c.a[k].u]!=stamp)k++;
     if(k==c.n)continue;
     if(mode&128){edits=0;break;}
    }
    ++edits;
    for(int j=0;j<c.n;j++){
     auto &a=c.a[j];
     if(mark[a.u]!=stamp)temp[a.u]=a.old,mark[a.u]=stamp;
    }
   }
   if(!edits)continue;
   ATTEMPT
   h.p.resize(N);
   int v=temp[N],j=0,pay=0;
   for(;j<N&&v!=N;j++){
    int cost=w.distance(v,j);
    if(cost>8)break;
    pay+=cost*w.multiplier[v];
    h.p[j]=v;index[v]=j;v=temp[v];
   }
   if(j!=N||v!=N)continue;
   PATH
   bool fine=true;
   for(int i=0;i<N&&fine;i++)for(int y:succ[i])if(index[i]>=index[y]){fine=false;break;}
   if(!fine)continue;
   h.init(h.p);
   if(h.cost>B)continue;
   int key=tide.index(h.cost,h.Gi,h.Ei);
   if(tide.at-tide.full[key]<=32)continue;
   double gain=h.F()-quality+(1.-price)*(h.cost-s.cost)*INV_B-pressure*(pay-w.total);
   if(relief.strength&&!(mode&256))for(int i=0;i<=N;i++)if(temp[i]!=succ0[i])
    gain+=relief.rebate[i][temp[i]]-relief.rebate[i][succ0[i]];
   ADMIT
   if(!pay)offerBest(h);
   if(gain+(mode&512?0.:coins[r.next()&4095]/invT)<=0)continue;
   TAKE
   swap(s,h);
   w.init(s);
   for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
   w.total=pay;save(s);tide.record(s);
   return true;
  }
  return false;
 }
} rewind0;
