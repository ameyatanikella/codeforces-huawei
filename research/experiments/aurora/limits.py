from pathlib import Path
import statistics as st,csv,sys
from collections import defaultdict
p=Path(__file__).parent
def compare(tag):
 edge='density' in tag
 rows=defaultdict(dict)
 for r in csv.DictReader((p/(tag+'.csv')).open()):
  assert 0<=int(r['cost'])<=int(r['budget'])
  rows[r['arm']][r['case'],int(r['seed'])]=float(r['points'])
 assert len(set(len(v)for v in rows.values()))==1
 labels={t['case']:t for t in csv.DictReader((p/('edge_extra.csv' if tag=='expanded_density' else 'edges2.csv' if edge else 'slices.csv')).open())}
 for arm,a in rows.items():
  if arm in ['repeat','summit']:continue
  groups=defaultdict(lambda:defaultdict(list))
  for (f,i),v in a.items():
   r=labels[f];side=r['side']if edge else (int(f[1:])+1)%2
   g=(r['kind']if r['kind']!='size'else r['location'],side)
   b,c=rows['summit'][f,i],rows['repeat'][f,i]
   groups[g][f].append([v-(b+c)/2,b-c])
  for (name,side),cases in sorted(groups.items()):
   ds=sum(cases.values(),[])
   val=[y[0]for y in ds]
   caseavg=[st.mean(v[0]for v in t)for t in cases.values()]
   q=caseavg if edge else val
   yield [tag,name,side,arm,len(ds),round(st.mean(val),6),round(st.stdev(q)/len(q)**.5,6),round(st.mean(abs(v[1])for v in ds),6),round(min(val),6)]
if __name__=='__main__':
 with (p/'cutoffs.csv').open('w',newline='')as f:
  w=csv.writer(f);w.writerow('test variable side solver n mean_delta se mean_abs_repeat_difference worst_delta'.split())
  for t in sys.argv[1:]:
   for row in compare(t):
    w.writerow(row)
    if row[3]=='rapid'and row[5]!=0:print(*row)
