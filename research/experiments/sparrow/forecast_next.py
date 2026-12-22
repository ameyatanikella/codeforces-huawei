"""Make the two comparable measurements for a new release *before*
submitting it. Keep older references fixed for the rank calculation.
All decisions use generated examples, never private test identities."""
from scale_tools import *
from scale_check import store,write_table
from isowork import isolate
from workshop import trial,sp,os,save
import re
panels=[('L','lagoon',7109947),('M','mesa',7092814)]
def identity(p):
 return hashlib.sha256(p.read_bytes()).hexdigest()
def prepare(group):
 jobs=[]
 for n in group:
  assert n not in names and n.isalnum()
  a=Path('versions/compact',n+'.cpp');q=b/(n+'_min.cpp')
  assert identity(a)==identity(q)
  assert q.with_suffix('').stat().st_mtime>=q.stat().st_mtime
  assert re.findall(r'"ROUTE_RNG","([^"]*)"',a.read_text())==['12345']
  assert re.findall(r'"ROUTE_TL","([^"]*)"',a.read_text())==['4.75']
  k='equal_'+n
  sol=isolate(n);save(k,sol)
  exe=b/k
  if not exe.is_file()or exe.stat().st_mtime<exe.with_suffix('.cpp').stat().st_mtime:jobs.append(k)
 if jobs:sp.run(['bash',d/'compile.sh',*jobs],check=True)
def blueprint(flag):
 records={c['id']:c for c in json.load(open(b/('lagoon'if flag=='L'else'mesa')/'manifest.json'))['cases']if c['sibling']==2}
 j={k:int(n)for k,n in (t.split()for t in (b/('equal'+flag+'.plan')).read_text().splitlines())}
 assert set(j)==set(records)
 return records,j
def gather_steps(group,tag):
 # The first 41 are exactly the historical reference programs.
 fitted=names[22:63]
 r=defaultdict(list)
 for f,folder,_ in panels:
  ref=read(['equal'+f])
  base={p:g for (_,p),g in ref.items()}
  meta,steps=blueprint(f)
  added=read([tag+f])
  assert {c for _,c in added}==set(base)==set(steps)
  for (_,c),g in added.items():
   assert identity(b/folder/(c+'.in'))==meta[c]['sha']
   pool=[float(base[c]['equal_'+k]['points'])for k in fitted]
   for n in group+['dunlin','kagu']:
    t='equal_'+n
    assert int(g[t]['budget'])==int(base[c]['equal_'+fitted[0]]['budget'])==meta[c]['budget']
    log=(b/(tag+f)/(c+'_'+t+'.log')).read_text()
    budget=int(next(line.split()[3]for line in log.splitlines()if line.startswith('observe ')))
    assert budget==steps[c],(n,budget,steps[c])
    x=float(g[t]['points'])
    r[n].append(st.mean(float(x>z)+.5*(x==z)for z in pool))
 assert all(len(v)==50 for v in r.values())
 return {k:dict(case_rank=st.mean(v))for k,v in r.items()}
def gather_timed(group,tag):
 stand,meta=inputs()
 baseline={p:g for (_,p),g in stand.items()}
 observed=read([tag+'B'])
 assert set(baseline)=={p for _,p in observed}
 merged={}
 for (t,p),g in observed.items():
  assert identity(b/'bayfield'/(p+'.in'))==meta[p]['sha']
  assert int(g['dunlin_min']['budget'])==meta[p]['budget']
  merged[t,p]={**baseline[p],**g}
 return observed,variables(merged,meta,[n+'_min'for n in group],dev+val)
def infer(group,tag):
 fixed=gather_steps(group,tag)
 obs,timed=gather_timed(group,tag)
 fit=json.load(open(d/'scale95_frozen.json'))
 primary=fit['rule']
 estimate=fit['fit'][primary]
 steps=json.load(open(d/'steps_fixed.json'))['case_rank']
 rows=[]
 for n in group:
  arm=n+'_min';a=timed[arm];t=predict(a,estimate);c=predict(a,fit['fit']['joint']);m=predict(fixed[n],steps)
  y=matchup(obs,arm,'dunlin_min');z=matchup(obs,arm,'kagu_min')
  score=dict(program=n,sha=identity(Path('versions/compact',n+'.cpp')),timed=t,explore=c,fixed=m,average=(t+m)*.5,
   timed_rank=a['case_rank'],step_rank=fixed[n]['case_rank'],step_dunlin=fixed['dunlin']['case_rank'],step_kagu=fixed['kagu']['case_rank'],
   vD=y['score'],seD=y['se'],D1=y['run1'],D2=y['run2'],vK=z['score'],seK=z['se'],K1=z['run1'],K2=z['run2'],drop_best_D=y['leaveout'])
  rows.append(score);print(n,'timed',round(t,3),'explore',round(c,3),'fixed',round(m,3),'combined',round(.5*(t+m),3),'local D',round(y['score'],3),'K',round(z['score'],3))
 write_table(tag+'_predictions.csv',rows)
 store(tag+'_forecast.json',dict(arms=rows,method=primary,timed=timed,fixed=fixed,blinded=True))
def run(group,tag):
 assert len(group)<=5 and tag.isalnum()
 assert 'PANEL'not in os.environ
 prepare(group)
 trial(tag+'B','bayfield',0,[n+'_min'for n in group],3.39,12345)
 for f,name,seed in panels:
  os.environ['EQUAL_PLAN']='equal'+f
  trial(tag+f,name,2,['equal_'+n for n in group+['dunlin','kagu']],1.89,seed)
 del os.environ['EQUAL_PLAN']
 infer(group,tag)
if __name__=='__main__':
 cmd=sys.argv[1]
 if cmd=='check':
  for f,folder,seed in panels:
   m,j=blueprint(f)
   for k,v in m.items():assert identity(b/folder/(k+'.in'))==v['sha']
  print('Both panels matched checksums and work plans')
 elif cmd=='run':run(sys.argv[3:],sys.argv[2])
 elif cmd=='report':infer(sys.argv[3:],sys.argv[2])
