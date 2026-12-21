from pathlib import Path
import sys,hashlib
D=Path(__file__).parent
base=(D/'original.cpp').read_text()
assert hashlib.sha256(base.encode()).hexdigest()=="88a7f070c22b02307e79d57655c51cb0e4f6a9bca57f2e222dd7113c1e04bbaa"
def substitute(src,old,new):
 assert src.count(old)==1,old
 return src.replace(old,new)
def build(name,extra=''):
 s=base
 code=(D/'gen.inc').read_text()
 s=substitute(s,'static Trellis net;','static Trellis net;\n'+code)
 s=substitute(s,'if(mainPass&&shortlist)net.save(s,frac);','if(mainPass&&shortlist)film.sample(s,win,frac,iters);')
 s=substitute(s,'if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));','''double a=BEST_F;
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
    film.dp=100.*(exp(BEST_F)-exp(a))/max(U,1.);a=BEST_F;''')
 s=substitute(s,'w.apply(cur,rng,TL*.98);','''w.apply(cur,rng,TL*.98);
    film.band=100.*(exp(BEST_F)-exp(a))/max(U,1.);''')
 s=substitute(s,'fputs(buf.c_str(),stdout);','fputs(buf.c_str(),stdout);film.print();')
 if extra:
  ctx=dict(s=s,D=D,sub=substitute)
  exec((D/extra).read_text(),ctx)
  s=ctx['s']
 trellis=base[base.index('struct Trellis{'):base.index('static Trellis net;')]
 assert trellis in s
 (D/(name+'.cpp')).write_text(s)
if __name__=='__main__':build(*sys.argv[1:])
