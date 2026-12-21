from pathlib import Path
import subprocess,os,csv,re,random,time
home=Path(__file__).resolve().parents[1];root=home/'reference';work=home/'run'
configs=[('base',[]),('slack11',['slack=1.1']),('minc100',['bmode=1','slack=1.0']),('minc105',['bmode=1','slack=1.05']),('anti8',['chain=8','anti=1','slack=1.1']),('sparse',['gexp=8','slack=1.05']),('correlated',['rcorr=0.9']),('precedence',['edges=8','span=25']),('windows',['win=0.05']),('constrained',['edges=3','span=60','win=0.1','slack=1.1'])]
rows=[]
with (work/'pilot.csv').open('w') as f:
 writer=csv.DictWriter(f,fieldnames=['config','input_seed','N','mu','tl','rng','points','cost_ratio','budget_reject_fraction','seconds','valid']);writer.writeheader()
 for ci,(label,knobs) in enumerate(configs):
  for rep in range(2):
   seed=930100+rep; inp=work/f'{label}_{rep}.in'
   subprocess.run(['python3','-I',str(root/'calib/gen_param.py'),str(inp),'500',str(seed)]+knobs,check=True,stdout=subprocess.DEVNULL)
   arms=[-1,1,10];random.Random(930+ci*2+rep).shuffle(arms)
   for mu in arms:
    out=work/f'{label}_{rep}_{mu}.out';env=dict(os.environ,ROUTE_TL='1.1',ROUTE_RNG='12345',DIAG_MU=str(mu))
    start=time.perf_counter()
    with inp.open() as fi,out.open('w') as fo:r=subprocess.run([str(work/'probe')],stdin=fi,stdout=fo,stderr=subprocess.PIPE,text=True,env=env,check=True)
    seconds=time.perf_counter()-start
    s=subprocess.run([str(root/'local_scorer'),str(inp),str(out)],capture_output=True,text=True)
    match=re.search(r'all=(\d+) over=(\d+) ratio=([\d.]+)',r.stderr)
    row=dict(config=label,input_seed=seed,N=500,mu=mu,tl=1.1,rng=12345,points=float(re.search(r'points: ([\d.]+)',s.stdout)[1]),cost_ratio=float(match[3]),budget_reject_fraction=int(match[2])/max(1,int(match[1])),seconds=seconds,valid='valid: yes' in s.stdout)
    writer.writerow(row);f.flush();rows.append(row)
   base=next(x for x in rows[-3:] if x['mu']==-1)
   print(label,rep,'base',round(base['points'],4),'C/B',round(base['cost_ratio'],4),'blocked',round(base['budget_reject_fraction'],4),'deltas',[(r['mu'],round(r['points']-base['points'],4)) for r in rows[-3:] if r['mu']!=-1],flush=True)
