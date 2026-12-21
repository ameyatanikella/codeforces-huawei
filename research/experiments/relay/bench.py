from pathlib import Path
import sys,random,subprocess,os,csv,statistics as st,concurrent.futures,collections
tag,screen,*args=sys.argv[1:]
dest=Path('bin/relay')/tag
dest.mkdir()
arms={'base':'ctl56_v38_original','repeat':'ctl56_v38_original','ctrl':'ctl56_v36d'}
arms.update({key:'relay/'+spec for key,spec in (a.split(':') for a in args)})
cases=sorted(Path('bin/cf_local/cases/s1217a').glob('p*.in'))
if screen.startswith('wide'):cases=[f for f in cases if f.name[:3] in ('p03','p10','p23')]
elif screen=='shh':cases=sorted(Path('research/experiments/research_v20/bench_shadow_holdout').glob('shh_*.in'))
elif screen!='all':cases=[p for p in cases if screen in p.name]
def run(job):
 f,k,seed=job
 cmd,*params=arms[k].split(',')
 p=dest/('%s_%s_%d.out'%(k,f.stem,seed))
 env=dict(os.environ,TRACE='1',ROUTE_RNG=str(seed),**dict(v.split('=') for v in params))
 if screen!='shh':env['ROUTE_TL']=str(os.getenv('TL','2'))
 with f.open() as src,p.open('w') as out,p.with_suffix('.log').open('w') as log:
  subprocess.run(['bin/'+cmd],stdin=src,stdout=out,stderr=log,check=True,timeout=14,env=env)
 vals=subprocess.check_output(['bin/scorer',f,p],text=True).splitlines()
 assert vals[0]=='valid: yes'
 return f.stem+'_'+str(seed),k,float(vals[-1].split()[-1]),float(vals[1].split()[1])/float(vals[1].split()[-1]),float(vals[3].split()[1])
jobs=[];rand=random.Random(81893)
trials=[(p,seed) for p in cases for seed in ([1,2,3] if screen=='wide3' else [12345])]
rand.shuffle(trials)
for p,seed in trials:jobs.extend((p,k,seed) for k in rand.sample(list(arms),len(arms)))
d=collections.defaultdict(dict)
with (dest/'scores.csv').open('w') as out,concurrent.futures.ThreadPoolExecutor(8) as pool:
 w=csv.writer(out);w.writerow(['file','arm','points','cost','risk'])
 for i,row in enumerate(pool.map(run,jobs)):
  w.writerow(row);out.flush();d[row[0]][row[1]]=row[2]
  if (i+1)%len(arms)==0 and (len(d)%12==0 or i+1==len(jobs)):
   z=1 if screen.startswith('wide') else 25
   print(len(d),'scale',z,end=' ')
   for arm in arms:
    x=[z*(v[arm]-.5*(v['base']+v['repeat'])) for v in d.values()]
    print('%s %+.4f(%.4f)'%(arm,st.mean(x),st.stdev(x)/len(d)**.5),end=' ')
   print(flush=True)
