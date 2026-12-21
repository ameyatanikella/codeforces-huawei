import csv,statistics as st,collections as co,sys
for fn in sys.argv[1:]:
 rows=co.defaultdict(dict)
 for r in csv.DictReader(open(fn+'.csv')):
  rows[r['file']][r['arm']]=float(r['points'])
 arms=[a for a in next(iter(rows.values())) if a not in ['v20','v27b']]
 print(fn,'per 25 vs v27b by family',*arms)
 sets=co.defaultdict(list)
 for k,r in rows.items():sets[k.split('_')[0]].append(r)
 for g,v in sorted(sets.items()):
  print(g,len(v),*[round(25*st.mean(x[a]-x['v27b']for x in v if a in x and 'v27b'in x),3) for a in arms])
