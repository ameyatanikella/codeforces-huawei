"""Compare the underlying continuation caps on matched generated inputs.
Group by generation profile to account for repeats and sibling seeds.
Only include full rectangular experiments with comparable clocks."""
from both import *
import json
b=d.parents[2]/'bin'/'sparrow'
def controls():
 index=defaultdict(dict)
 for f in sorted(b.glob('*/manifest.json')):
  m=json.loads(f.read_text())
  if 'cases'not in m:continue
  for a in m['cases']:
   if 'sha' not in a or 'budget'not in a:continue
   index[a['id'],str(a['budget'])][a['sha']]=(f.parent.name,a)
 for file in sorted(d.glob('*.csv')):
  with file.open(errors='replace')as stream:
   if not stream.readline().startswith('case,name,points,time,cost,budget'):continue
   text=stream.read()
  if any(n not in text for n in [',dunlin_min,',',kagu_min,',',v36d,',',v38_original,']):continue
  if file.stem.startswith(('liftSame','gateB','fireAudit')):continue
  raw=list(csv.DictReader(file.open()))
  names={r['name']for r in raw};cases={r['case'] for r in raw}
  if len(raw)!=len(names)*len(cases):continue
  times=st.median(float(r['time'])for r in raw if r['name']=='dunlin_min')
  if times<1.5:continue
  g=defaultdict(lambda:defaultdict(list))
  for r in raw:
   n=r['name'].removesuffix(':r')
   if n not in ('dunlin_min','kagu_min'):continue
   if abs(float(r['time'])-times)>.20 or float(r['points'])<=0:continue
   key=r['case'],r['budget']
   g[key][n].append(float(r['points']))
  for key,m in g.items():
   if len(m)!=2 or len(index[key])!=1:continue
   folder,y=next(iter(index[key].values()))
   a,b1=m['dunlin_min'],m['kagu_min']
   yield folder,y['profile'],y['sha'],y['n'],y['arcs']/y['n'],y['mean_span']/y['n'],file.stem,times,st.mean(a)-st.mean(b1),a,b1
def run():
 data=list(controls());print('panel-case pairs',len(data),'sha',len(set(x[2] for x in data)))
 print('subset              profiles  gain/25     SE  W   L  T   repeat SD D / K')
 for label,action in [('complete',lambda t:True),('N<300',lambda t:t[3]<300),('N300..399',lambda t:300<=t[3]<400),('N>=400',lambda t:t[3]>=400),('few edges',lambda t:t[4]<.5),('some edges',lambda t:.5<=t[4]<2),('dense',lambda t:t[4]>=2),('tight intervals',lambda t:t[5]<.4),('wide intervals',lambda t:t[5]>=.4),('t>=2.3',lambda t:t[7]>=2.3),('t<2.3',lambda t:t[7]<2.3)]:
  a=defaultdict(lambda:defaultdict(list));r=[[],[]]
  for row in data:
   if not action(row):continue
   a[row[:2]][row[2]].append(row[8])
   for j,v in enumerate(row[9:]):
    if len(v)==2:r[j].append(((v[0]-v[1])*5)**2/2.)
  if len(a)<2:continue
  x=[st.mean(st.mean(v)for v in u.values())for u in a.values()]
  print('%-19s %5d  %+8.4f  %.4f %3d %3d %3d  %.3f %.3f'%(label,len(a),*effect(x),*(st.mean(t)**.5 if t else 0. for t in r)))
if __name__=='__main__':run()
