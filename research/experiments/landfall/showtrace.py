import csv
from pathlib import Path
from collections import defaultdict
d=Path(__file__).parent
t=defaultdict(list)
with (d/'slot_activity.csv').open('w',newline='')as f:
 w=csv.writer(f);w.writerow('arm case seed entered proposed rejected_window direct_accept direct_leader'.split())
 for v in csv.DictReader((d/'cuttrace.csv').open()):
  key='_'.join(v[k]for k in ('case','seed','arm'))
  items=list(map(int,(Path('bin/stride/cuttrace')/(key+'.log')).read_text().split()))
  assert len(items)==5 and 0<=int(v['cost'])<=int(v['budget'])
  w.writerow([v['arm'],v['case'],v['seed'],*items])
  t[v['arm']].append(items)
for k,aa in sorted(t.items()):
 assert len(aa)==200
 a,b,c,e,f=list(map(sum,zip(*aa)))
 print(k,a,b,c,e,f,'rejected fraction',round(c/b,5),'accepts per million',round(e*1e6/a,1))
