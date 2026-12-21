from pathlib import Path
import csv,os,subprocess as sp,concurrent.futures as cf,statistics as st,random,sys
cases=sorted(Path('bin/snap66').glob('*.out'))
def one(t):
 f,k=t
 options=dict(x.split('=') for x in arms[k].split(',') if x)
 a=Path('bin/cf_local/cases/s1217a')/(f.stem+'.in')
 with a.open() as inp:
  r=sp.run(['bin/replay66'],env={**os.environ,'LOAD':str(f.with_suffix('')),'ROUTE_TL':'.25',**options},stdin=inp,capture_output=True,check=True)
 return f.stem,k,float(r.stderr)
arms={'orig':'ORIG=1','narrow':'SPREAD=1,SAMPLE=400,BOUND=.95,W=12','learn':'','wide':'W=40,SPREAD=16','small':'W=4,BOUND=0','focus':'W=8,SPREAD=0,SAMPLE=150,BOUND=1','extra':'ORIG=1,ROUTE_TL=1.5'}
if len(sys.argv)>2:arms=dict(x.split(':',1) for x in sys.argv[2:])
jobs=[];rand=random.Random(12);rand.shuffle(cases)
for f in cases:jobs.extend((f,k) for k in rand.sample(list(arms),len(arms)))
d={k:{} for k in arms}
with open('research/experiments/v66/'+sys.argv[1]+'.csv','w') as out,cf.ThreadPoolExecutor(9) as pool:
 w=csv.writer(out);w.writerow(['case','arm','gain'])
 for i,(f,k,v) in enumerate(pool.map(one,jobs)):
  d[k][f]=v;w.writerow([f,k,v]);out.flush()
for k,x in d.items():
 print(k,round(sum(x.values())/2,4),sum(v>0 for v in x.values()))
print("oracle",round(sum(max(y[f] for y in d.values()) for f in x)/2,4))
