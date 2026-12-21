from build import *
from hawk import hawk
import os,subprocess as sp
if len(sys.argv)==1:
 code=(d/'balance.inc').read_text()
 hook='''WindowPenalty w;fill_n(w.multiplier,N,4);w.init(cur);
 int ntest=0;balance.mode=32769;
 for(int rep=0;rep<2800;rep++){
  int n=1+rng.range(8);
  int x=4+rng.range(N/3-14),y=2*N/3+rng.range(N/3-14);
  int Y=(rep&1)?x-1-rng.range(min(x,64)):x+n+1+rng.range(min(y-x-n-2,64));
  int X=(rep&2)?y-1-rng.range(min(y-x-n-2,64)):y+n+1+rng.range(min(N-y-n,64));
  Move p,q;p.a=x;p.b=x+n;p.c=X-1;
  q.a=Y;q.b=y;q.c=y+n-1;
  deltaBlock(cur,p);deltaBlock(cur,q);
  if(balance.pair(cur,w,p,q,n,-1.e12,1.,0.))abort();
 }
 fprintf(stderr,"%lld",balance.pairable);'''
 (b/'balancecheck.cpp').write_text(probe(hawk(),code,hook))
else:
 tot=0
 for f in sorted((b/'broad').glob('p*_s00_*.in')):
  env=dict(os.environ,START=str(b/'broad1'/(f.stem+'_spinnaker.out')))
  p=sp.run([b/'balancecheck'],env=env,stdin=f.open(),capture_output=True)
  if p.returncode:raise ValueError(f,p.stderr[:230])
  tot+=int(p.stderr)
 print('transfer check',tot,flush=True)
