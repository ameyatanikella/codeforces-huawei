// Grow a connected set of cuts. Optimize the order of the induced
// fragments, accounting for all earlier output in each subset.
static bool joinDP(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
 constexpr int K=COUNT,M=1<<K;
 int cut[K+1],id[505],n=1;
 int u=BADN&&r.range(2)?BADA[r.range(BADN)]:r.range(N);
 int base=cut[0]=s.pos[u]+1;
 int reach=min(N,REACH);
 for(int h=0;h<80&&n<=K;h++){
  int a=cut[r.range(n)],b;
  if(h%3==0&&a){
   int x=s.p[a-1],v=tableQ[x][r.range(32)]&65535;
   if(recent.count&&r.range(2))v=recent.next[x][r.range(recent.count)];
   if(v<0)continue;b=s.pos[v];
  }else if(h%3==1&&a<N&&nr[s.p[a]]){
   int y=s.p[a];b=s.pos[invQ[y][r.range(min(6,nr[y]))]]+1;
  }else b=a+(r.range(2)?1:-1)*(1+r.range(1+r.range(7)));
  if(b<0||b>N||abs(b-base)>reach||find(cut,cut+n,b)!=cut+n)continue;
  cut[n++]=b;
 }
 if(n<=K)return false;
 sort(cut,cut+n);
 int l=cut[0],h=cut[K],need[K]{},early[K]{},late[K],pos[M]{};
 ll tokens[M]{},o[K],p[K];
 double gain[K+1][K+1];
 for(int i=0;i<K;i++){
  int a=cut[i],b=cut[i+1];late[i]=N;
  o[i]=s.PO[b]-s.PO[a];p[i]=s.PP[b]-s.PP[a];
  for(int j=a;j<b;j++){
   int v=s.p[j];id[j]=i;
   early[i]=max(early[i],lo[v]+a-j);late[i]=min(late[i],hi[v]+a-j);
   for(int x:pred[v])if(s.pos[x]>=l&&s.pos[x]<a)need[i]|=1<<id[s.pos[x]];
  }
 }
 for(int i=0;i<=K;i++)for(int j=0;j<=K;j++){
  int x=s.at((i==K?l:cut[i+1])-1),y=s.at(cut[j]);
  gain[i][j]=sv(x,y)*s.invQG-.002*rv(x,y)+HEAT*shock[r.next()&65535]/invT;
 }
 double dp[M][K+1];signed char pre[M][K+1];
 for(auto&row:dp)fill_n(row,K+1,-1e30);
 dp[0][K]=0;
 for(int m=0;m<M-1;m++){
  if(m){int t=__builtin_ctz(m),b=m&(m-1);tokens[m]=tokens[b]+o[t];pos[m]=pos[b]+cut[t+1]-cut[t];}
  int at=l+pos[m];double bill=tokens[m]*price*INV_B;
  for(int z=M-1-m;z;z&=z-1){
   int j=__builtin_ctz(z);
   if(at<early[j]||at>late[j]||(need[j]&~m))continue;
   int b=m|(1<<j),best=-1;double value=-1e29;
   for(int y=m?m:1<<K;y;y&=y-1){
    int i=__builtin_ctz(y);double f=dp[m][i]+gain[i][j];
    if(f>value)value=f,best=i;
   }
   if(best>=0)dp[b][j]=value-bill*p[j],pre[b][j]=best;
  }
 }
 double top=-1e29;int t=-1;
 for(int i=0;i<K;i++)if(dp[M-1][i]+gain[i][K]>top)top=dp[M-1][i]+gain[i][K],t=i;
 if(t<0)return false;
 int order[K],m=M-1,k=K;
 bool changed=false;
 while(m){changed|=t!=--k;order[k]=t;int b=pre[m][t];m^=1<<t;t=b;}
 if(!changed)return false;
 auto path=s.p;int z=l;
 for(int i:order)for(int j=cut[i];j<cut[i+1];j++)path[z++]=s.p[j];
 State q;q.init(path);if(q.cost>B)return false;
 int diff=0;for(int i=l;i<h;i++)diff-=w.D[i];
 if(q.F()-s.F()-(price-1.)*(q.cost-s.cost)*INV_B-pressure*diff+coins[r.range(4096)]/invT<=0)return false;
 s=std::move(q);w.init(s);for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
 w.total=w.prefix[N];if(!w.total)offerBest(s);
 tide.record(s);return true;
}
