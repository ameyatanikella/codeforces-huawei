from pathlib import Path
import csv,statistics as st
d=Path(__file__).parent
a=[tuple(map(float,[r['a'],r['b'],r['long']])) for r in csv.DictReader(open(d/'split.csv'))]
print(len(a))
for key,v in [('split vs single',[max(x,y)-z for x,y,z in a]),('long vs half',[z-(x+y)*.5 for x,y,z in a])]:
 print(key,25*st.mean(v),25*st.stdev(v)/len(v)**.5,sum(x>0 for x in v),v.count(0))
