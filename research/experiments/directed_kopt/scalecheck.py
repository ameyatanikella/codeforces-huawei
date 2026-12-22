from common import *
from collections import defaultdict
def summarize(caption,x):
 a=list(zip(*x));means=list(map(st.mean,a));sds=list(map(st.pstdev,a))
 print('%-17s %3d %5.2f±%4.2f  %+.2f ±%.2f   %+.2f ±%.2f    %.3f   %.3f    %2d%%'%(caption,len(x),*sum(([means[j]*(25 if j else 1),sds[j]*(5 if j else 1)]for j in range(3)),[]),sds[3]*5,means[4]*25,100*means[5]))
def official():
 d=list(csv.DictReader((f/'comparison.csv').open()))
 e=defaultdict(list)
 for r in csv.DictReader(open('research/results/official_results.csv')):
  if r['version'] in ['v38_original_g23','v36d_g20']:e[r['version']].append(float(r['points']))
 assert all(len(a)==25 for a in e.values())
 return [record(*[float(r[b])for b in ('dunlin','dunlin00a')],e['v38_original_g23'][i],e['v36d_g20'][i],float(r['spoonbill']))for i,r in enumerate(d)]
def record(a,b,v,w,s):
 d=(a+b)/2;return [d,d-v,d-w,a-b,abs(a-b),int(abs(a-b)<1e-8)]
def dataset():
 d={}
 for hf in sorted((g).glob('*/info.json')):
  p=json.load(hf.open());tag=hf.parent.name
  if (f/(tag+'_clock.csv')).exists() or tag in ('lkcarrier_a','lkmix_a'):continue
  if 'spoonbill' not in p['tags']or p['tl']<2.42 or p['tl']>3.95 or not(f/(tag+'.csv')).exists():continue
  csvs=list(csv.DictReader((f/(tag+'.csv')).open()))
  rows=defaultdict(dict)
  for r in csvs:rows[r['id']][r['tag']]=float(r['points'])
  for id_,row in rows.items():
   keys=['dunlin','dunlin~','v38','v36d','spoonbill']
   if not all(t in row for t in keys):continue
   z=record(*(row[t]for t in keys))
   k=(p['group'],id_)
   if k not in d or abs(3.5-p['tl'])<abs(3.5-d[k][0]):
    d[k]=(p['tl'],z)
 return [(group,int(id_.split('_')[-1][1:]),int(id_[1:3]),tl,z)for (group,id_),(tl,z)in d.items()]
if __name__=='__main__':
 print('set                 N   mean ±sd      v38 ±sd      v36 ±sd    rerun  absdiff  tie')
 summarize('official',official())
 t=dataset()
 summarize('all local',[x[-1]for x in t])
 for a,b in [(1,229),(230,329),(330,399),(400,450),(451,499),(500,500)]:
  summarize(str(a)+'..'+str(b),[x[-1]for x in t if a<=x[1]<=b])
 for i in range(5):
  summarize('condition '+str(i),[x[-1]for x in t if (x[2]-1)%5==i])
 for i in range(5):
  summarize('family '+str(i),[x[-1]for x in t if (x[2]-1)//5==i])
 for i in [False,True]:
  summarize('arena '+str(i),[x[-1]for x in t if x[0].startswith('arena')==i])
