import sys,os,random,csv,subprocess as sp,concurrent.futures as cf,collections,statistics as st,hashlib,time
from pathlib import Path
b=Path('bin/sparrow')
d=Path(__file__).parent
name=sys.argv[1]
a=b/(name+'.cpp');p=b/(name+'_min.cpp')
print(name,'CRLF',len(p.read_bytes())+p.read_bytes().count(b'\n'),hashlib.sha256(p.read_bytes()).hexdigest(),flush=True)
assert len(p.read_bytes())+p.read_bytes().count(b'\n')<=65536
def fp(x):
 h=0
 for c in ''.join(x.split()):h=(h*31+ord(c))%(2**32)
 return h
print('source id',fp(p.read_text()))
def text(x):
 return sp.check_output(['otool','-t',x]).split(b'\n',1)[1]
if text(a.with_suffix(''))!=text(p.with_suffix('')):
 print('disassembly mismatch',flush=True)
 # Compare after undoing the optional identifier map
 import ast,re
 def body(f):
  z=sp.check_output(['g++-16','-std=c++23','-E','-P',f]).decode()
  return z[z.index('struct RNG'):] if 'struct RNG' in z else z[z.index('struct RNG'):]
 # Restore tokens, keeping exponents such as the e6 in 1.e6 intact.
 # Whitespace deletion alone would also miss distinct tokens like + + vs ++.
 sys.path.insert(0,'research/experiments/v36')
 from packseq import tokens
 def undo(x):
  inv={}
  if p.with_suffix('.map').exists():
   names=ast.literal_eval(p.with_suffix('.map').read_text())
   inv={v:k for k,v in names.items()}
   assert len(inv)==len(names)
  return tuple(inv.get(y,y) for y in tokens(x))
 assert tuple(tokens(body(a)))==undo(body(p))
 print('restored C++ tokens matched',flush=True)
else:print('machine code matched',flush=True)
def run(c):
 i,j=c
 out=b/(name+'_test'+str(i)+'.out')
 with j.open()as inp,out.open('w') as ans:
  q=sp.run([p.with_suffix('')],stdin=inp,stdout=ans,env=dict(os.environ,ROUTE_TL='.15'),timeout=4)
 r=sp.run(['bin/scorer',j,out],capture_output=True)
 if q.returncode or r.returncode:print('FAIL',j,q.returncode,r.stdout);return False
 return True
cases=sorted(Path('research/tests/ex').glob('*.in'))+sorted((b/'broad').glob('*_s02_*.in'))+sorted(Path('research/tests/tests').glob('*.in'))+sorted(Path('research/tests/tests_fp').glob('*.in'))[:12]
with cf.ThreadPoolExecutor(6)as pool:res=list(pool.map(run,enumerate(cases)))
print('smoke',sum(res),'/',len(cases),flush=True)
assert all(res)
j=next((b/'broad').glob('p01_s02*in'))
out=b/(name+'_full.out')
with j.open() as inp,out.open('w')as ans:
 import resource
 start=time.monotonic()
 q=sp.run([p.with_suffix('')],stdin=inp,stdout=ans,stderr=sp.PIPE,check=True,timeout=12)
print('run',time.monotonic()-start,flush=True)
print(sp.check_output(['bin/scorer',j,out]).decode().strip())
dst=Path('versions/compact')/a.name
un=Path('research/sources/former_names')/('solver_'+a.name)
for f,src in [(un,a),(dst,p)]:
 if f.exists():assert f.read_bytes()==src.read_bytes()
 else:f.write_bytes(src.read_bytes())
