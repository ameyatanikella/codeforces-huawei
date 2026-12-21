import csv,sys,collections,statistics as st
from pathlib import Path
d=Path(__file__).parent
r=list(csv.DictReader(open(d/(sys.argv[1]+'.csv'))))
b=collections.defaultdict(dict)
for l in r:b[l['case']][l.get('arm',l.get('name'))]=float(l['delta'] if 'delta'in l else l['points'])
names=list(sorted(set(k for a in b.values()for k in a)))
ref=sys.argv[2] if len(sys.argv)>2 else (None if 'delta'in r[0] else 'spinnaker')
print(' '.join(f'{n:>12}' for n in names))
for i in range(1,26):
 a=[l for p,l in b.items() if int(p[1:3])==i and (ref is None or ref in l)]
 if not a:continue
 print('%02d'%i,' '.join(('%+11.4f'%st.mean(l[n]-(l.get(ref,0) if n!=ref else 0)for l in a if n in l)) if any(n in l for l in a) else '          -'for n in names))
