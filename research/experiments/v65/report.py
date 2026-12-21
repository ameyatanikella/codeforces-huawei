import collections,csv,statistics as st,sys
data=collections.defaultdict(dict)
for r in csv.DictReader(open('bin/cf_local/runs/'+sys.argv[1]+'/scores.csv')):
 assert int(r['valid'])==1
 data[r['file']][r['arm']]=float(r['points'])
arms=set.union(*(set(v) for v in data.values()))
data={k:v for k,v in data.items() if len(v)==len(arms)}
for arm in sorted(arms):
 d={k:v[arm]-.5*(v['repeat38']+v['v38_original']) for k,v in data.items()}
 if len(d)<2:continue
 print(arm,len(d),round(st.mean(x[arm] for x in data.values())*25,4),round(25*st.mean(d.values()),4),round(st.stdev(d.values())*25/len(d)**.5,4),min((round(st.mean(v for k,v in d.items() if k[:3]==p),4),p) for p in set(k[:3] for k in d)))
