 int scheme=atoi(envs("PAIR","1")),tries=atoi(envs("PIVOTS","5")),land=atoi(envs("PIECES","2"));
 double breadth=atof(envs("BREADTH",".73")),capRange=atof(envs("XR",".6")),wide=atof(envs("GLOBE","1.4"));
 pair<int,int> select(const State&s,RNG&rng){
  int n=min({N,126,span/2+rng.range(span)});
  int count=min(land,(n+10)/11);
  double unit=.001+38*min(.01,s.invQG),cash[505],val[505];
  int ranking[505],center[16];
  int left=N,right=0;
  for(int i=1;i<N;i++){
   int a=s.p[i-1],b=s.p[i];
   double ev=sv(a,b)*s.invQG-.002*rv(a,b);
   cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*memory0.strength(a,b);
   ranking[i-1]=i;
  }
  cash[0]=.5;
  // Center on a pair of expensive junctions that can be bridged.
  double g=1.e6;
  int first=rng.range(N),second=rng.range(N);
  if(scheme)for(int r=0;r<tries;r++){
   int i=1+rng.range(N-1),a=s.p[i-1];
   int num=min(PREFN[a],14);
   if(!num)continue;
   int u=preferred[a][rng.range(num)];
   int j=s.pos[u];
   if(!j||abs(j-i)<n/6||abs(j-i)>capRange*N)continue;
   double b=cash[i]+cash[j]+(res[a]+bid[u]-sv(a,u)*s.invQG+.002*rv(a,u))/unit;
   if(b<g)first=i,second=j,g=b;
  }
  center[0]=first;
  center[1]=second;
  for(int i=2;i<count;i++)center[i]=rng.range(N);
  double fuzz=wobble*(.5+rng.uni());
  if(scheme==4)count=1;
  double w=wide*min(N,max(n,int(n*(1+rng.uni()))));
  for(int i=1;i<N;++i){
   int d=N;
   for(int j=0;j<count;j++)d=min(d,abs(i-center[j]));
   double z=(d*count-.42*n)/w;
   double near=scheme==2?max(0.,z):scheme==3?0.:z;
   val[i]=near+breadth*cash[i]-fuzz*shock[rng.next()&65535];
   brk[i-1]=0;
  }
  nth_element(ranking,ranking+n-1,ranking+N-1,[&](int a,int b){return val[a]<val[b];});
  for(int k=0;k<n-1;k++){
   int i=ranking[k];left=min(i,left);right=max(i,right);brk[i-1]=1;
  }
  left=max(0,left-1);right=min(N,right+1);
  if(left<n/6)left=0;
  if(N-right<n/6)right=N;
  length+=right-left;objects+=n;spans++;
  return {left,right};
 }
