from closure import *
def weave(z,mode=None,debug=False):
 z=closure(z,mode)
 a=(D/'weave.inc').read_text()
 z=section(z,' // Maximum weight closure', 'struct Filter{',a)
 z=replace(z,' int n;\n  U need;', ' int n,a,b;\n  U need;')
 z=replace(z,' State pick;\n void init(int m){',''' State pick,root;
 WindowPenalty rootWin;
 RNG draw{375810730};
 int delay=0;
 void init(int m){''')
 z=replace(z,'mode=m;stride=m&1?1:m&2?64:16;cap=m&4?24:64;', 'mode=m;stride=m&1?1:m&2?64:16;cap=m&4?12:32;')
 z=replace(z,'  U bit=U(1)<<size;', '  U bit=U(1)<<(size%cap);')
 z=replace(z,'  p.need=0;p.n=0;', '  p.need=0;p.n=0;p.a=a;p.b=b;')
 z=replace(z,' WindowPenalty win;\n State peak;', ' WindowPenalty win{};\n State peak;')
 z=replace(z,'  if(soft&&fraction>=collect0.start&&!(iters&(collect0.stride-1)))\n   accepted+=collect0.observe(s,win,price,pressure,1./invT,fraction);', '''  if(soft&&fraction>=collect0.start&&!(iters&(collect0.stride-1))){
   if(collect0.delay>0)collect0.delay-=collect0.stride;
   else if(collect0.ready||fraction<.948)
    accepted+=collect0.observe(s,win,price,pressure,1./invT,fraction);
  }''')
 if debug:
  z=replace(z,'  // CHECK-REPLAY','''  ll gg,rr;fullGEi(pick.p,gg,rr);
  if(g!=gg||r!=rr||cost!=fullCost(pick.p))abort();
  int inv[505];for(int i=0;i<N;i++)inv[pick.p[i]]=i;
  for(int x=0;x<N;x++)for(int y:succ[x])if(inv[x]>=inv[y])abort();''')
  z=replace(z,'u=link[u];if(u==N)return false;','u=link[u];if(u==N)abort();')
  z=replace(z,'if(link[u]!=N)return false;', 'if(link[u]!=N)abort();')
 return z
if __name__=='__main__':
 from crossing import audit
 from cpu import cpumany
 p={'weave':kagu(),'weaveN':corrected(source(),1)}
 if len(sys.argv)>1:
  cpumany({k:weave(v)for k,v in p.items()})
  many({k+'Aud':audit(replace(weave(v,None,True),'struct Filter{','static int debt=0;\nstruct Filter{'))for k,v in p.items()})
 else:print([len(weave(v,None,True))for v in p.values()])
