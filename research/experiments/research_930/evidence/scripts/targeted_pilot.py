from pathlib import Path
import subprocess,os,csv,re,random,time
home=Path(__file__).resolve().parents[1];root=home/'reference';w=home/'run'
configs=['base','slack11','minc100','minc105','anti8','sparse','correlated','precedence','windows','constrained']
with (w/'targeted_pilot.csv').open('w') as f:
 writer=csv.DictWriter(f,fieldnames=['config','rep','subset','tl','rng','points','seconds','valid','calls','wins','gain']);writer.writeheader()
 for ci,label in enumerate(configs):
  for rep in range(2):
   inp=w/f'{label}_{rep}.in';arms=[0,1];random.Random(1930+ci*2+rep).shuffle(arms);rows=[]
   for arm in arms:
    out=w/f'targeted_{label}_{rep}_{arm}.out';env=dict(os.environ,ROUTE_TL='1.1',ROUTE_RNG='12345',SUBSET=str(arm));start=time.perf_counter()
    with inp.open() as fi,out.open('w') as fo:r=subprocess.run([str(w/'targeted_probe')],stdin=fi,stdout=fo,stderr=subprocess.PIPE,text=True,env=env,check=True)
    seconds=time.perf_counter()-start;s=subprocess.run([str(root/'local_scorer'),str(inp),str(out)],capture_output=True,text=True)
    m=re.search(r'calls=(\d+) wins=(\d+) gain=([\d.]+)',r.stderr)
    row=dict(config=label,rep=rep,subset=arm,tl=1.1,rng=12345,points=float(re.search(r'points: ([\d.]+)',s.stdout)[1]),seconds=seconds,valid='valid: yes' in s.stdout,calls=int(m[1]),wins=int(m[2]),gain=float(m[3]));writer.writerow(row);f.flush();rows.append(row)
   a=next(x for x in rows if x['subset']==0);b=next(x for x in rows if x['subset']==1)
   print(label,rep,'delta',round(b['points']-a['points'],5),'calls/wins',b['calls'],b['wins'],flush=True)
