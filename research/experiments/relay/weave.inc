 int cadence=0,spanCap=0,merged=0,accepted=0,large=0;
 double perturb=0;
 // Solve the interleaving of two subsequences. The DP state only needs
 // the two prefix lengths and the identity of the last list touched.
 bool weave(){
  int len=min(n,spanCap/2+dice.pick(spanCap/2+1)),lo=dice.pick(n-len+1);
  int a=-1,b=-1;
  if(dice.pick(5)){
   for(int t=0;t<6;t++){
    int u=t<2&&menu.nweak?menu.weak[dice.pick(menu.nweak)]:1+dice.pick(n);
    auto &q=menu.choice[u];if(!q.cnt)continue;
    int i=route.pos[u],j=route.pos[q.v[dice.pick(min(6,q.cnt))]&1023];
    if(i+1>=j||j-i>=len)continue;
    a=i;b=j;int l=max(0,b-len+1),r=min(a,n-len);
    lo=l+dice.pick(r-l+1);break;
   }
  }
  const int hi=lo+len,first=route.left(lo),last=route.id[hi];
  int p[2][M],index[M],cnt[2]={},need[2][M]={};
  I tok[2][M];int side[M];double stay[2][M];
  for(int h=0;h<2;h++){p[h][0]=first;tok[h][0]=0;}
  int s=0,threshold=6+dice.pick(20);
  for(int k=lo;k<hi;k++){
   if(k!=lo){
    int u=route.left(k);
    int gate=menu.strong[u]>9?threshold/3:threshold;
    if(dice.pick(32)<gate)s^=1;
   }
   if(a>=0&&k>=a&&k<=b)s=k!=a&&k!=b;
   int x=route.id[k];side[x]=s;
   int j=index[x]=++cnt[s];p[s][j]=x;
   tok[s][j]=tok[s][j-1]+job[x].len;
   stay[s][j]=cash(edge[p[s][j-1]][x],route.slope);
  }
  int A=cnt[0],B=cnt[1];if(!A||!B)return false;
  if(arcs)for(int h=0;h<2;h++)for(int k=1;k<=cnt[h];k++){
   for(int u:job[p[h][k]].before)if(route.pos[u]>=lo&&side[u]!=h)
    need[h][k]=max(need[h][k],index[u]);
  }
  ++merged;
  double jitter=temperature*perturb*dice.uniform();
  constexpr double bad=-1.e40;
  double endA[M],endB[M];static unsigned char prev[M][M];
  for(int i=0;i<=A;i++){
   int x=p[0][i];double r0=job[x].rate*price;
   for(int j=0;j<=B;j++){
    if(i+j==0){endA[0]=endB[0]=0;continue;}
    int y=p[1][j],k=lo+i+j-1;
    I total=tok[0][i]+tok[1][j];double m=bad,w=bad;int pre=0;
    if(i&&j>=need[0][i]){
     int viol=max({0,job[x].lo-k,k-job[x].hi});
     if(viol<=dist){
      double a=endA[j]+stay[0][i],b=endB[j]+cash(edge[y][x],route.slope);
      pre=b>a;
      m=max(a,b)-(total-job[x].len)*r0-viol*fee*route.load[x];
     }
    }
    if(j&&i>=need[1][j]){
     int viol=max({0,job[y].lo-k,k-job[y].hi});
     if(viol<=dist){
      double a=endA[j-1]+cash(edge[x][y],route.slope),b=endB[j-1]+stay[1][j];
      pre|=(b>a)<<1;
      w=max(a,b)-(total-job[y].len)*price*job[y].rate-viol*fee*route.load[y];
     }
    }
    U bits=dice.bits();endA[j]=m+jitter*gumbel[bits&16383];endB[j]=w+jitter*gumbel[(bits>>16)&16383];
    prev[i][j]=pre;
   }
  }
  double o=endA[B]+cash(edge[p[0][A]][last],route.slope);
  double v=endB[B]+cash(edge[p[1][B]][last],route.slope);
  if(max(o,v)<-1e30)return false;
  int seq[M],changed=0;s=v>o;
  for(int k=hi;k-->lo;){
   int h=(prev[cnt[0]][cnt[1]]>>s)&1;
   seq[k]=p[s][cnt[s]--];s=h;
   changed+=seq[k]!=route.id[k];
  }
  if(!changed)return false;
  Change h{};int u=first;I diff=0;h.violation=-route.refund(lo,hi);
  for(int k=lo;k<=hi;k++){
   int x=k==hi?last:seq[k];
   unsigned a=edge[u][x],b=edge[route.left(k)][route.id[k]];
   h.dg+=benefit(a)-benefit(b);h.dr+=risk(a)-risk(b);
   if(k==hi)break;
   h.cost+=diff*job[x].rate-(route.tokens[k]-route.tokens[lo])*job[route.id[k]].rate;
   diff+=job[x].len;u=x;h.violation+=max({0,job[x].lo-k,k-job[x].hi})*route.load[x];
  }
  if(route.delta(h,price)-fee*h.violation+temperature*exponential[dice.bits()&4095]<0)return false;
  for(int k=lo;k<hi;k++){route.id[k]=seq[k];route.sync(k);}
  if(h.violation)for(int k=hi+1;k<=n;k++)route.pref[k]+=h.violation;
  route.debt+=h.violation;route.bill+=h.cost;route.g+=h.dg;route.r+=h.dr;route.prices();
  if(check)route.verify();
  ++accepted;large+=changed>=12;return true;
 }
