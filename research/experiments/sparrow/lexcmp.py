import subprocess as sp,sys,re,ast
from pathlib import Path
b=Path('bin/sparrow')
sys.path.insert(0,'research/experiments/v36')
from packseq import tokens


def lex(p,inv):
 x=sp.check_output(['g++-16','-std=c++23','-E','-P',p]).decode()
 row=tokens(x[x.index('struct RNG'):])
 return [inv.get(y,y) for y in row]
for h in sys.argv[1:]:
 a=lex(b/(h+'.cpp'),{})
 p=b/(h+'_min.cpp')
 inv={v:k for k,v in ast.literal_eval(p.with_suffix('.map').read_text()).items()}
 v=lex(p,inv)
 if a!=v:
  i=next(i for i in range(len(a))if i>=len(v)or a[i]!=v[i])
  print(i,a[i-4:i+4],v[i-4:i+4])
 assert a==v
 print(h,len(a),'preprocessed tokens matched after restoring names')
