from common import *
from scalecheck import summarize,record,official
from collections import defaultdict
def judged():
 xs={}
 for i,n,*_ in csv.reader((f/'official.tsv').open(),delimiter='\t'):
  xs[n]=[float(r['points'])for r in csv.DictReader((f/(i+'.csv')).open())]
 for name in ['dunlin','spoonbill']:xs[name]=[float(r[name])for r in csv.DictReader((f/'comparison.csv').open())]
 def avg(x,y):return [(a+b)*.5 for a,b in zip(x,y)]
 xs['dunlin']=avg(xs['dunlin'],xs.pop('dunlin00a'))
 xs['spoonbill']=avg(xs['spoonbill'],xs.pop('spoonbillb'))
 def entry(i):return [float(r['points'])for r in csv.DictReader((k/(str(i)+'.csv')).open())]
 xs['judge403035776']=avg(entry(403035776),entry(403036636))
 assert set(map(len,xs.values()))=={25}
 return {n:sum(a)-sum(xs['dunlin']) for n,a in xs.items()}
def measure(tags=None):
 actual=judged()
 values=defaultdict(lambda:defaultdict(list));control={}
 files=[g/d/'info.json'for d in tags]if tags else sorted(g.glob('*/info.json'))
 for hf in files:
  tag=hf.parent.name;m=json.load(hf.open())
  if not tags and ((f/(tag+'_clock.csv')).exists() or tag in ('lkcarrier_a','lkmix_a')):continue
  if m['tl']<2.3 or m['tl']>4.1 or 'spoonbill'not in m['tags']or not(f/(tag+'.csv')).exists():continue
  if not any(n in m['tags']for n in actual if n not in ('dunlin','spoonbill')):continue
  xs=list(csv.DictReader((f/(tag+'.csv')).open()))
  if len(xs)!=len(m['inputs'])*len(m['tags']):continue
  for key,d in read([tag]).items():
   u={k:float(r['points'])for k,r in d.items()}
   avg=.5*(u['dunlin']+u['dunlin~'])
   name=m['group'],d['dunlin']['family']
   control[key]=record(*[u[q]for q in ['dunlin','dunlin~','v38','v36d','spoonbill']])
   for n in set([*actual,'pathlk15','pathlk16'])&set(u):
    v=.5*(u[n]+u.get(n+'~',u[n]));delta=25*(v-avg)
    values[n][name].append((delta,25*(v-u['spoonbill']),25*(avg-u['v38']),.5*(v-u['dunlin'])+.5*(v-u['dunlin~'])))
 summarize('official',official());summarize('measured',list(control.values()))
 X=[];y=[];print('vs D, normalized to 25, then vs Spoonbill, W/L split per case, trimmed 10%, large v38 gap, small v38 gap')
 for n in sorted(values):
  if n=='dunlin':continue
  rec=[[st.mean(q)for q in zip(*r)]for r in values[n].values()]
  a,b,c,d=map(list,zip(*rec));l=len(a);w=l//10
  xs=[st.mean(a),st.mean(b),st.mean(t>0 for t in a)-st.mean(t<0 for t in a),st.mean(sorted(a)[w:l-w]),st.mean([x for x,z in zip(a,c)if z>=1.25]or[0]),st.mean([x for x,z in zip(a,c)if z<1.25]or[0])]
  print('%17s %3d CF %+.3f local %+.3f±%.3f'%(n,l,actual.get(n,float('nan')),xs[0],st.stdev(a)/math.sqrt(l)),*['%+.3f'%v for v in xs[1:]])
  if n in actual:X.append(xs);y.append(actual[n])
 if len(y)>=5:
  print('simple correlations, n=',len(y),[round(st.correlation(x,y),2)if max(x)>min(x)else None for x in zip(*X)])
if __name__=='__main__':measure(sys.argv[1:])
