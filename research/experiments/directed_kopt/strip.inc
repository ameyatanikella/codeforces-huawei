// Conditional resampling of a band of strings. At a prefix, i is the
// earliest unplaced string. Bit b marks i+1+b as placed. Only the next
// width strings can be chosen. The last string is within width of the
// greatest placed index, so each mask needs only width possible endings.
// Every pair of strings separated by at least width stays in input order.
struct Strip{
 static constexpr int H=7,M=64,R=96;
 static constexpr double none=-1.e40;
 int mode=0;
 long calls=0,states=0,checked=0,edits=0,promoted=0,moved=0,peak=0;
 double time=0;
 short predCode[R+1][M][H];
 double dp[2][M][H],links[R+1][R+1];
 int rays[R+1],owner[505],required[R];
 ll out[R],rate[R];
 int piece[R];
 // Store one weighted witness for a sum of paths with the same final
 // string. For heat zero the recurrence becomes ordinary maximization.
 double combine(double *scores,int k,double heat,RNG&r,int&chosen){
  double best=none;chosen=-1;
  for(int x=0;x<k;x++)if(scores[x]>best)best=scores[x],chosen=x;
  if(chosen<0||!heat)return best;
  double z=0;
  for(int x=0;x<k;x++){
   double v=(scores[x]-best)/heat;
   z+=v< -56.?0.:exp(v);scores[x]=z;
  }
  double a=z*r.uni();
  chosen=0;while(chosen+1<k&&scores[chosen]<=a)++chosen;
  return best+heat*log(z);
 }
 bool draw(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure,double f){
  if(f<(mode&256?.44:.075)||f>(mode&512?.68:.957))return false;
  ++calls;
  int width=mode&1?4:mode&2?6:mode&4?7:5;
  int n=min(N,mode&8?88:mode&16?16:39);
  int span=min(N,n*(mode&32?1:mode&64?6:3));
  int l=r.range(N-span+1);
  if(BADN&&!(mode&128)&&r.range(4)){
   int a=s.pos[BADA[r.range(BADN)]];
   l=clamp(a-r.range(span-1),0,N-span);
  }
  int h=l+span;
  auto&p=s.p;
  auto edge=[&](int a,int b){
   auto e=junction[a][b];
   return (e&524287)*.001*s.invQG-(e>>19)*.000002+(relief.strength?relief.rebate[a][b]:0.);
  };
  pair<double,int> pri[505];
  for(int i=l+1;i<h;i++){
   int u=p[i-1],v=p[i];
   double z=(edge(u,v)-res[u]-bid[v])/scal;
   pri[i-l-1]={z-(mode&1024?.32:mode&2048?.025:.118)*shock[r.next()&65535],i};
  }
  if(n<span)nth_element(pri,pri+n-1,pri+span-1);
  rays[0]=l;rays[n]=h;
  for(int t=1;t<n;t++)rays[t]=pri[t-1].second;
  sort(rays+1,rays+n);
  for(int t=0;t<n;t++){
   int a=rays[t],b=rays[t+1];
   out[t]=s.PO[b]-s.PO[a];rate[t]=s.PP[b]-s.PP[a];
   piece[t]=b-a;fill(owner+a,owner+b,t);
   required[t]=0;
   for(int j=a;j<b;j++)for(int x:pred[p[j]]){
    int k=s.pos[x];
    if(k>=l&&k<a&&owner[k]>=t-width)required[t]|=1<<(width+owner[k]-t);
   }
  }
  for(int t=0;t<=n;t++){
   int x=t==n?(l?p[l-1]:N):p[rays[t+1]-1];
   for(int k=0;k<=n;k++)links[t][k]=edge(x,k==n?(h<N?p[h]:N):p[rays[k]]);
  }
  int lim=1<<(width-1);
  auto peakAt=[](int i,int m){return m?i+32-__builtin_clz(unsigned(m)):i-1;};
  double heat=(mode&4096?0.:mode&8192?.48:mode&16384?1.4:.89)/invT;
  for(int m=0;m<lim;m++)fill_n(dp[0][m],width,none);
  dp[0][0][0]=0;
  auto no=[](int){return false;};
  for(int t=0;t<n;t++){
   auto *before=dp[t&1],*next=dp[1-(t&1)];
   for(int z=0;z<lim;z++)fill_n(next[z],width,none);
   for(int m=0;m<lim;m++){
    int i=t-__builtin_popcount(unsigned(m)),high=peakAt(i,m);
    if(i<0||high>=n)continue;
    int gap=0;while(gap<width&&before[m][gap]==none)++gap;
    if(gap==width)continue;
    int pos=rays[i];ll cost=s.PO[rays[i]];
    for(int q=m;q;q&=q-1){
     int u=i+1+__builtin_ctz(unsigned(q));pos+=piece[u];cost+=out[u];
    }
    for(int d=0;d<width&&i+d<n;d++){
     int j=i+d;
     if(((m<<1)&(1<<d))||((required[j]>>(width-d))&~(m<<1)))continue;
     int shift=pos-rays[j],debt=0;
     if(!w.freeAll&&!w.run(rays[j],rays[j+1]-1,shift,debt,no))continue;
     double q[H];
     for(int k=0;k<width;k++)q[k]=before[m][k]==none?none:before[m][k]+links[t?high-k:n][j];
     int best;double val=combine(q,width,heat,r,best);
     if(best<0)continue;
     val-=(cost-s.PO[rays[j]])*rate[j]*INV_B*price+debt*pressure;
     int occupied=(m<<1)|(1<<d),skip=__builtin_ctz(~unsigned(occupied));
     int y=occupied>>(skip+1),last=max(high,j)-j;
     if((mode&65536)&&(last>=width||next[y][last]!=none))abort();
     ++states;
     next[y][last]=val;predCode[t+1][y][last]=m*H+best;
    }
   }
  }
  double q[H];int last;
  for(int k=0;k<width;k++)q[k]=dp[n&1][0][k]+links[n-1-k][n];
  double norm=combine(q,width,heat,r,last);
  if(last<0)return false;
  int m=0,at=h,changes=0;
  vector<int>b=p;
  for(int t=n;t;t--){
   int i=t-__builtin_popcount(unsigned(m)),a=peakAt(i,m)-last;
   auto code=predCode[t][m][last];m=code/H;last=code%H;
   at-=piece[a];
   copy_n(p.begin()+rays[a],piece[a],b.begin()+at);
   changes+=a!=t-1;
  }
  if(!changes)return false;
  State u;u.init(b);
  int debt=0;
  for(int j=l;j<h;j++){
   int x=b[j],y=w.distance(x,j);
   if(y>8)return false;
   debt+=y*w.multiplier[x];
  }
  if(!w.freeAll&&w.total)debt-=w.prefix[h]-w.prefix[l];
  double credit=0;
  if(relief.strength)for(int j=max(1,l);j<=min(h,N-1);j++)
   credit+=double(relief.rebate[b[j-1]][b[j]])-double(relief.rebate[p[j-1]][p[j]]);
  double change=u.F()-s.F()-(price-1.)*(u.cost-s.cost)*INV_B-pressure*debt+credit;
  if(mode&65536){
   if(at!=l||m||last)abort();
   int sum=0;
   for(int i=0;i<N;i++){
    int x=b[i];
    if(u.pos[x]!=i)abort();
    for(int v:pred[x])if(u.pos[v]>=i)abort();
    sum+=w.distance(x,i)*w.multiplier[x];
   }
   if(sum!=w.total+debt||u.cost!=fullCost(b))abort();
   double orig=links[n][0]+links[n-1][n];
   for(int i=1;i<n;i++)orig+=links[i-1][i];
   if(w.total)orig-=(w.prefix[h]-w.prefix[l])*pressure;
   double chosen=change-logq(u.G)+logq(s.G)+(u.G-s.G)*s.invQG;
   if(norm+1.e-7<orig+max(0.,chosen)||(!heat&&abs(norm-orig-chosen)>1.e-7))abort();
   ++checked;
  }
  if(u.cost>B||(!(mode&32768)&&change+(heat?coins[r.next()&4095]/invT:0.)<0.))return false;
  if(mode&32768)if(!heat&&change<0.)return false;
  s=std::move(u);
  if(!w.freeAll){Move x;x.a=l;x.c=h-1;w.update(s,x,debt);}
  tide.record(s);
  double prior=BEST_F;
  if(!w.total)offerBest(s);
  ++edits;moved+=changes;peak=max(peak,long(changes));promoted+=BEST_F>prior+1.e-12;
  return true;
 }
} strip;
