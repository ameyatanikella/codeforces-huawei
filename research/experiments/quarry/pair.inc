struct ArcPair{
 int every=atoi(envs("EACH","32")),cs=atoi(envs("OUT","6")),tries=atoi(envs("PAIRS","8"));
 double refund=atof(envs("CREDIT",".74")),temp=atof(envs("TEMP","1.0"));
 int count=0;
 // A rotation is determined by requesting two consecutive joins
 // between cuts. The third link closes automatically.
 bool propose(const State&s,RNG&r,Move&m,double price,double invT){
  int u=BADN&&r.range(3)?BADA[r.range(BADN)]:r.range(N);
  int n=min(cs,PREFN[u]),i=s.pos[u]+1;
  if(!n)return false;
  double high=-1e99;
  for(int t=0;t<tries;t++){
   uint64_t bits=r.next();
   int y=PREF[24*u+int(((bits>>32)*n)>>32)]&65535;
   int j=s.pos[y];if(!j||i==j||i==j+1)continue;
   int v=s.p[j-1],size=min(cs,PREFN[v]);
   if(!size)continue;
   int w=PREF[24*v+int(((bits&65535)*size)>>16)]&65535;
   int k=s.pos[w];if(i==k||k==j||k==j-1||k==i+1)continue;
   if(i<j?(k>i&&k<j):(k<j||k>i))continue;
   int a=min({i,j,k}),c=max({i,j,k}),b=i+j+k-a-c;
   Move q{0,a,b,c-1};deltaBlock(s,q);
   double d=q.dGi*.001*s.invQG-q.dEi*2e-6-double(q.dC)*price*INV_B;
   int x=k?s.p[k-1]:N,z=i<N?s.p[i]:N;
   if(x!=N&&z!=N)d+=refund*clamp(res[x]+bid[z]-sv(x,z)*s.invQG+.002*rv(x,z),0.,.99*scal);
   double value=d+temp*coins[(bits>>16)&4095]/invT;
   if(value<=high)continue;
   auto over=[&](int p,int shift){int v=s.p[p];return WindowPenalty::distance(v,p+shift);};
   int need=over(a,c-b)+over(b,a-b)+over(b-1,c-b)+over(c-1,a-b);
   value-=.14*scal*need;
   if(value>high){m=q;high=value;}
  }
  if(high< -1e10)return false;
  ++count;return true;
 }
} arcs2;
