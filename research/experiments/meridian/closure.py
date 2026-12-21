from north import *
def closure(z,mode=None,debug=False):
 code=(D/'closure.inc').read_text()
 if debug:
  code=replace(code,'  // CHECK-REPLAY','''  ll gg,rr;fullGEi(pick.p,gg,rr);
  if(g!=gg||r!=rr||cost!=fullCost(pick.p))abort();
  int inv[505];for(int i=0;i<N;i++)inv[pick.p[i]]=i;
  for(int x=0;x<N;x++)for(int y:succ[x])if(inv[x]>=inv[y])abort();''')
  code=replace(code,'u=link[u];if(u==N)return false;','u=link[u];if(u==N)abort();')
  code=replace(code,'if(link[u]!=N)return false;', 'if(link[u]!=N)abort();')
 z=replace(z,'struct Filter{',code+'\nstruct Filter{')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n collect0.init('+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,'  extension=recovery/invT;\n  Move m;', '''  if(soft&&fraction>=collect0.start&&!(iters&(collect0.stride-1)))
   accepted+=collect0.observe(s,win,price,pressure,1./invT,fraction);
  extension=recovery/invT;
  Move m;''')
 return z.replace('limitR=.50;','limitR=.34;')
if __name__=='__main__':
 from crossing import audit
 from cpu import cpumany
 p={'closure':kagu(),'closureN':corrected(source(),1)}
 if len(sys.argv)>1:
  cpumany({k:closure(v)for k,v in p.items()})
  many({k+'Aud':audit(replace(closure(v,None,True),'struct Filter{','static int debt=0;\nstruct Filter{'))for k,v in p.items()})
 else:print([len(closure(v,None,True))for v in p.values()])
