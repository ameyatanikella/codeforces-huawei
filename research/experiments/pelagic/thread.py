from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
a=s.index('// Take a candidate arc')
b=s.index('struct Drift',a)
s=s[:a]+'''// Withdraw scattered vertices, then reinsert them jointly in every
// possible order and position while preserving the remaining order.
static bool threadRoute(State&s,WindowPenalty&w,RNG&r,double price,double pressure,double invT){
 constexpr int K=4,H=1<<K;
 int len=min(N,40+r.range(100)),l=r.range(N-len+1),h=l+len;
 int flag[505]={},free[K],base[505],n=0,req[505]={},pos[505]={};
 for(int j=0;j<K;j++){
  double high=-1e30;int id=-1;
  for(int t=0;t<10;t++){
   int i=l+r.range(len),v=s.p[i];
   if(flag[v])continue;
   int x=s.at(i-1),y=s.at(i+1);
   double z=(sv(x,y)-sv(x,v)-sv(v,y))*s.invQG-.002*(rv(x,y)-rv(x,v)-rv(v,y));
   z+=coins[r.next()&4095]*scal*.39;
   if(z>high)high=z,id=v;
  }
  if(id<0)return false;
  flag[id]=1<<j;free[j]=id;
 }
 ll out[H]={};
 for(int m=1;m<H;m++)out[m]=out[m&(m-1)]+O[free[__builtin_ctz(m)]];
 for(int i=l;i<h;i++){
  int v=s.p[i];
  for(int u:pred[v])if(s.pos[u]>=l){
   req[v]|=flag[u];
   if(!flag[u])pos[v]=max(pos[v],pos[u]);
  }
  if(!flag[v])base[n++]=v,pos[v]=n;
 }
 static double dp[505][H][K+1];
 static char who[505][H][K+1];
 for(int i=0;i<=n;i++)for(int m=0;m<H;m++)fill_n(dp[i][m],K+1,-1e20);
 dp[0][0][K]=0;
 ll cash=0;
 auto edge=[&](int a,int b){return sv(a,b)*s.invQG-.002*rv(a,b);};
 double best=-1e19;int last=-1;
 for(int i=0;i<=n;i++){
  int u=i?base[i-1]:s.at(l-1);
  for(int m=0;m<H;m++){
   int k=l+i+__builtin_popcount(m);
   for(int j=0;j<=K;j++){
    double f=dp[i][m][j];if(f< -1e18)continue;
    int x=j==K?u:free[j];
    if(k==h){
     f+=edge(x,s.at(h));
     if(f>best)best=f,last=j;
     continue;
    }
    for(int t=0;t<=K;t++){
     if(t==K?i==n:m&(1<<t))continue;
     int v=t==K?base[i]:free[t];
     if((req[v]&~m)||(t<K&&i<pos[v]))continue;
     int z=w.distance(v,k);
     if(z>8)continue;
     double g=f+edge(x,v)-(cash+out[m])*PIN[v]*INV_B*price-z*w.multiplier[v]*pressure;
     int a=i+(t==K),b=m|flag[v];
     if(g>dp[a][b][t])dp[a][b][t]=g,who[a][b][t]=j;
    }
   }
  }
  if(i<n)cash+=O[base[i]];
 }
 if(last<0)return false;
 State q=s;int diff=0;
 for(int i=n,m=H-1,k=h;k>l;){
  int j=who[i][m][last],v=last==K?base[--i]:free[last];
  q.p[--k]=v;m^=flag[v];last=j;
  diff+=w.distance(v,k)*w.multiplier[v]-w.D[k];
 }
 if(q.p==s.p)return false;
 q.init(q.p);
 if(q.cost>B||q.F()-s.F()-(price-1)*(q.cost-s.cost)*INV_B-diff*pressure+coins[r.next()&4095]/invT<=0)return false;
 s=move(q);w.init(s);
 for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
 w.total=w.prefix[N];
 if(!w.total)offerBest(s);
 return true;
}
''' +s[b:]
a=s.index('   if(soft&&frac>=archStart')
b=s.index('   if(soft&&dual',a)
s=s[:a]+'''   if(soft&&frac>.35&&!(iters&8191))accepted+=threadRoute(s,win,rng,price,pressure,invT);
'''+s[b:]
if name=='loomx':s=s.replace('K=4,H=1<<K','K=5,H=1<<K').replace('40+r.range(100)','16+r.range(48)').replace('frac>.35&&!(iters&8191)','frac>.45&&!(iters&16383)')
if name=='shuttlex':s=s.replace('K=4,H=1<<K','K=3,H=1<<K').replace('40+r.range(100)','80+r.range(240)').replace('t<10;t++){\n   int i=l+r.range(len)','t<5;t++){\n   int i=l+r.range(len)')
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
