import random,sys,os,statistics as st,subprocess as sp,csv,re
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
d=Path(__file__).parent
key,budget,sibs,*arms=sys.argv[1:]
cases=sorted(f for f in Path('bin/cf_local/cases/'+os.getenv('PANEL','riffle1915')).glob('*.in') if f.stem[6] in sibs)
random.Random(5987).shuffle(cases)
def run(f):
 order=arms[:];random.Random(f.name).shuffle(order)
 data=f.read_bytes()
 rows=[]
 for name in order:
  v=sp.run([d/('crowd' if name in ('repeat','memo') else name)],input=data,capture_output=True,env=dict(os.environ,ROUTE_RNG='8675309' if name=='repeat' else '12345',ROUTE_TL=budget),check=True)
  out=d/(key+f.stem+name+'.out');out.write_bytes(v.stdout)
  score=sp.check_output(['bin/scorer',f,out],text=True)
  assert 'valid: yes' in score
  rows.append([f.stem,name,float(re.search('points: (\\S+)',score)[1]),*map(float,((v.stderr or b"0 0 0 0 0 0").decode().splitlines())[-1].split())])
 return rows
with open(d/(key+'.csv'),'w') as h,ThreadPoolExecutor(3) as pool:
 w=csv.writer(h);w.writerow(['case','arm','points','iters','accepted','distinct','coverage','separation','count'])
 for rows in pool.map(run,cases):
  w.writerows(rows);h.flush()
