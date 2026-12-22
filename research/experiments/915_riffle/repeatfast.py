from pathlib import Path
import subprocess as sp,random,csv,time,re
from concurrent.futures import ThreadPoolExecutor
d=Path(__file__).parent
cases=sorted(Path('bin/cf_local/cases/riffle10915').glob('*_s03_*.in'))
assert len(cases)==25
random.Random(9764).shuffle(cases)
slow={(r['case'],r['arm']) for r in csv.DictReader(open(d/'fastpair.csv')) if float(r['seconds'])>4.95}
def test(f):
 data=f.read_bytes()
 arms=['crowd','earlyexit','rotatecuts']
 random.Random(f.stem).shuffle(arms)
 rows=[]
 for arm in arms:
  if (f.stem,arm) not in slow:continue
  t=time.monotonic()
  v=sp.run([(d.parent/'915_diversity3' if arm=='crowd' else d)/(arm+'release')],input=data,capture_output=True,check=True,timeout=15)
  tm=time.monotonic()-t
  out=d/('fastrepeat'+f.stem+arm+'.out');out.write_bytes(v.stdout)
  s=sp.check_output(['bin/scorer',f,out],text=True)
  assert 'valid: yes' in s
  rows.append([f.stem,arm,float(re.search('points: (\\S+)',s)[1]),tm])
 return rows
with open(d/'fastrepeat.csv','w') as h,ThreadPoolExecutor(1) as pool:
 w=csv.writer(h);w.writerow(['case','arm','points','seconds'])
 for rows in pool.map(test,cases):w.writerows(rows);h.flush()
