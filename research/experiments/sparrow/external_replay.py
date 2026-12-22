from scale_tools import *
from scale_check import store,write_table
from workshop import sp,os,trial
from reported import tally
import re
def entries():
 groups=[]
 archive={}
 for f in ('meridian','kestrel915','oriel915'):
  rev=f=='oriel915'
  path=Path('research/experiments')/f/('runs.tsv'if rev else 'official.tsv')
  for rec in csv.reader(open(path),delimiter='\t'):
   if rec[0]=='version':continue
   n,sid=rec[:2]if rev else rec[:2][::-1]
   if int(sid)>403014796:continue
   path=Path('versions/compact',n+'.cpp')
   assert hashlib.sha256(path.read_bytes()).hexdigest()==rec[-1]
   z=path.read_text()
   assert not re.search(r'\b(system|exec|fopen|popen|freopen|CreateProcess|unlink|socket|fork|spawn|open)\s*\(',z),n
   assert re.findall('"ROUTE_RNG","([^"]+)"',z)==['12345']
   assert re.findall('"ROUTE_TL","([^"]+)"',z)==['4.84' if rev else '4.75']
   assert n not in names and n not in archive
   archive[n]=dict(family=f,program=n,id=sid,tag=n if rev else n+'_g23',display=rec[2],hash=rec[-1],tl=4.84 if rev else 4.75)
 assert len(archive)==31
 return archive
tag='externalBay'
def arm(n):return 'review_'+n
def audit(h):
 r=defaultdict(dict)
 for row in csv.DictReader(open('research/results/official_results.csv')):
  x=r[row['version']];i=int(row['test'])
  if i in x:assert x[i]==row['points']
  x[i]=row['points']
 for n,item in h.items():
  j=r[item['tag']]
  assert sorted(j)==list(range(1,26)),n
  tally([j[k]for k in sorted(j)],item['display'])
 print('Matched',25*len(h),'individual scores,',len(h),'sources and displayed totals.')
def build(h):
 jobs=[]
 for n,row in h.items():
  p=b/(arm(n)+'.cpp')
  z=Path('versions/compact',n+'.cpp').read_bytes()
  if p.exists():assert p.read_bytes()==z
  else:
   with p.open('xb')as f:f.write(z)
  t=p.with_suffix('')
  if not t.exists()or t.stat().st_mtime<p.stat().st_mtime:jobs.append(arm(n))
 for j in range(0,len(jobs),7):
  sp.run(['bash',d/'compile.sh',*jobs[j:j+7]],check=True)
  print('Compiled',min(j+7,len(jobs)),'of',len(jobs),flush=True)
def run(h):
 arms=[arm(n)+('@'+str(round(3.39*r['tl']/4.75,6))if r['tl']!=4.75 else '')for n,r in h.items()]
 trial(tag,'bayfield',0,arms,3.39,12345)
def predict_all(h):
 data,meta=inputs()
 saved={p:g for (_,p),g in data.items()}
 new=read([tag])
 assert len(new)==25
 m={}
 for t,p in new:
  assert int(new[t,p]['dunlin_min']['budget'])==meta[p]['budget']
  assert hashlib.sha256((b/'bayfield'/(p+'.in')).read_bytes()).hexdigest()==meta[p]['sha']
  m[t,p]={**saved[p],**new[t,p]}
 X=variables(m,meta,[arm(n)for n in h],dev+val)
 fit=json.load(open(d/'scale95_frozen.json'))['fit']
 methods=['joint','mean','raw_on_record','raw','progress','wins']
 q={n:{a:predict(X[arm(n)],fit[a])for a in methods}for n in h}
 store('external_forecasts.json',q)
 print('Saved',len(q),'predictions with the frozen coefficients.')
def test(h):
 audit(h)
 q=json.load(open(d/'external_forecasts.json'))
 rows=[dict(program=n,submission=v['id'],series=v['family'],actual=float(v['display']),**q[n])for n,v in h.items()]
 data=[]
 for grp,r in [('all',rows),('meridian',[u for u in rows if u['series']=='meridian'])]:
  print('Subset',grp,len(r),'MAE bias RMSE r rho pairs wide top-half top-quarter gain')
  for key in sorted(next(iter(q.values()))):
   mm=rank_metrics([u[key]for u in r],[u['actual']for u in r])
   data.append(dict(series=grp,method=key,**mm))
   print(key,*('%+.3f'%v for v in mm.values()))
  t=sorted(r,key=lambda v:-v['joint'])
  print('Top quarter',[(a['program'],a['actual'])for a in t[:(len(r)+3)//4]])
 write_table('external_test.csv',rows);write_table('external_metrics.csv',data)
if __name__=='__main__':
 h=entries();f=sys.argv[1]
 if f=='audit':audit(h)
 if f=='run':build(h);run(h);predict_all(h)
 if f=='test':test(h)
