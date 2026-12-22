// Optimize all precedence-preserving interleavings of C subsequences.
static bool weave(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
 constexpr int C=CHAINS,L=LEN;
 int l=r.range(N-L+1);
 if(BADN&&r.range(2))l=clamp(s.pos[BADA[r.range(BADN)]]-r.range(L),0,N-L);
 int h=l+L,job[C][L+1],num[C]{},stride[C],color[505],rank[505],need[L][C]{};
 ll tokens[C][L+1]{};
 int d=0;
 for(int i=l;i<h;i++){
  if(i>l&&SPLIT)d=(d+1+r.range(C-1))%C;
  int v=s.p[i];job[d][++num[d]]=v;rank[v]=num[d];color[v]=d;
  tokens[d][num[d]]=tokens[d][num[d]-1]+O[v];
  for(int u:pred[v])if(s.pos[u]>=l)need[i-l][color[u]]=max(need[i-l][color[u]],rank[u]);
 }
 int m=1;
 for(int i=0;i<C;i++){stride[i]=m;m*=num[i]+1;job[i][0]=s.at(l-1);}
 static double dp[4096][C];static char pre[4096][C];
 if(m>4096)return false;
 int a[C]{};
 auto edge=[&](int u,int v){return s.invQG*sv(u,v)-.002*rv(u,v);};
 for(int t=0;t<m;t++){
  int pos=l;ll o=0;
  for(int i=0;i<C;i++){pos+=a[i];o+=tokens[i][a[i]];dp[t][i]=t?-1e30:0;}
  for(int i=0;i<C;i++)if(a[i]){
   int v=job[i][a[i]],q=t-stride[i],j=0;
   while(j<C&&a[j]>=need[s.pos[v]-l][j])j++;
   if(j<C)continue;
   double best=-1e29;int b=-1;
   for(int z=0;z<C;z++)if(dp[q][z]>-1e29){
    double f=dp[q][z]+edge(job[z][a[z]-(i==z)],v);
    if(f>best)best=f,b=z;
   }
   if(b<0)continue;
   dp[t][i]=best-(o-O[v])*PIN[v]*price*INV_B-pressure*w.multiplier[v]*WindowPenalty::distance(v,pos-1)+TEMP*shock[r.next()&65535]/invT;
   pre[t][i]=b;
  }
  if(t+1<m)for(int z=0;z<C;z++){if(++a[z]<=num[z])break;a[z]=0;}
 }
 int z=-1;double best=-1e29;
 for(int i=0;i<C;i++){
  double f=dp[m-1][i]+edge(job[i][a[i]],s.at(h));
  if(f>best)best=f,z=i;
 }
 if(z<0)return false;
 auto path=s.p;
 for(int k=h-1,t=m-1;k>=l;k--){
  path[k]=job[z][a[z]--];int b=pre[t][z];t-=stride[z];z=b;
 }
 if(path==s.p)return false;
 State q;q.init(path);if(q.cost>B)return false;
 int diff=0;for(int i=l;i<h;i++)diff+=w.multiplier[q.p[i]]*WindowPenalty::distance(q.p[i],i)-w.D[i];
 if(q.F()-s.F()-(price-1.)*(q.cost-s.cost)*INV_B-pressure*diff+coins[r.range(4096)]/invT<=0)return false;
 s=std::move(q);w.init(s);for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
 w.total=w.prefix[N];if(!w.total)offerBest(s);tide.record(s);return true;
}
