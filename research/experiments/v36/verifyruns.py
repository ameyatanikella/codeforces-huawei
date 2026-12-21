"""Cross-check raw paired experiments using the supplied scorer and recorded hashes.
Run as python3 verifyruns.py RESULT[,stress_seed] ... from research/experiments/v36.
Same command applies to an extracted evidence tree after rebuilding D/score and inputs.
"""
import sys,subprocess,os,csv,hashlib,statistics,collections as co,concurrent.futures as cf
from pathlib import Path
from decimal import Decimal
D=Path(os.environ['D']).resolve()
def run(spec):
 group,_,seed=spec.partition(',')
 root=Path(os.environ.get('ORDERS',D))/group
 rows=list(csv.DictReader(open(group+'.csv')))
 assert rows,group
 panels=set();tasks=[];fs={};case=co.defaultdict(dict);sums=co.defaultdict(Decimal);seen=set()
 for r in rows:
  k=r['file'];a=r['arm']
  path=D/k.split('_')[0]/(k+'.in')
  if k not in fs:
   if k.startswith('shh_'):path=Path('../research_v20/bench_shadow_holdout')/(k+'.in')
   elif not path.is_file():
    found=[p for f in ('axes','world')for p in (D/(f+seed)).glob('*/'+k+'.in')]
    assert len(found)==1,(k,found)
    path=found[0]
   assert path.is_file(),(group,k,path)
   fs[k]=path
  assert (a,k) not in seen;seen.add((a,k));case[k][a]=r
  sums[a]+=Decimal(r['points'])
  tasks.append((r,root/(k+'_'+a+'.out'),fs[k]))
 arms=set(sums)
 assert {'v20','v27b'}<=arms
 assert all(set(q)==arms for q in case.values())
 def check(data):
  r,out,src=data
  assert hashlib.sha256(out.read_bytes()).hexdigest()==r['sha256'],(group,out)
  data=subprocess.run([D/'score',src,out],capture_output=True,text=True,timeout=15)
  fields=dict(x.split(': ',1)for x in data.stdout.splitlines()if ': 'in x)
  good=fields.get('valid')=='yes'
  runtime=float(r['time'])<5 and float(r['rss'])<=256
  ok=good and runtime and r['exit']=='0' and not data.returncode
  assert int(ok)==int(r['valid']),(group,out,r,fields,runtime)
  if good:
   assert r['cost']+' / '+r['B']==fields['cost'] and r['G']==fields['gain'] and r['E']==fields['risk'],(group,out,r,fields)
  assert Decimal(r['points'])==Decimal(fields['points'] if ok else 0),(r,fields)
  return int(good),int(ok)
 with cf.ThreadPoolExecutor(max_workers=min(8,int(os.getenv('WORKERS',5))))as worker:
  detail=list(worker.map(check,tasks))
 print(group,len(case),'cases,',len(arms),'arms,',len(rows),'hashes and scores checked,',sum(v for v,k in detail),'feasible,',sum(k for v,k in detail),'timely and feasible.')
 for a in sorted(arms):
  items=[x[a] for x in case.values()]
  mx=lambda k:max(float(x[k])for x in items)
  print(a,'per25',format(sums[a]*25/len(case),'.9f'),'max wall, cpu, RSS',*[mx(u)for u in ('time','cpu','rss')])
 if os.environ.get('STRICT','1')!='0':assert all(k for v,k in detail)
 manifest='\n'.join(f'{hashlib.sha256(q.read_bytes()).hexdigest()}  {k}.in'for k,q in sorted(fs.items()))+'\n'
 if Path(group+'.inputs').exists():assert Path(group+'.inputs').read_text()==manifest
 else:Path(group+'.inputs').write_text(manifest)
for arg in sys.argv[1:]:run(arg)
