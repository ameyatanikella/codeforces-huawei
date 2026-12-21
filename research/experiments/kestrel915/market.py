from late import *
def market(z):
 # Dynamic reservation prices. Approximate the best position for a
 # pair by evaluating the endpoints and the middle of their overlap.
 z=change(z,'const double local=.47,dis=.65,cost=.72;', '''const double local=.53,dis=.65,cost=.72;''')
 z=change(z,'double fee=min(penalty(u,j,i),penalty(v,i+1,j));','''double fee=min(penalty(u,j,i),penalty(v,i+1,j));
  int a=max(lower[u],lower[v]-1),b=min(upper[u],upper[v]-1);
  if(a<=b){
   int k=clamp((i+j)/2,a,b);
   fee=min(fee,penalty(u,k+(i<k),i)+penalty(v,k+1+(j<=k),j));
  }''')
 return change(z,' alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();\n refreshValues(s);', ''' // Propagate the value of displaced alternatives instead of
 // charging both ends for the same scarce competing connection.
 for(int pass=0;pass<5;pass++){
  double a[505],b[505];
  fill_n(a,N,-1e8);fill_n(b,N,-1e8);
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   if(s.pos[u]+1==s.pos[v])continue;
   double f=weight[u][v];
   a[u]=max(a[u],f-bid[v]);b[v]=max(b[v],f-res[u]);
  }
  for(int k=0;k<N;k++){
   if(a[k]>-1)res[k]+=.29*clamp(a[k]-res[k],-.45*scal,.45*scal);
   if(b[k]>-1)bid[k]+=.29*clamp(b[k]-bid[k],-.45*scal,.45*scal);
  }
 }
 makeCandidates();initQ(shortlist);prepareIncoming();
 refreshValues(s);''')
def tuned(z):
 return slim(z).replace('chance=frac<.42?10:11;', 'chance=frac<.42?12:13;').replace('fade=.058;', 'fade=.074;').replace('strength=.855;', 'strength=.79;')
def memory(z):
 # Accepting an extended chain leaves a set of changed adjacencies.
 # Cache each one as a proposal only for its missing endpoints.
 z=change(z,'static bool retried;', '''struct Trace{
 int other[505][4],at[505]{};
 void learn(const State&s,int level,int g){
  auto add=[&](int u){
   if(u<0)return;
   int v=s.at(s.pos[u]+1);
   if(v<0)return;
   if(mirrored)swap(u,v);
   if(!at[u]||other[u][(at[u]-1)%4]!=v)other[u][at[u]++%4]=v;
  };
  for(int i=level;i<=prevDepth;i++)for(int u:tails[i])add(u);
  add(g);
 }
} routeTrace;
static bool retried;''')
 z=change(z,'    turn(s,w,h,p);return true;', '''    int owner=s.p[g-1];
    turn(s,w,h,p);routeTrace.learn(s,depth,owner);return true;''')
 # Orientation-specific endpoint retrieval.
 z=change(z,'struct Trace{','struct Trace{').replace('if(mirrored)swap(u,v);','if(mirrored)u+=505;').replace('other[505][4],at[505]', 'other[1010][4],at[1010]')
 z=change(z,'   auto rescue=[&](double bump){','   auto rescue=[&](double bump){')
 return change(z,'   if((int)(rng.s>>48&15)<chance){','''   if((rng.s>>48&7)==0){
    uint64_t r=rng.next();
    int x=int((uint64_t(uint32_t(r))*N)>>32),u=s.p[x],id=u+505*int(mirrored);
    int n=routeTrace.at[id];if(!n)continue;
    int v=routeTrace.other[id][(n-1-int((r>>35&255)*min(4,n)>>8))&3];
    int i=x+1,j=s.pos[v];
    if(i==j||x==j)continue;
    int h=1+int(r>>61);
    int k=r&1?min(N,j+h):max(0,i-h);
    if(i>j)k=clamp(k,j+1,i-1);
    m.a=min({i,j,k});m.c=max({i,j,k})-1;m.b=i+j+k-m.a-m.c-1;
    deltaBlock(s,m);
   }else if((int)(rng.s>>48&15)<chance){''')
def variant(name):
 z=base()
 for step in name.split('_'):z=globals()[step](z)
 return z
if __name__=='__main__':
 for name in sys.argv[1:]:
  method,_,label=name.partition(':')
  build(label or method,variant(method),bool(label))
