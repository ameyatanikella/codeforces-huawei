from carve_test import *
def step(p):
 src=p.parent/'witness'/(p.stem+'.out')
 env=dict(os.environ,ROUTE_TL='4.75',CARVE_IN=str(src),CARVE_CAP='100000000',CARVE_CHECK='1')
 with p.open()as f:v=sp.run([b/'carve'],env=env,stdin=f,capture_output=True)
 assert v.returncode==0,(p,v.stderr[:500])
 assert v.stdout.split()==src.read_bytes().split()
 row,=[s for s in v.stderr.decode().splitlines()if s.startswith('carve ')]
 t=dict(zip(fields,map(float,row.split()[1:])))
 return dict(case=p.stem,**t)
if __name__=='__main__':
 ps=sorted((b/'headland').glob('p*_s00_N*.in'))
 with ThreadPoolExecutor(7)as q:g=list(q.map(step,ps))
 assert len(g)==25
 with open(d/'carve_witness.csv','x')as f:
  out=csv.DictWriter(f,list(g[0]));out.writeheader();out.writerows(g)
 print('Successful exact comparisons, scrambled routes',*[sum(int(q[k])for q in g)for k in ('audited','tested','wins')])
 assert sum(t['wins']for t in g)>80
