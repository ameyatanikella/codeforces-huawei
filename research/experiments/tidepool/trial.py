from pathlib import Path
import json,csv,subprocess,hashlib,statistics as st
import sys
from collections import defaultdict
from shortlist import best
from compare_seeds import rows
from qualify import run
from newfour import seeds
d=Path(__file__).parent;b=Path('bin/stride')
def test():
 extra=best('draws','drawsref')
 names=['bollard']+([extra]if extra else[])
 print('New seeds',seeds,'frozen choices',names,flush=True)
 subprocess.run(['python3',d.parent/'landfall/sealgen.py','helix100','937850971213'],check=True)
 path=b/'helix100/manifest.json'
 (d/path.parent.name).with_suffix('.json').write_bytes(path.read_bytes())
 z=json.loads(path.read_text())['cases']
 prior={r['sha']for p in d.glob('*50.json')for r in json.loads(p.read_text())['cases']}
 assert len(z)==len({r['sha']for r in z}-prior)==100
 args=['tempo:temporelease-cpu','eddy:eddyfinal-cpu','spinnaker:spinnakerfinal-cpu',*[n+':'+n+'-cpu'for n in names]]
 subprocess.run(['python3',d/'newfour.py','helixtrial','helix100','2.0',*args],check=True)
 subprocess.run(['python3',d/'audit.py','helixtrial'],check=True)
def summarize():
 z=json.loads((d/'helix100.json').read_text())['cases']
 results=rows('helixtrial')
 assert len(z)==100 and all(len(a)==400 for a in results.values())
 hashes=(b/'helixtrial/cmd.txt').read_text().splitlines()
 assert hashes[0].split()[3]=='2.0'
 def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
 for inp in z:assert sha(b/'helix100'/(inp['id']+'.in'))==inp['sha']
 for arg in hashes[0].split()[4:]:
  a,name=arg.split(':');assert a+' '+sha(b/name)in hashes
 summary={}
 with(d/'helix_edges.csv').open('w',newline='')as h:
  w=csv.writer(h);w.writerow(['variant','reference','case','profile','mean','worst','delta','minimum_delta',*seeds])
  for name in sorted(results):
   for ref in ('eddy','tempo','spinnaker'):
    if name==ref:continue
    g=defaultdict(list)
    for v in z:
     x,y=[[results[arm][v['id'],s]for s in seeds]for arm in(name,ref)]
     assert min(x+y)>0
     d0=[st.mean(x),min(x),st.mean(x)-st.mean(y),min(x)-min(y),*[a-b for a,b in zip(x,y)]]
     g[v['profile']].append(d0)
     w.writerow([name,ref,v['id'],v['profile'],*d0])
    assert len(g)==25 and all(len(u)==4 for u in g.values())
    pairs=[list(map(st.mean,zip(*q))) for q in g.values()]
    val=list(map(sum,zip(*pairs)))
    ds=[p[2]for p in pairs];err=2.064*5*st.stdev(ds)
    summary[name,ref]=[round(a,6)for a in [*val,val[2]-err,val[2]+err,val[2]-max(ds),sum(v>1e-7 for v in ds),sum(v< -1e-7 for v in ds)]]
 with(d/'heldout.csv').open('w',newline='')as h:
  w=csv.writer(h);w.writerow(['arm','control','mean25','min25','delta25','worst_delta25',*seeds,'lo','hi','min_omit_one','wins','losses'])
  for (a,u),v in summary.items():
   w.writerow([a,u,*v]);print(a,u,*v,flush=True)
 def accepted(n):
  a=summary[n,'eddy'];t=summary[n,'tempo']
  return min(a[2],a[3],t[2],t[3])>0 and sum(y>0 for y in a[4:8])>=3 and sum(y>0 for y in t[4:8])>=3
 choices=[n for n in results if n not in {'eddy','tempo','spinnaker'}and accepted(n)]
 print('validated',choices,flush=True)
 if choices and 'prepare' in sys.argv:
  run(max(choices,key=lambda n:summary[n,'eddy'][2]))
if __name__=='__main__':
 if 'test'in sys.argv:test()
 summarize()
