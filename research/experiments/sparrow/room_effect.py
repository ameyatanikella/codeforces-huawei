from both import *
def controls(t):
 z=defaultdict(lambda:defaultdict(list))
 for r in csv.DictReader(open(d/(t+'.csv'))):
  k=r['name'].removesuffix(':r')
  if k not in ('dunlin_min','kagu_min','v36d','v38_original'):continue
  assert float(r['points'])>0
  z[k][r['case']].append(float(r['points']))
 return {k:{name:st.mean(v)for name,v in a.items()}for k,a in z.items()}
def compare(a,b):
 assert a.keys()==b.keys() and len(a)==18
 return '%+.3f %.3f %d/%d/%d'%effect([a[k]-b[k]for k in a])
if __name__=='__main__':
 a,b=map(controls,['saddleEarly','roomTwice'])
 for k in b:print(k,'double minus base',compare(b[k],a[k]))
 for t in [a,b]:print('K minus D',compare(t['kagu_min'],t['dunlin_min']))
 vals=defaultdict(list)
 for tag in ('saddleEarly','roomTwice'):
  for r in csv.DictReader(open(d/(tag+'.csv'))):
   if r['name'].removesuffix(':r')in ('dunlin_min','kagu_min'):vals[r['case']].append(float(r['points']))
 assert all(len(x)==8 for x in vals.values())
 print('best of 8 runs at both budgets minus base D',compare({k:max(v)for k,v in vals.items()},a['dunlin_min']))
