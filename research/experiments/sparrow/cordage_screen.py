"""Complementary tests of fresh structural changes to a common walk."""
from cordage import *
import csv,math,statistics as st
from duels import read,tally,matchup,report,compact
from scale_check import store,write_table
from cordage_design import masks,verify as verify_mask
from scale_tools import contrib
from collections import defaultdict
def avg(row,v):return st.mean(float(row[k]['points'])for k in (v,v+':r'))
def choice():
 blocks=read(['yokeCoast','timeCoast','pentadCoast']+['cfScale'+str(i)for i in range(5)])
 assert len(blocks)==100
 effects={n:25*st.mean(float(r['yoke:'+str(n)]['points'])-avg(r,'dunlin_min')for r in blocks.values())for n in [3,129]}
 print('Yoke pooled on 100 inputs',effects)
 m=dict(terrace=257,yoke=max(effects,key=effects.get))
 for method,tag in [('timetable','timeCoast'),('pentad','pentadCoast'),('thermal','thermalCoast')]:
  data=read([tag]);assert len(data)==25
  base=method+':0';arms=[k for k in next(iter(data.values()))if k!=base and k.startswith(method+':')]
  ranks={}
  for arm in arms:
   q=matchup(data,arm,'dunlin_min')['score']
   k=matchup(data,arm,'kagu_min')['score']
   p=25*st.mean(float(g[arm]['points'])-float(g[base]['points'])for g in data.values())
   ranks[int(arm.split(':')[1])]=st.median([p,q,k])
  take=max(ranks,key=ranks.get)
  m[method]=take
  print(method,take,'pilot contrasts',sorted(((round(b,4),k)for k,b in ranks.items()),reverse=True)[:3])
 store('cordage_choices.json',m)
def label(i):return 'cordS'+str(i)
def record(tag,i,smoke=False):
 name,seed=settings[i]
 manifest=json.load(open(b/name/'manifest.json'))['cases']
 config=json.load(open(d/('cordage_'+name+'.json')))
 dat=read([tag])
 if not smoke:assert len(dat)==25
 info={}
 for (_,p),raw in dat.items():
  slot,=[z for z in manifest if z['id']==p]
  assert hashlib.sha256((b/name/(p+'.in')).read_bytes()).hexdigest()==slot['sha']
  assert int(raw['dunlin_min']['budget'])==slot['budget']
  design=config['patterns'][p];verify_mask(design)
  assert design==masks(seed+int(p[1:3]))
  assert len(raw)>=40
  line=[]
  for a,row in raw.items():
   if not a.startswith('cordage:'):continue
   index=int(a.split(':')[1]);mask=design[index]if index<32 else index-32
   path=b/tag/(p+'_'+a+'.log')
   info0=[list(map(int,r.split()[1:]))for r in path.read_text().splitlines()if r.startswith('cordage ')]
   assert info0
   m,steps,accepted=max(info0,key=lambda q:q[1])
   assert mask==m and steps>0 and accepted>0,(p,a,info0)
   if index>=32:continue
   fee,risk,gain=contrib(row,raw['cordage:32'])
   line.append(dict(mask=m,score=25*float(row['points']),steps=math.log(steps)*100,accepts=100*math.log(accepted),cost=25*fee,risk=25*risk,gain=25*gain))
  assert len(line)==32
  xs=[row['score']for row in line]
  mid=st.median(xs)
  for row in line:
   row['rank']=st.mean(float(row['score']>t)+.5*float(row['score']==t)for t in xs)
   row['capped']=max(-1.,min(1.,row['score']-mid))
  info[name,p]=line
 print('Complete scores, seeds, budgets, rotations and masks',name,len(info),flush=True)
 return info
def run(i):
 name,seed=settings[i]
 arms=['cordage:'+str(x)for x in range(33)]
 # The control with a zero mask is arm 32, a fully specialized
 # combination is compiled only after its bits have been frozen.
 if i>=2:
  mask=json.load(open(d/'cordage_frozen.json'))['mask']
  if mask and mask+32>32:arms+=['cordage:'+str(32+mask),'cord_final']
  # Independent compact entries, beyond the planned masks and controls.
  # They are excluded from the estimation and selection of the factors.
  from turning import ready
  arms+=ready()
 trial(label(i),name,0,arms,3.39,12345)
 record(label(i),i)
