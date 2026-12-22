from build import *
s=(d/'shuttle.cpp').read_text()
def shape(s,amount,mode):
 x=''' double bonus=AMOUNT/invT;
 auto edge=[&](int u,int v){
  double g=s.invQG*sv(u,v)-.002*rv(u,v);
  if(u<0||v<0)return g;
  bool kept=s.pos[u]+1==s.pos[v];
  if(kept)return g-bonus;
  EXTRA
  return g;
 };'''.replace('AMOUNT',str(amount)).replace('EXTRA',mode)
 return s.replace(' auto edge=[&](int u,int v){return s.invQG*sv(u,v)-.002*rv(u,v);};',x) 
def aim(s):
 return s.replace(' int h=l+L,job[C]', ''' // Seek a pair of compatible arcs on opposite sides of a displaced segment.
 double fav=-1e30;
 for(int t=0;t<15;t++){
  int x=r.range(N-L+1),a=x+r.range(L-3),b=a+2+r.range(x+L-a-2),c=a+1+r.range(b-a-1);
  int u=s.p[a],v=s.p[b],z=s.p[c];
  auto val=[&](int u,int v){return sv(u,v)*s.invQG-.002*rv(u,v)-bid[v]-res[u];};
  double q=max(val(u,v),val(v,z)+val(z,u))-.5*(val(u,s.p[a+1])+val(s.p[b-1],v));
  if(q>fav)fav=q,l=x;
 }
 int h=l+L,job[C]''')
v={'displace':shape(s,.9,''),'cast':aim(shape(s,.58,'')),'scatter':shape(s,1.55,'if(abs(s.pos[u]-s.pos[v])>4)return g+bonus*.28;')}
assert all('double bonus=' in v[k] for k in v)
compile_cases(v,sys.argv[1:])
