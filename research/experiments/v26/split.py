import collections,statistics as st,csv,sys,random
r=collections.defaultdict(dict)
for table in ['mirror','split']:
 for row in csv.DictReader(open(table+'.csv')):
  assert not row['log'] and row['valid']=='1'
  r[row['file']][row['arm'],table,row['family']]=float(row['points'])
assert len(r)==25
for a in ['v20','v25','v26']:
 d=[];full=[];half=[];hindsight=[]
 for x in r.values():
  f1,f2=[x[a,'mirror',o]for o in ['direct','mirror']]
  h1,h2=[x[a,'split',o]for o in ['direct','mirror']]
  full.append((f1+f2)/2);half.append(max(h1,h2));hindsight.append(max(f1,f2))
  d.append(half[-1]-full[-1])
 rng=random.Random(33251)
 q=sorted(sum(rng.choices(d,k=25))for _ in range(10000))
 print(a,'full,split,best of two full,delta,CIs,W,L',*(round(y,5)for y in [sum(full),sum(half),sum(hindsight),sum(d),q[249],q[9749]]),sum(y>0 for y in d),sum(y<0 for y in d))
