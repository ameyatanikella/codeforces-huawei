"""Independent checks that only planned rows were replaced, the rest
were copied without numerical changes, and all reruns used legal outputs."""
from pathlib import Path
import csv,subprocess,statistics as st
d=Path(__file__).parent
b=Path('bin/sparrow')
def table(name):return list(csv.DictReader((d/(name+'.csv')).open()))
old=table('bondL_interrupted')
cur=table('bondL')
assert len(old)==len(cur)==2225
replace=list(csv.DictReader((d/'bondL_retries.tsv').open(),delimiter='\t'))
keys={int(row['line'])for row in replace}
assert set(range(999,1006))|set(range(1170,1177))<=keys
assert len(keys)==len(replace)
assert all(row['points']and float(row['points'])>0 for row in cur)
for i,(a,z)in enumerate(zip(old,cur),2):
 assert (a['case'],a['name'])==(z['case'],z['name'])
 if i not in keys:assert a==z;continue
 assert abs(float(z['time'])-1.9)<.135
 for row,suffix in [(a,'_interrupted'),(z,'_retry'),(z,'')]:
  out=b/('bondL'+suffix)/(row['case']+'_'+row['name']+'.out')
  data=subprocess.check_output(['bin/scorer',b/'lagoon'/(row['case']+'.in'),out],text=True).split()
  assert float(data[-1])==float(row['points'])and data[3]==row['cost']and data[5]==row['budget']
seconds=[float(row['time'])for row in cur]
print(len(keys),'repeated and rescored,',len(cur)-len(keys),'identical rows, seconds min/median/max',min(seconds),st.median(seconds),max(seconds))
