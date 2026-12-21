"""Append one deadline-bounded pass to original v38 after its previous last move."""
from front import base,here,root,change
from replay import stage
from band import beam
from build import solve
import sys
def make(mode,r):
    # Only the extra sweep protects the reference prefix. Preserve the
    # trajectory, time allocation, and all choices of the earlier search.
    s=beam(base)
    s=change(s,'if(i==k&&tail.a==suffix.a&&tail.b==suffix.b)fit=low+2.;','if(guard&&i==k&&tail.a==suffix.a&&tail.b==suffix.b)fit=low+2.;')
    s=change(s,' int width=244',' bool guard=false;\n int width=244')
    sweep='''   fill_n(b.brk,N,1);
   for(int z=0;elapsed()<TL;z++){
    int n=min(N,46+rng.range(32)),off=rng.range(n/2);
    for(int i=-off;i<N&&elapsed()<TL;i+=n*2/3){
     int l=clamp(i,0,N-n);
     b.scan(s,rng,l,l+n,(z&1),TL);
     if(l+n==N)break;
    }
   }''' if mode<6 else '   b.apply(s,rng,TL);'
    settings='b.fee=.38;b.noise=.085;b.cap=4;' if mode==4 else ''
    end='''  // Search only the time left over after both original polishing passes.
  // The starting order stays available if no legal improvement is found.
  if(N>=50&&!BEST.p.empty()&&elapsed()+.0005<TL){
   s=BEST;
   auto&b=lastBand;
   b.guard=true;b.width=WIDTH;b.degree=9;SETTINGS
SWEEP
  }
'''
    end=end.replace('WIDTH',str(r)).replace('SETTINGS',settings).replace('SWEEP',sweep)
    s=change(s,'if(guard&&i==k&&tail.a==suffix.a&&tail.b==suffix.b)fit=low+2.;','''if(guard){
      if(i==k&&tail.a==suffix.a&&tail.b==suffix.b)fit=low+2.;
      else fit=min(fit,low+1.34);
     }''')
    s=change(s,'  {\n   double cutoff=.82;', '  static Band lastBand;\n  {\n   double cutoff=.82;')
    s=change(s,'    static Band w;\n    w.apply(', '    lastBand.apply(')
    s=change(s,' }\n const vector<int>&out=BEST',end+' }\n const vector<int>&out=BEST')
    s=s.replace('Routing v38.', 'Routing v42b.')
    return s
if __name__=='__main__':
    s=make(*map(int,sys.argv[1:]))
    (stage/'tail_readable.cpp').write_text(s)
    p=solve(s,goal=64400)
    assert len(p.encode())+p.count('\n')<=65536
    (stage/'tail.cpp').write_text(p)
