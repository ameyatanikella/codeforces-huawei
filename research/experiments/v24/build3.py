exec(open('build2.py').read().rsplit("put('lab.cpp')",1)[0])
pre('static int nextK', '''static int invK, invQ[505][12],nr[505],adjK;
static void prepareIncoming(){
 for(int v=0;v<N;v++){
  int n=0;double rank[12];
  for(int u=0;u<N;u++){
   if(weight[u][v]<-1e6)continue;
   double x=weight[u][v]-alpha*res[u];int t=min(11,n);
   if(n==12&&x<=rank[11])continue;
   while(t&&x>rank[t-1])rank[t]=rank[t-1],invQ[v][t]=invQ[v][t-1],t--;
   rank[t]=x;invQ[v][t]=u;n=min(12,n+1);
  }
  nr[v]=n;
 }
}''')
pre(' const int liftR=', ''' invK=atoi(envs("REV","5"));adjK=atoi(envs("ADJ","1"));
 if(invK&&N>=50)prepareIncoming();''')
cut('  int u=s.p[g-1];int limit=', '   if(h.a==m.a', '''  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],stepK);
  int n=min(invK,nr[v]);int span=limit+n;
  for(int t=0;t<nextK&&span;++t){
   int z=(t>>1)%span;
   int i=g,j=g;
   if(z<limit)j=s.pos[PREF[u*24+z]&65535];
   else i=s.pos[invQ[v][z-limit]]+1;
   if(j==i||j==i-1)continue;
   bool side=(t&1);int len;
   if(adjK==1)len=1+t/(span*2);
   else if(adjK==2&&t<span*2)len=side?coalFwd[s.p[j]]:coalBwd[s.p[i-1]];
   else len=t>=2*span?1+r.range(6):1+r.range(3);
   int a=min(i,j),b=max(i,j),k;
   if(i>j)k=side?min(b-1,a+len):max(a+1,b-len);
   else k=side?min(N,b+len):max(0,a-len);
   if(k==a||k==b)continue;
   Move h;h.a=min(a,k);h.c=max(b,k)-1;h.b=a+b+k-h.a-h.c-1;
''')
rep('  int i=g,j=g;','  int i=g,j=g;')
put('lab.cpp')
