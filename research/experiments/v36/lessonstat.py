import csv,os,collections as co,statistics as st,math,sys
def independent(t,mode):
 # One or more disjoint improvements with at least one unchanged job between them.
 by=co.defaultdict(list)
 for r in t:by[int(r['right'])].append(r)
 high=[0]*501
 for i in range(1,501):
  high[i]=high[i-1]
  for r in by[i]:
   if mode and not r[mode]:continue
   high[i]=max(high[i],high[max(0,int(r['left'])-1)]+r['gain'])
 return high[-1]
for f in sys.argv[1:]:
 arms=co.defaultdict(lambda:co.defaultdict(list))
 for r in csv.DictReader(open(f+'.csv')):arms[r.pop('arm')][r.pop('file')].append({k:float(v)for k,v in r.items()})
 print('arm | sums/4 of disjoint high values by screen: all, region, segmentation, choices, unpruned, and frequency>=10, >=20')
 for a,q in arms.items():
  t=[v for R in q.values()for v in R]
  for r in t:r['common']=r['freq']>=10;r['frequent']=r['freq']>=20
  print(a,*[round(.25*sum(independent(R,m)for R in q.values()),5)for m in [None,'region','possible','valid','recovered','common','frequent']])
  if 'trials' in t[0]and sum(x['trials']for x in t):
   x=sum(r['recovered']*r['gain']for r in t)/sum(r['trials']*r['gain']for r in t)
   print('trials, compatible count, recovered, gain-weighted rate',int(sum(r['trials']for r in t)),sum(r['trials']>0 for r in t),int(sum(r['recovered']for r in t)),round(x,4))
