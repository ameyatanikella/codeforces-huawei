from pathlib import Path
import subprocess as sp,os,statistics as st,random,sys,csv,concurrent.futures as cf
tag=sys.argv[1]; cases=sorted(Path('bin/cf_local/cases/s1217a').glob('p*_s0'+sys.argv[2]+'*.in'))
arms={'base':'ctl56_v38_original','repeat':'ctl56_v38_original','ctrl':'ctl56_v36d'}
arms.update(dict(a.split(':',1) for a in sys.argv[3:]))
dest=Path('bin')/tag;dest.mkdir(exist_ok=True)
def one(t):
 f,k=t
 exe,*env=arms[k].split(',')
 p=dest/(k+'_'+f.stem+'.out')
 with f.open() as a,p.open('w') as b:sp.run(['bin/'+exe],stdin=a,stdout=b,env={**os.environ,'ROUTE_TL':'2',**dict(e.split('=') for e in env)},check=True,timeout=8)
 y=sp.check_output(['bin/scorer',f,p],text=True)
 return f.stem,k,float(y.split()[-1])
jobs=[];r=random.Random(1217);r.shuffle(cases)
for f in cases:jobs.extend((f,k) for k in r.sample(list(arms),len(arms)))
d={k:{} for k in arms}
with (dest/'scores.csv').open('w') as out,cf.ThreadPoolExecutor(9) as pool:
 w=csv.writer(out);w.writerow(['file','arm','points'])
 for i,(f,k,v) in enumerate(pool.map(one,jobs)):
  d[k][f]=v;w.writerow([f,k,v]);out.flush()
  if (i+1)%len(arms)==0 and ((i+1)//len(arms)%10==0 or i+1==len(jobs)):
   print(len(d[k]),end=' ')
   for name,x in d.items():
    v=[x[j]-.5*(d['base'][j]+d['repeat'][j]) for j in x]
    print('%s %+.3f(%.3f)'%(name,25*st.mean(v),25*st.stdev(v)/len(v)**.5),end=' ')
   print(flush=True)
