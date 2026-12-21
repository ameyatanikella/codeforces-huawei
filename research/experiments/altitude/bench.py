import sys,random,os,subprocess,csv,concurrent.futures,statistics as st
from pathlib import Path
tag,screen,*configs=sys.argv[1:]
root=Path('bin/altitude');dest=root/tag;dest.mkdir()
arms={'v38':'v38','repeat':'v38','v36d':'v36d'}
for x in configs:
 name,spec=x.split(':');arms[name]=spec
cases=sorted(Path('bin/cf_local/cases/s1217a').glob('p*.in'))
if screen.startswith('wide'):cases=[f for f in cases if f.name[:3] in ('p03','p10','p23')]
elif screen=='shadow':cases=sorted(Path('research/experiments/research_v20/bench_shadow_holdout').glob('shh_*.in'))
elif screen!='all':cases=[f for f in cases if screen in f.name]
def run(job):
 f,k,seed=job
 cmd,*params=arms[k].split(',')
 p=dest/('%s_%s_%d.out'%(k,f.stem,seed))
 env=dict(os.environ,ROUTE_RNG=str(seed),**dict(v.split('=') for v in params))
 if screen!='shadow':env['ROUTE_TL']=str(os.getenv('TL','2'))
 if "BUDGET" in env:env["ROUTE_TL"]=env["BUDGET"]
 if cmd.startswith('probe'):env['SAVED']=str(Path('bin/cf_local/runs/flux100')/(f.stem+'_'+env.get('SOURCE','v38_original')+'.out'))
 with f.open() as src,p.open('w') as out,p.with_suffix('.log').open('w') as log:
  subprocess.run([str(root/cmd)],stdin=src,stdout=out,stderr=log,check=True,timeout=18,env=env)
 vals=subprocess.check_output(['bin/scorer',f,p],text=True).splitlines()
 assert vals[0]=='valid: yes'
 return f.stem+'_'+str(seed),k,float(vals[-1].split()[-1]),float(vals[1].split()[1])/float(vals[1].split()[-1]),float(vals[3].split()[1])
jobs=[];rand=random.Random(6177)
trials=[(p,seed) for p in cases for seed in ([22,42,57] if screen=='wide3' else [int(os.getenv("SEED",12345))])]
rand.shuffle(trials)
for p,seed in trials:jobs.extend((p,k,seed) for k in rand.sample(list(arms),len(arms)))
with (dest/'scores.csv').open('w') as out,concurrent.futures.ThreadPoolExecutor(9) as pool:
 w=csv.writer(out);w.writerow(['file','arm','points','cost','risk'])
 for i,row in enumerate(pool.map(run,jobs)):
  w.writerow(row);out.flush()
  if (i+1)%(12*len(arms))==0:print(i+1,'/',len(jobs),flush=True)
