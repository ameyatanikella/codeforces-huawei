from pathlib import Path
import csv,os,subprocess as sp,random,statistics as st,re
from concurrent.futures import ThreadPoolExecutor
d=Path(__file__).parent
cases=[]
for name,panel in [('confirm','2915'),('check','3915'),('final','4915'),('hold','6915')]:
 a={}
 for r in csv.DictReader(open(d/(name+'.csv'))):
  if r['arm'] in ('memo','repeat'):a.setdefault(r['case'],[]).append(float(r['points']))
 for case,p in a.items():
  assert len(p)==2
  cases.append((panel,case,p))
random.Random(38237).shuffle(cases)
def run(row):
 panel,case,p=row
 f=Path('bin/cf_local/cases/stride'+panel)/(case+'.in')
 out=d/('long'+panel+case+'.out')
 v=sp.run([d/'memo'],input=f.read_bytes(),capture_output=True,check=True,env=dict(os.environ,ROUTE_RNG='12345',ROUTE_TL='4.30'))
 out.write_bytes(v.stdout)
 score=sp.check_output(['bin/scorer',f,out],text=True)
 assert 'valid: yes' in score
 return [panel,case,*p,float(re.search(r'points: (\S+)',score)[1])]
with open(d/'split.csv','w') as h,ThreadPoolExecutor(3) as pool:
 w=csv.writer(h);w.writerow(['panel','case','a','b','long'])
 for r in pool.map(run,cases[:50]):w.writerow(r);h.flush()
