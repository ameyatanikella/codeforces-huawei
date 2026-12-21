// Keep a changing set of reliable links unbroken for short periods.
// A job has a head and tail in the original route. Only its endpoints
// are exposed as candidates. The walk still prices, checks and applies
// every move on the original vertices.
struct Parcels{
 static constexpr int K=10;
 struct Row{
  int n=0,list[K];float key[K];
  inline void add(float v,int id){
   if(n==K&&key[K-1]>=v)return;
   int j=n;
   if(n==K)--j;else ++n;
   while(j&&key[j-1]<v)key[j]=key[j-1],list[j]=list[j-1],--j;
   list[j]=id;key[j]=v;
  }
 };
 struct Block{
  int a,b,h,t,num,l,r;ll o,p;
  Row out,in;
 };
 Block group[505];
 int id[505],count=0;
 bool active=false;
 double period=.052,portion=.23,until=.95,from=.27,start=.27,stop=0.,kept=.60,wobble=.13,trust0=.62;
 int mode=1;
 long calls=0,turns=0,touch=0,batches=0;
 void build(const State&s,RNG&rng){
  double val[505];int rank[505];bool pinned[505]={};
  double unit=.001+38*min(.01,s.invQG);
  for(int i=0;i<N-1;i++){
   int u=s.p[i],v=s.p[i+1];
   unsigned q=junction[u][v];
   double quality=((q&524287)*.001*s.invQG-(q>>19)*.000002-res[u]-bid[v])/unit;
   int z=0;for(int t=0;t<recent.count;t++)z+=recent.next[u][t]==v;
   double hold=double(z)/max(1,recent.count);
   val[i]=quality+trust0*hold-wobble*shock[rng.next()&65535];rank[i]=i;
  }
  int len=clamp(int(N*kept),1,N-18);
  nth_element(rank,rank+len,rank+N-1,[&](int i,int j){return val[i]>val[j];});
  for(int i=0;i<len;i++)pinned[rank[i]]=true;
  count=0;
  for(int a=0;a<N;){
   int b=a+1;
   while(b<N&&pinned[b-1]&&b-a<14)b++;
   auto&z=group[count];z.a=a;z.b=b;z.num=b-a;z.h=s.p[a];z.t=s.p[b-1];
   z.o=s.PO[b]-s.PO[a];z.p=s.PP[b]-s.PP[a];
   z.l=0;z.r=N;
   for(int i=a;i<b;i++){
    int u=s.p[i];id[u]=count;
    z.l=max(z.l,lo[u]+a-i);z.r=min(z.r,hi[u]+a-i);
   }
   z.out.n=z.in.n=0;
   ++count;a=b;
  }
  auto price=[&](const Block&x,int k){
   int j=k-(x.a<k?x.num:0);
   double bill=double((s.PO[k]-s.PO[x.a])*x.p-(s.PP[k]-s.PP[x.a])*x.o)*(INV_B/unit);
   int v=max(x.l-j,j-x.r);
   return clamp(bill,-.4,2.)+.18*clamp(v,0,7);
  };
  for(int i=0;i<count;i++){
   auto &x=group[i];int u=x.t;
   for(int j=0;j<count;j++){
    auto &y=group[j];int v=y.h;
    if(i==j||weight[u][v]<-100.||x.l+x.num>y.r||x.r+x.num<y.l)continue;
    unsigned q=junction[u][v];
    double one=price(x,y.a),two=price(y,x.b);
    double z=((q&524287)*.001*s.invQG-(q>>19)*.000002-.83*(res[u]+bid[v]))/unit;
    z-=.63*min(one,two)+.19*abs(x.b-y.a)/N;
    if(x.b==y.a)z-=.7;
    x.out.add(z,v+((one<two?1:2)<<16));
    y.in.add(z,u+((one<two?1:2)<<16));
   }
  }
  active=true;++batches;touch+=count;
 }
 inline int walk(const State&s,int i,int n)const{
  if(n>0){
   while(n--&&i<N)i+=group[id[s.p[i]]].num;
  }else{
   while(n++&&i)i-=group[id[s.p[i-1]]].num;
  }
  return i;
 }
 inline bool cut(const State&s,int p)const{
  return p==0||p==N||group[id[s.p[p]]].h==s.p[p];
 }
 void epoch(const State&s,double f,RNG&rng){
  if(active&&f>=stop)active=false;
  if(f>=start&&f<until){
   build(s,rng);stop=min(until,f+period*portion);
   start=f+period;
  }
 }
 bool ask(const State&s,RNG&r,Move&m,double invT,double price,double slack,double&carry){
  ++calls;
  uint64_t word=r.next();
  bool enter=word>>63;
  int q=int((uint64_t(uint32_t(word))*count)>>32);
  if((mode&8)&&int(word>>60&3)==0&&BADN)q=id[BADA[r.range(BADN)]];
  auto &g=group[q];auto &row=enter?g.in:g.out;
  if(!row.n)return false;
  int e=row.list[slotsQ[row.n][word>>33&31]];
  int u=enter?(e&65535):g.t,v=enter?g.h:(e&65535);
  int i=s.pos[u]+1,j=s.pos[v];if(i==j)return false;
  bool side=(word>>40&3)?(e>>16)==2:bool(word>>42&1);
  bool batch=int(word>>43&7)<5;
  int k=side?j:i;int dir=side?1:-1;
  int gap=1+(int(word>>46&3)==0?int(word>>48&3):0);
  k=walk(s,k,gap*dir);
  uint64_t rnd=r.next();
  for(int step=0;step<(batch?4:1);step++){
   if(i<j?(k>=i&&k<=j):(k<=j||k>=i))break;
   m.a=min({i,j,k});m.c=max({i,j,k})-1;m.b=i+j+k-m.a-m.c-1;
   deltaBlock(s,m);
   if(!batch)return true;
   double coin=coins[rnd&4095]/invT;rnd>>=12;
   double d=m.dGi*.001*s.invQG-m.dEi*2.e-6-m.dC*price*INV_B;
   if(d+coin+slack>0){carry=coin;return true;}
   if(!k||k==N)break;
   k=walk(s,k,dir);
  }
  return false;
 }
} parcels;
