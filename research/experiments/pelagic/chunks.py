from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
a=s.index('// Take a candidate arc')
b=s.index('struct Drift',a)
s=s[:a]+'''// Choose a connected span, split it at costly joints, and find the
// best permutation of intact pieces under the local objective.
static bool scramble(State&s, WindowPenalty&w, RNG&r,double invT,double price,double pressure){
 constexpr int K=7,H=1<<K;
 int cut[K+1],tag[505],need[K]={};
 int size=min(N,K+r.range(42)),a=r.range(N-size+1),b=a+size;
 cut[0]=a;cut[K]=b;
 for(int k=1;k<K;k++){
  int l=a+1+(size-1)*(k-1)/(K-1),h=a+1+(size-1)*k/(K-1);
  double mx=-1e30;
  for(int j=l;j<h;j++){
   int u=s.p[j-1],v=s.p[j];
   double z=res[u]+bid[v]-sv(u,v)*s.invQG+.002*rv(u,v)+coins[r.next()&4095]*.4*scal;
   if(z>mx)mx=z,cut[k]=j;
  }
 }
 for(int i=0;i<K;i++)for(int k=cut[i];k<cut[i+1];k++)tag[k]=i;
 for(int k=a;k<b;k++)for(int v:pred[s.p[k]]){
  int j=s.pos[v];if(j>=a&&tag[j]!=tag[k])need[tag[k]]|=1<<tag[j];
 }
 double edge[K+1][K+1],dp[H][K+1]; int pre[H][K];
 for(int i=0;i<=K;i++)for(int j=0;j<=K;j++){
  int u=s.at((i==K?a:cut[i+1])-1),v=s.at(j==K?b:cut[j]);
  edge[i][j]=sv(u,v)*s.invQG-.002*rv(u,v)+coins[r.next()&4095]*.78/invT;
 }
 int pos[H]={a}; ll out[H]={};
 dp[0][K]=0;
 for(int m=1;m<H;m++){
  int i=__builtin_ctz(m),q=m&(m-1);
  pos[m]=pos[q]+cut[i+1]-cut[i];
  out[m]=out[q]+s.PO[cut[i+1]]-s.PO[cut[i]];
  for(int z=m;z;z&=z-1){
   int j=__builtin_ctz(z),p=m^(1<<j);
   double &f=dp[m][j];f=-1e30;
   if(need[j]&~p)continue;
   int sum=0;
   if(!w.freeAll)for(int t=cut[j];t<cut[j+1];t++){
    int g=w.distance(s.p[t],t+pos[p]-cut[j]);
    if(g>8){sum=-1;break;}
    sum+=g*w.weight[t];
   }
   if(sum<0)continue;
   for(int y=p?p:1<<K;y;y&=y-1){
    int t=__builtin_ctz(y);
    double x=dp[p][t]+edge[t][j];
    if(x>f)f=x,pre[m][j]=t;
   }
   f-=pressure*sum+double(out[p])*(s.PP[cut[j+1]]-s.PP[cut[j]])*INV_B*price;
  }
 }
 int j=0;for(int i=1;i<K;i++)if(dp[H-1][i]+edge[i][K]>dp[H-1][j]+edge[j][K])j=i;
 int t=b,tmp[505];bool changed=false;
 for(int m=H-1;m;){
  int h=pre[m][j];
  changed|=t!=cut[j+1];
  for(int y=cut[j+1];y>cut[j];)tmp[--t]=s.p[--y];
  m^=1<<j;j=h;
 }
 if(!changed)return false;
 State q=s;copy(tmp+a,tmp+b,q.p.begin()+a);
 q.init(q.p);if(q.cost>B)return false;
 s=move(q);
 if(!w.freeAll){
  w.init(s);
  for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  w.total=w.prefix[N];
 }
 if(!w.total)offerBest(s);
 return true;
}
''' +s[b:]
a=s.index('   if(soft&&frac>=archStart')
b=s.index('   if(soft&&dual',a)
s=s[:a]+'''   if(soft&&frac>.25&&!(iters&1023))accepted+=scramble(s,win,rng,invT,price,pressure);
'''+s[b:]
if name=='sloopx':s=s.replace('K=7,H','K=8,H').replace('r.range(42)','r.range(20)').replace('iters&1023','iters&2047')
if name=='brigx':s=s.replace('K=7,H','K=6,H').replace('r.range(42)','r.range(86)').replace('iters&1023','iters&511')
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
