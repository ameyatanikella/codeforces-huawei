import statistics as st,csv
from pathlib import Path
from collections import defaultdict
p=Path(__file__).parent
with (p/'timing.csv').open('w',newline='') as out:
 w=csv.writer(out)
 w.writerow(['trial','variant','cases_times_seeds','different','time_ratio','median_ratio','45871','227791','376351','693413'])
 for name in ['timedport50','timedcabin50']:
  data=defaultdict(dict)
  for v in csv.DictReader((p/(name+'.csv')).open()):
   f,i,k=v['case'],int(v['seed']),v['arm']
   fp=Path('bin/stride')/name/(f+'_'+str(i)+'_'+k+'.out')
   data[f,i][k]=fp.read_bytes(),float(fp.with_suffix('.log').read_text())
   assert 0<=int(v['cost'])<=int(v['budget'])
  for k in sorted(next(iter(data.values()))):
   if k=='base':continue
   assert len(data)==200
   changes=sum(x[k][0]!=x['base'][0]for x in data.values())
   def ratio(s=0):
    def total(key):return sum(x[key][1]for (_,i),x in data.items() if not s or i==s)
    return total(k)/total('base')
   t=[x[k][1]/x['base'][1]for x in data.values()]
   r=[name,k,len(data),changes,round(ratio(),6),round(st.median(t),6),*[round(ratio(i),6)for i in (45871,227791,376351,693413)]]
   print(*r);w.writerow(r)