def smoke():
 name=settings[0][0];os.environ['PANEL']='2,6,11,15,21,23'
 trial('cordSmoke',name,0,['cordage:'+str(i)for i in list(range(33))+[65567]],.44,64503)
 record('cordSmoke',0,True)
def effects(dat):
 out=[];series={}
 for j,k in enumerate(axes):
  t={}
  for (fam,p),rows in dat.items():
   effect={}
   for variable in ('score','rank','capped','cost','risk','gain','steps','accepts'):
    val=sum((1 if u['mask']>>j&1 else -1)*u[variable] for u in rows)/16.
    effect[variable]=val
   t[fam,p]=effect
   assert abs(effect['score']-effect['cost']-effect['risk']-effect['gain'])<1.e-6
  y=[h['score']for h in t.values()];series[k]=y
  x=st.mean(y);se=st.stdev(y)/len(y)**.5
  labels=sorted(set(f for f,_ in t))
  assert len(labels)==2
  lo,hi=[st.mean(v['score']for (w,_),v in t.items() if w==f)for f in labels]
  cols={name:st.mean(a[name]for a in t.values()) for name in ('rank','capped','cost','risk','gain','steps','accepts')}
  out.append(dict(arm=k,effect=x,se=se,t=x/max(se,1e-15),panel1=lo,panel2=hi,**cols))
  print('%10s'%k,*(f'{v:+.3f}'for v in list(out[-1].values())[1:]))
 return out,series
def analyze(held=False):
 tags=[2,3] if held else [0,1]
 dat={}
 for j in tags:dat.update(record(label(j),j))
 assert len(dat)==50
 print('option pts SE t first second rank capped cost risk gain logsteps logaccepts')
 out,series=effects(dat)
 write_table('cordage_'+('reserve'if held else'dev')+'.csv',out)
 if not held:
  pick=[x['arm']for x in sorted(out,key=lambda q:-q['t']) if x['t']>1.5 and min(x[f]for f in ('rank','capped','panel1','panel2'))>0][:5]
  mask=sum(1<<axes.index(x)for x in pick)
  store('cordage_frozen.json',dict(axes=pick,mask=mask,options=json.load(open(d/'cordage_choices.json'))))
 take=json.load(open(d/'cordage_frozen.json'))
 terms=take['axes']
 print('Frozen',terms,flush=True)
 if terms:
  y=[sum(r)for r in zip(*(series[k]for k in terms))]
  print('Main effect sum %+.4f %.4f'%(st.mean(y),st.stdev(y)/len(y)**.5))
 rows=read([label(i)for i in tags])
 for n in ['cordage:32']+(['cordage:'+str(take['mask']+32),'cord_final']if held and terms else []):
  for k in ('dunlin_min','kagu_min'):print(n,k,compact(matchup(rows,n,k)))
  if n!='cordage:32':
   v=[25*(float(a[n]['points'])-float(a['cordage:32']['points']))for a in rows.values()]
   print(n,'vs switch control',st.mean(v),st.stdev(v)/len(v)**.5,tally(v))
def finalbuild():
 k=json.load(open(d/'cordage_frozen.json'))
 if not k['mask']:return
 z=make(dunlin(),k['options'],k['axes'])
 assert 'getenv("MODE")'not in z and 'CORD_BITS'not in z
 save('cord_final',safe(z))
 sp.run(['bash',d/'compile.sh','cord_final'],check=True)
if __name__=='__main__':
 action=sys.argv[1]
 if action=='choice':choice()
 if action=='pilot':smoke()
 if action=='dev':
  for i in range(2):run(i)
  analyze()
 if action=='reserve':
  with (b/'turning_launch.log').open('x')as out:
   run0=sp.run([sys.executable,'-u',d/'turning.py','publish'],stdout=out,stderr=sp.STDOUT)
   print('Turn release checks',run0.returncode,flush=True)
  finalbuild()
  for i in range(2,4):run(i)
  analyze(True)
 if action=='fit':analyze()
 if action=='test':analyze(True)
