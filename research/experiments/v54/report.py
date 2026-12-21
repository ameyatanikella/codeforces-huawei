import csv,statistics as st
rows=list(csv.DictReader(open('bin/cf_local/runs/screen54/scores.csv')))
data={}
for r in rows:data.setdefault(r['arm'],{})[r['file']]=float(r['points'])
assert all(len(v)==100 for v in data.values())
print('valid',sum(int(r['valid']) for r in rows),'of',len(rows))
for a,v in data.items():
 d=[v[k]-data['v38_original'][k] for k in v]
 print(a, round(sum(v.values())/4,4),round(sum(d)/4,4),round(st.stdev(d)*2.5,4))
d={k:v-(data['v38_original'][k]+data['repeat38'][k])/2 for k,v in data['v54'].items()}
print('vs mean',sum(d.values())/4,st.stdev(d.values())*2.5)
print('worst',min((st.mean(v for k,v in d.items() if k.startswith(p)),p) for p in set(k[:3] for k in d)))
print('v54 valid',sum(int(r['valid']) for r in rows if r['arm']=='v54'))
