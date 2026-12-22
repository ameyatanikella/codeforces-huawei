from pathlib import Path
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import re,subprocess as sp,hashlib,os,random
root=Path('bin/freeprefix')
d=Path('research/experiments/freeprefix')
v=Path('versions/compact/reservoir.cpp').read_bytes()
assert hashlib.sha256(v).hexdigest()==(d/'reservoir.lock').read_text().strip()
print('CRLF',len(v)+v.count(b'\n')-v.count(b'\r\n'),flush=True)
assert len(v)+v.count(b'\n')<=65536
cases=list(sorted(Path('research/tests/ex').glob('*.in')))+list(sorted(Path('bin/cf_local/cases/s1217a').glob('p*_s00_*.in')))
cases+=list(Path('bin/cf_local/cases/s1217a').glob('p24_s01*.in'))
cases+=sorted(f for f in Path('bin/cf_local/cases/contrast100').glob('p*.in') if f.name[:3] in ('p07','p13'))
# Check the width and state ceilings without relying on the generator.
def stress(width):
 n=width
 rand=random.Random(7018+n)
 f=root/('all'+str(n)+'.in')
 with f.open('w') as o:
  print(n,200,10**9,file=o)
  for i in range(n):print(20,rand.randrange(400),rand.randrange(400),11,file=o)
  for a in [101,2]:
   for i in range(n):print(*[rand.randrange(a) for j in range(n)],file=o)
  print(0,file=o)
  for i in range(n):print(1,n,file=o)
 return f
cases.extend(stress(i)for i in [16,20,21,22,25,26,27,28,29])
def build(cfg):
 name,path,flags=cfg
 s=Path(path).read_text()
 extra=[]
 if 'parity' in name:
  k='#else\nstatic double elapsed(){'
  assert s.count(k)==1
  s=s.replace(k,k+'static long long tick=0;return .00029*(++tick);')
 if name=='trace':
  a=s.index('static void exactWindowDP')
  b=s.index('int main(){',a)
  block=s[a:b].replace('if(maxC>28)return;', 'if(maxC>28){fprintf(stderr,"skip ");return;}')
  block=block.replace('nxtL.resize(BEAM_W);', 'fprintf(stderr,"prune ");nxtL.resize(BEAM_W);')
  block=block.replace('  considerRoute(s,p);','  if(!validOrder(p))abort();fprintf(stderr,"complete ");considerRoute(s,p);')
  s=s[:a]+block+s[b:]
  s=s.replace('else exactWindowDP(cur,min(TL*.25,elapsed()+.45));','else exactWindowDP(cur,elapsed()+4);return 0;')
 f=root/(name+'.cpp');f.write_text(s)
 with (d/(name+'.build')).open('w') as o:
  sp.run(['clang++','-std=c++23','-march=native',*flags,f,'-o',root/name],stderr=o,check=True)
src='research/sources/former_names/solver_reservoir.cpp'
pack='versions/compact/reservoir.cpp'
with ThreadPoolExecutor(5) as p:
 list(p.map(build,[('parity0',src,['-O3']),('parity1',pack,['-O3']),('reservoir',pack,['-O3']),('trace',src,['-O3']),('san',pack,['-O2','-fsanitize=address,undefined','-fno-sanitize-recover=all'])]))
def run(f):
 out=[]
 for name in ['parity0','parity1','san']:
  dest=root/(name+f.stem+'.out')
  with f.open('rb') as inp,dest.open('wb') as o:
   sp.run([root/name],stdin=inp,stdout=o,check=True,timeout=25,env=dict(os.environ,ROUTE_TL='.50'))
  score=sp.check_output(['bin/scorer',f,dest],text=True)
  assert score.startswith('valid: yes'),(name,f,score)
  out.append(dest.read_bytes())
 assert out[0]==out[1],f
 if f.name.startswith('all') or f.name[:3] in ('p07','p13','p24'):
  r=sp.run([root/'trace'],stdin=f.open('rb'),stderr=sp.PIPE,check=True,timeout=20,text=True).stderr
  print(f.stem,'skip',r.count('skip'),'prune',r.count('prune'),'complete',r.count('complete'),flush=True)
  if f.stem.startswith('all'):
   if f.stem=='all29':assert 'skip' in r
   else:assert 'prune' in r and 'complete' in r
 return 1
with ThreadPoolExecutor(5) as p:print(sum(p.map(run,cases)),'pairs identical and sanitizer outputs valid')
