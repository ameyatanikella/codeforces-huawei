import csv,collections,statistics as st
a=collections.defaultdict(dict)
for r in csv.DictReader(open('isolate.csv')):
 assert r['valid']=='1' and not r['log']
 a[r['file']][r['arm']]=float(r['points'])
assert len(a)==50 and all(len(q)==8 for q in a.values())
for arm in sorted(next(iter(a.values()))):
 if arm=='v24':continue
 d=[r['v24']-r[arm]for r in a.values()]
 print('v24 vs',arm,len(d),'delta per 25',round(25*st.mean(d),4),'SE',round(25*st.stdev(d)/len(d)**.5,4),'W L T',sum(z>0 for z in d),sum(z<0 for z in d),sum(z==0 for z in d))
