from build import *
def close2(z):
 z=replace(z,'static bool retried;',r'''// Choose the third cut by the best reconnection between its outer
// endpoints. The list stores a vertex, so a later route can move the
// proposed cut, extend a moved block, or discard an obsolete pairing.
struct EndChoice{
 int r[505],l[505],mode;
 void rebuild(const State&s){
  double b[505],d[505];fill_n(b,N,-1e20);fill_n(d,N,-1e20);
  auto val=[&](int u,int v){
   if(u==N||v==N)return 0.;
   unsigned h=junction[u][v];
   return (h&524287)*.001*s.invQG-(h>>19)*.000002-res[u]-bid[v];
  };
  int span=(mode&1)?11:6;
  for(int i=0;i<N;i++){
   int p=i?s.p[i-1]:N,u=s.p[i];
   l[u]=u;r[u]=u;
   for(int k=i+2;k<=min(N,i+span);k++){
    int v=s.p[k-1],q=k==N?N:s.p[k];
    double key=val(p,q)-.83*val(p,u)-.83*val(v,q)-.045*scal*(k-i);
    if(key>b[u])r[u]=v,b[u]=key;
    if(key>d[v])l[v]=u,d[v]=key;
   }
  }
 }
} edgepick;
static bool retried;'''.replace('l[u]=u;r[u]=u;', 'r[u]=u;if(i==0)l[u]=u;'))
 z=replace(z,'   int k0=i>j?', '''   int k0=i>j?''')
 z=replace(z,'    if(k==a||k==b)continue;', '''    if(t>=0&&gap==2){
     int slot=side?s.pos[edgepick.r[yj]]+1:s.pos[edgepick.l[xi]];
     int len=side?slot-j:i-slot;
     if(len>1&&len<=14&&(i<j||(j<slot&&slot<i)))k=slot;
    }
    if(k==a||k==b)continue;''')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n edgepick.mode=atoi(envs("TRIAL","0"));')
 z=replace(z,'    if((iters&8191)==0)updateCoalitions(s,rng);','''    if((iters&8191)==0)updateCoalitions(s,rng);
    if(!(iters&4095))edgepick.rebuild(s);''')
 z=replace(z,' int trials=span?nextK:0;', ' int trials=span?((edgepick.mode&2)?40:nextK):0;')
 z=replace(z,'limitR=.50;', 'limitR=.34;')
 return z
if __name__=='__main__':
 z=close2(kagu())
 if len(sys.argv)>1:compile_one('dualend',z)
 else:print(len(z))
