from common import *
from collections import defaultdict
from functools import lru_cache
@lru_cache(None)
def attrs(tag):
 v=json.load((g/tag/'info.json').open())
 return {r['id']:r for r in profiles(v['group'],v['sibling'])}
def collect():
 record=[];cases=set()
 for file in sorted(g.glob('lk*/info.json')):
  meta=json.load(file.open());name=file.parent.name
  if name in ('lkmix_a','lkcarrier_a')or not meta.get('clocks')or not 3.4<=meta['tl']<=3.8:continue
  arms=[t for t in meta['tags']if t.startswith('pathlk')and t[6:].isdigit() and int(t[6:])>=26]+[q for q in ['dunlin','dunlin~','spoonbill','judge403035776']if q in meta['tags']]
  if len(arms)<9 or not(f/(name+'.csv')).exists():continue
  rec=defaultdict(dict)
  for row in csv.DictReader((f/(name+'.csv')).open()):rec[row['id']][row['tag']]=row
  if len(rec)!=25 or any(set(r)!=set(meta['tags'])for r in rec.values()):continue
  data=attrs(name)
  for i,r in rec.items():
   x=data[i];p=[float(r[t]['points'])for t in arms]
   if x['sha']in cases:continue
   cases.add(x['sha'])
   n=x['n'];edges=x['arcs']/n;span=x['mean_span']/n
   q=st.mean(p)
   cost=st.mean(int(r[t]['cost'])/int(r[t]['budget'])for t in arms)
   risk=st.mean(float(r[t]['risk'])for t in arms)*.002
   record.append(dict(name=name,idx=i,n=n,density=edges,span=span,score=q,bill=cost,risk=risk,cap=x['qsum']/n,sd=st.stdev(p),front=max(p)-q,opening=q-st.mean(float(r[t]['points'])for t in ('v38','v38~')),unique=len(set(p))/len(p)))
 return record
def show(data):
 def stats(t,v):
  m=lambda k:st.mean(x[k]for x in v)
  print('%10s %4d n%3.0f arcs%.2f span%.2f score%.1f cost%.3f risk%.3f sd%.3f mx%.3f v38%+.3f'%(t,len(v),*[m(i)for i in 'n density span score bill risk sd front opening'.split()]))
 stats('all',data);stats('top25%',sorted(data,key=lambda r:-r['sd'])[:len(data)//4])
 for x in ['n','density','span','score','bill','risk','sd']:
  print(x,end=' ')
  for y in ['sd','front','opening']:
   print('%.2f'%st.correlation([v[x]for v in data],[v[y]for v in data]),end=' ')
  print()
 for x in ['n','density','span','score','bill','risk']:
  a=sorted(data,key=lambda v:v[x]);c=len(a)//4
  for i in [0,3]:stats(x+str(i),a[c*i:c*i+c])
if __name__=='__main__':show(collect())
