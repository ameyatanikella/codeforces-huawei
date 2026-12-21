from pathlib import Path
import subprocess,os,csv,re,random,time,json
w=Path('/tmp/routing_direction_940');root=Path('/Users/ameya/Downloads/files/routing');configs=json.loads((w/'configs.json').read_text())
arms={'base':('baseline',{}),'control':('cost_experiment',{}),'cost':('cost_experiment',{'ROUTE_CANDIDATES':'4'}),'costmix':('cost_experiment',{'ROUTE_CANDIDATES':'5'}),'cost25':('cost_experiment',{'ROUTE_CANDIDATES':'6'})}
(w/'cost_screen_metadata.json').write_text(json.dumps({'tl':1.1,'rng':12345,'input_seeds':[940100,940101],'N':500,'arms':arms,'configs':configs,'order_seed':940},indent=2))
with (w/'cost_screen.csv').open('w') as f:
 writer=csv.DictWriter(f,fieldnames=['config','input_seed','rng','arm','points','valid','seconds']);writer.writeheader()
 for ci,(name,_) in enumerate(configs):
  for rep in range(2):
   labels=list(arms);random.Random(940+2*ci+rep).shuffle(labels);points={}
   for label in labels:
    exe,extra=arms[label];env=dict(os.environ,ROUTE_TL='1.1',ROUTE_RNG='12345',ROUTE_CANDIDATES='0',ROUTE_NEW_BLOCK='0',ROUTE_RESTARTS='1');env.update(extra);inp=w/f'{name}_{rep}.in';out=w/f'cost_{name}_{rep}_{label}.out'
    start=time.perf_counter()
    with inp.open() as fi,out.open('w') as fo:r=subprocess.run([str(w/exe)],stdin=fi,stdout=fo,stderr=subprocess.PIPE,text=True,env=env,check=True)
    seconds=time.perf_counter()-start;s=subprocess.run([str(root/'local_scorer'),str(inp),str(out)],capture_output=True,text=True,check=True);p=float(re.search(r'points: ([\d.]+)',s.stdout)[1]);points[label]=p
    assert 'valid: yes' in s.stdout
    writer.writerow(dict(config=name,input_seed=940100+rep,rng=12345,arm=label,points=p,valid=True,seconds=seconds));f.flush()
   print(name,rep,'vs base', {a:round(p-points['base'],4) for a,p in points.items() if a!='base'},flush=True)
