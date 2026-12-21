import sys,csv,statistics as st,collections as co
a=co.defaultdict(dict)
for r in csv.DictReader(open('r18.csv')):
 assert r['valid']=='1'
 a[r['arm']][r['family'],r['file']]=float(r['points'])
assert len(a['rank'])==len(a['v21'])==len(a['v20'])==147
for g in ('all','modelled','other'):
 k=[k for k in a['v20'] if g=='all' or k[0].startswith('bench')==(g=='modelled')]
 x=[a['rank'][i]-a['v21'][i] for i in k]
 print(g,len(x),round(25*st.mean(x),4),round(25*st.stdev(x)/len(x)**.5,4),'wins',sum(v>1e-8 for v in x),'losses',sum(v< -1e-8 for v in x))
