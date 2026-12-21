import statistics as st,csv,collections as co,sys
d=co.defaultdict(dict)
for file in sys.argv[1:]:
 for r in csv.DictReader(open(file+'.csv')):
  d[r['arm']][r['file']]=float(r['points'])
for a,x in sorted(d.items()):
 if a in ('v20','v27b'):continue
 u={k:v-d['v27b'][k]for k,v in x.items()if k in d['v27b']}
 print(a,len(u),sum(x.values()),sum(u.values()),', '.join(k[4:6]+' '+format(v,'+.3f')for k,v in sorted(u.items())if abs(v)>.015))
