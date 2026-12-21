"""Compare native compile work between screens. Always use the same
language settings and optimized header defaults. The machine and GCC
version differ from Codeforces. Times indicate relative local work."""
from pathlib import Path
import concurrent.futures as cf,subprocess as sp,sys,re,os,time
d=Path(__file__).parent
b=Path('bin/sparrow')
def lean(z,style):
 assert z.count('#pragma GCC optimize("O3")')==1
 old='#pragma GCC optimize("O3")'
 if style=='all2':return z.replace(old,'#pragma GCC optimize("O2")')
 if style=='body':
  z=z.replace(old,'#pragma GCC optimize("O1")')
  z=z.replace('struct State{',old+'\nstruct State{')
  z=z.replace('struct Band{','#pragma GCC optimize("O1")\nstruct Band{')
  return z
 if style=='limit':
  for tag in ['static void anneal(','static bool chainStep(','static void polish(','struct Band{','int main(){']:
   assert z.count(tag)==1
   if tag=='struct Band{':z=z.replace(tag,'#pragma GCC optimize("O1")\n'+tag)
   elif tag not in ['static void polish(','int main(){']:z=z.replace(tag,'__attribute__((noinline)) '+tag)
  return z.replace('#define CW __attribute__((__optimize__("O1")','#define CW __attribute__((__optimize__("O0")')
 raise ValueError(style)
def profile():
 for k in ('all2','body','limit'):
  (b/('cc_'+k+'.cpp')).write_text(lean((b/'sora.cpp').read_text(),k))
 catalog=['sora','petrel','vireo','plume','cc_all2','cc_body','cc_limit']
 def build(label):
  log=b/(label+'.cctimes')
  before=time.monotonic()
  with log.open('w')as f:
   job=sp.run(['g++-16','-std=c++23','-O2','-march=native','-ftime-report','-c',b/(label+'.cpp'),'-o',b/(label+'.ccobj')],stderr=f)
  print('profile',label,job.returncode,round(time.monotonic()-before,3),flush=True)
 with cf.ThreadPoolExecutor(7)as pool:list(pool.map(build,catalog))
def show():
 for p in sorted(b.glob('*.cctimes')):
  x=p.read_text()
  total=next((l.strip() for l in x.splitlines() if l.startswith(' TOTAL')),None)
  if not total:print(p.name,'no total',x[:102]);continue
  lines=[]
  for l in x.splitlines():
   m=re.match(r'^ (.+?)\s+:\s+(\d+\.\d+)\s+\(',l)
   if m and 'phase 'not in m[1]:lines.append((float(m[2]),m[1]))
  print('%-11s'%p.stem,*total.split()[2:],*['%s=%s'%(s,v)for v,s in sorted(lines,reverse=True)[:5]])
if __name__=='__main__':
 if 'compare'in sys.argv:profile()
 show()
