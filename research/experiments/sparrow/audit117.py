"""Check immutable solver IDs, test IDs, byte hashes and the exact judge
totals. Independently score every output behind the latest release panels."""
from pathlib import Path
import sys,hashlib,subprocess as sp,json,csv,statistics as st
from collections import Counter,defaultdict
from concurrent.futures import ThreadPoolExecutor
from decimal import Decimal
from reported import tally
d=Path(__file__).parent
b=Path('bin/sparrow')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def rows(p):
 with p.open()as f:return list(csv.DictReader(f))
def registry():
 archive=defaultdict(dict)
 for r in rows(Path('research/results/official_results.csv')):
  i=int(r['test']);v=r['version']
  if i in archive[v]:assert archive[v][i]==r
  archive[v][i]=r
 count=0
 tests=set(range(1,26));scores={}
 for h in (d/'runs.tsv').read_text().splitlines()[:117]:
  sid,name,score,ms,mem,digest=h.split()
  assert sid not in scores and name not in scores
  a=Path('versions/compact',name+'.cpp');q=b/(name+'_min.cpp')
  assert sha(a)==sha(q)==digest and (b/(name+'_min')).stat().st_mtime>=q.stat().st_mtime
  f=rows(d/(sid+'.csv'))
  assert [int(r['test'])for r in f]==list(range(1,26)) and len(f)==25
  assert max(int(x['time_ms'])for x in f)==int(ms) and max(int(x['mem_mb'])for x in f)==int(mem)
  key=name+'_g23'
  assert set(archive[key])==tests
  for r in f:
   assert r['version']==key
   assert all(Decimal(r[x])==Decimal(archive[key][int(r['test'])][x])for x in ('points','mem_mb','time_ms'))
  scores[name]=score
  assert tally([x['points']for x in f],score)==Decimal(score)
  count+=len(f)
 assert len(scores)==117
 print('117 release and compact-source hashes and build timestamp order checked,',count,'protocol rows matched by explicit test number. Displayed totals verified.',flush=True)
 anchors={}
 for name in ('dunlin','kagu','kagu_repeat402987961','longspur','koel','bluejay'):
  j=archive[name+'_g23'];assert set(j)==tests
  anchors[name]={i:Decimal(j[i]['points']) for i in sorted(tests)}
 assert tally(anchors['kagu_repeat402987961'].values(),'913.524')==Decimal('913.524')
 for name in ('longspur','koel','bluejay'):
  for k in list(anchors)[:3]:
   z=[anchors[name][i]-anchors[k][i]for i in tests]
   print('Judge',name,k,'raw sum %+.6f'%sum(z),'WLT',sum(t>0 for t in z),sum(t<0 for t in z),sum(t==0 for t in z))
def verify(job):
 p,q,r=job
 a=sp.check_output(['bin/scorer',p,q],text=True).split()
 assert a[:2]==['valid:','yes']
 for n,j in [('cost',3),('budget',5),('gain',7),('risk',9),('points',-1)]:
  assert Decimal(r[n])==Decimal(a[j]),(p,q,n,r[n],a[j])
 return 1
def local():
 hashes=set();matched=verified=0
 for tag,dir0,seed,arms in [('sunpathNew0','ascent',0,10),('sunpathNew1','gully',2,10),('roseDiverse0','clearing',2,11),('roseDiverse1','gully',0,11)]:
  manifest=json.loads((b/dir0/'manifest.json').read_text())['cases']
  cases={r['id']:r for r in manifest if r['sibling']==seed}
  assert len(cases)==25
  table=defaultdict(dict);jobs=[]
  data=rows(d/(tag+'.csv'))
  for r in data:
   key=r['case'];name=r['name']
   assert name not in table[key]
   table[key][name]=r;assert int(r['budget'])==cases[key]['budget']
   p=b/dir0/(key+'.in');q=b/tag/(key+'_'+name+'.out')
   jobs.append((p,q,r))
  assert len(table)==25 and set(table)==set(cases)
  labels=set.intersection(*(set(g)for g in table.values()))
  assert len(labels)==arms and len(data)==25*arms
  for k,r in cases.items():
   sig=sha(b/dir0/(k+'.in'));assert sig==r['sha']and sig not in hashes
   hashes.add(sig)
  for name in ('longspur_min','koel_min','bluejay_min'):
   if name not in labels:continue
   for anchor in ('kagu_min','dunlin_min'):
    u=[]
    for a in ('',':r','mean'):
     diff=[Decimal(r[name]['points'])-(st.mean([Decimal(r[anchor+t]['points'])for t in ('',':r')])if a=='mean'else Decimal(r[anchor+a]['points']))for r in table.values()]
     u.append('%+.4f %d/%d/%d'%(sum(diff),sum(x>0 for x in diff),sum(x<0 for x in diff),sum(x==0 for x in diff)))
    print(tag,name,anchor,*u)
  with ThreadPoolExecutor(7)as pool:n=sum(pool.map(verify,jobs))
  matched+=len(data);verified+=n
  print(tag,len(hashes),n,'checked. Times %.3f %.3f %.3f'%(min(float(r['time'])for r in data),st.median(float(r['time'])for r in data),max(float(r['time'])for r in data)),flush=True)
 assert matched==verified==1050 and len(hashes)==100
 print('Local totals from original external scorer agree on',verified,'output files.',flush=True)
if __name__=='__main__':
 registry()
 if len(sys.argv)==1:local()
