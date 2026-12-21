import collections,statistics as st,math,csv,sys
from bench import D
intro=collections.defaultdict(dict)
for row in csv.DictReader(open(D/'intro.csv')):intro[row['case']][row['arm']]=float(row['score'])
rows=collections.defaultdict(list)
for row in csv.DictReader(open(D/(sys.argv[1]+'.csv'))):
 c=row['case'];arm=row['arm']; k=next((v.split('=')[1]for v in arm.split('+') if v.startswith('OTHER=')),None)
 if k is None:continue
 a=float(row['start']);b=float(row['end']);d=intro[c][k]
 for g in [c.partition('/')[0],'all']:
  rows[g,arm].append((b-a,b-max(a,d),b-d, d-a,b>max(a,d)+1.e-7))
for (g,k),t in sorted(rows.items()):
 print(g,k,len(t),*['%.3f'%(st.mean(v)*25)for v in list(zip(*t))[:-1]],sum(v[-1] for v in t))
