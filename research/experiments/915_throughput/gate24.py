import sys,random,collections,statistics as st,math
from stats24 import read
d=read(sys.argv[1])
arm=sys.argv[2]
assert len(d)==70 and len(set(c for c,k in d))==35
groups=collections.defaultdict(list)
ds=[]
for k in ['0','1']:
 x={}
 for (c,i),r in d.items():
  if i!=k:continue
  assert set(r)=={arm,'base'}
  x[c]=r[arm][0]-r['base'][0]
 print('seed',k,round(sum(x.values())/5,5))
 ds.append(x)
for c in ds[0]:groups[c.split('/')[1][:3]].append(st.mean([q[c] for q in ds]))
assert len(groups)==7 and all(len(v)==5 for v in groups.values())
x=[q for v in groups.values() for q in v]
for f,v in sorted(groups.items()):print(f,round(st.mean(v),5))
r=random.Random(91234)
b=sorted(sum(sum(r.choices(v,k=5))/5 for v in groups.values()) for _ in range(20000))
print('sum',sum(x)/5,'wins/losses',sum(i>0 for i in x),sum(i<0 for i in x),'95%',b[500],b[19499])
print('max elapsed',max(t[3] for v in d.values() for t in v.values()))
