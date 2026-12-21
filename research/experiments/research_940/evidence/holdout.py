from pathlib import Path
import subprocess,os,csv,re,random,time,json
w=Path('/tmp/routing_direction_940');root=Path('/Users/ameya/Downloads/files/routing');configs=json.loads((w/'configs.json').read_text())
arms={'base':('baseline',{}),'control':('dual_experiment',{}),'legal':('dual_experiment',{'ROUTE_CANDIDATES':'1'}),'dual':('dual_experiment',{'ROUTE_CANDIDATES':'2'})}
for name,args in configs:
 for rep in range(2):subprocess.run(['python3','-I',str(root/'calib/gen_param.py'),str(w/f'holdout_{name}_{rep}.in'),'500',str(940200+rep),*args],check=True,stdout=subprocess.DEVNULL)
meta={'tl':1.1,'rng':[12345,4242],'input_seeds':[940200,940201],'N':500,'arms':arms,'configs':configs,'order_seed':941,'selection':'dual selected from exploratory screen; legal isolates closure filtering; disabled control measures timing variation'}
(w/'holdout_metadata.json').write_text(json.dumps(meta,indent=2))
with (w/'holdout.csv').open('w') as f:
 writer=csv.DictWriter(f,fieldnames=['config','input_seed','rng','arm','points','valid','seconds']);writer.writeheader()
 for ci,(name,_) in enumerate(configs):
  for rep in range(2):
   for rng in [12345,4242]:
    labels=list(arms);random.Random(941+100*ci+2*rep+rng).shuffle(labels);points={}
    for label in labels:
     exe,extra=arms[label];env=dict(os.environ,ROUTE_TL='1.1',ROUTE_RNG=str(rng),ROUTE_CANDIDATES='0',ROUTE_NEW_BLOCK='0',ROUTE_RESTARTS='1');env.update(extra);inp=w/f'holdout_{name}_{rep}.in';out=w/f'holdout_{name}_{rep}_{rng}_{label}.out'
     start=time.perf_counter()
     with inp.open() as fi,out.open('w') as fo:r=subprocess.run([str(w/exe)],stdin=fi,stdout=fo,stderr=subprocess.PIPE,text=True,env=env,check=True)
     seconds=time.perf_counter()-start;s=subprocess.run([str(root/'local_scorer'),str(inp),str(out)],capture_output=True,text=True,check=True);p=float(re.search(r'points: ([\d.]+)',s.stdout)[1]);points[label]=p
     assert 'valid: yes' in s.stdout
     writer.writerow(dict(config=name,input_seed=940200+rep,rng=rng,arm=label,points=p,valid=True,seconds=seconds));f.flush()
    print(name,rep,rng,'vs base',{a:round(p-points['base'],4)for a,p in points.items()if a!='base'},flush=True)
