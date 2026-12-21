import csv,collections,statistics as st,sys
d=collections.defaultdict(dict)
for r in csv.DictReader(open('bin/'+sys.argv[1]+'/scores.csv')):d[r['file']][r['arm']]=float(r['points'])
arms=set.union(*(set(x) for x in d.values()))
d={k:v for k,v in d.items() if len(v)==len(arms)}
for p in sorted(set(f[:3] for f in d)):
 v=[x for k,x in d.items() if k[:3]==p]
 if len(v):print(p,len(v),*['%+.3f'%st.mean([x[j]-.5*(x['base']+x['repeat']) for x in v]) for j in sorted(arms-{'base','repeat'})])
for a in sorted(arms):
 v=[x[a]-.5*(x['base']+x['repeat']) for x in d.values()]
 print(a,len(v),round(25*st.mean(x[a] for x in d.values()),5),round(25*st.mean(v),4),round(25*st.stdev(v)/len(v)**.5,4))
