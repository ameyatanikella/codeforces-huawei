import os,sys,csv,random,re,subprocess as sp,math
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
d=Path(__file__).parent
name,sib,*arms=sys.argv[1:]
def test(f):
 data=f.read_bytes();rows=[]
 for a in arms:
  v=sp.run([d/(a+'_replay')],input=data,capture_output=True,env=dict(os.environ,ROUTE_TL='1.45'),check=True)
  pair=next((list(map(float,l.split()[1:])) for l in v.stderr.decode().splitlines() if l.startswith('pair ')),[0]*3)
  out=d/(name+f.stem+a+'.out');out.write_bytes(v.stdout)
  m=sp.check_output(['bin/scorer',f,out],text=True);assert 'valid: yes' in m
  p=float(re.search('points: (\\S+)'.replace('\\\\','\\'),m)[1])
  x,b,c=pair
  rows.append([f.stem,a,p,p*(math.exp(b-c)-math.exp(x-c)),p*(1-math.exp(x-c))])
 return rows
cases=sorted(Path('bin/cf_local/cases/riffle6915').glob('*_s0'+sib+'_*.in'))
assert len(cases)==25
with open(d/(name+'.csv'),'w') as h,ThreadPoolExecutor(2) as pool:
 w=csv.writer(h);w.writerow(['case','arm','points','band','new'])
 for rows in pool.map(test,cases):w.writerows(rows);h.flush()
