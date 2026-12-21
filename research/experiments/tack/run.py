import subprocess as sp,os,concurrent.futures as cf,random,sys
from pathlib import Path
arms=['spinnaker','v38_original','v36d','v38_original','tack']
cases=[(d,f,n) for d,n in [('tests',500),('tests2',300),('tests3',500)] for f in ['prec','cost','risk','plant','rand']]
def run(t):
 i,j=t
 d,f,n=cases[i]
 p=Path('research/tests')/d/f'{f}_{n}.in'
 out=Path('bin/tack')/f'{i}_{j}.out'
 with p.open() as inp,out.open('w') as o:sp.run(['bin/tack/'+arms[j]],stdin=inp,stdout=o,check=True,env=dict(os.environ,ROUTE_TL='2.0',ROUTE_RNG=str(12345+577*i)))
 return float(sp.check_output(['bin/scorer',p,out]).split()[-1])
jobs=[(i,j) for i in range(len(cases)) for j in range(len(arms))]
random.Random(123).shuffle(jobs)
with cf.ThreadPoolExecutor(3) as ex:
 print('case,arm,rep,score')
 for (i,j),v in zip(jobs,ex.map(run,jobs)):print(i,arms[j],j,v,sep=',',flush=True)
