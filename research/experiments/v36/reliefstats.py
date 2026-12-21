from relief import groups
import math,statistics as st,collections as co,sys,csv
names=sys.argv[1:]
print('All values relative to v27b except absolute level of v27b, score per test averaged.')
def read(name):
 d=co.defaultdict(dict)
 for r in csv.DictReader(open(name+'.csv')):d[r['file']][r['arm']]=float(r['points'])
 return d
z=[read(p)for p in names];arms=sorted(next(iter(z[0].values())))
for d in z:assert set(d)==set(z[0]) and all(set(row)==set(arms)for row in d.values())
print(arms,'final minus first',arms)
for i,g in enumerate(groups):
 keys=[k for k in z[0]if int(k.split('_')[1])//100==i]
 mean=lambda a,d:st.mean(d[k][a]for k in keys)
 print(g,*(('%.4f'%(mean(a,z[-1])-(a!='v27b')*mean('v27b',z[-1])))for a in arms),'|',*('%.4f'%(mean(a,z[-1])-mean(a,z[0]))for a in arms))
