from pathlib import Path
import csv,json,subprocess,os
w=Path('/tmp/routing_direction_940');configs=json.loads((w/'configs.json').read_text())
with(w/'bounds.csv').open('w')as f:
 f.write('config,input_seed,N,points,upper_bound_points,headroom_upper_percent,cost_fraction,smith_fraction,possible_arcs,eliminable_arcs,budget_impossible_arcs,raw_top24_coverage\n')
 for name,_ in configs:
  for rep in range(2):
   inp=w/f'holdout_{name}_{rep}.in';out=w/f'holdout_{name}_{rep}_12345_base.out'
   with inp.open()as fi:r=subprocess.run([str(w/'bound_probe')],stdin=fi,capture_output=True,text=True,check=True,env=dict(os.environ,ROUTE_PROBE_PATH=str(out)))
   f.write(f'{name},{940200+rep},'+r.stdout);f.flush();print(name,rep,r.stdout.strip(),flush=True)
