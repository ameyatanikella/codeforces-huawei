"""Score and validate the strongest legal two-rotation example with the official local scorer."""
from pathlib import Path
import csv,os,sys,subprocess
b=Path(os.environ['BINDIR'])
p=Path(sys.argv[1]) if len(sys.argv)>1 else Path('/tmp/ic25/orders')
q=max((x for x in csv.DictReader(open('paired_census.csv')) if x['arm']=='v25'),key=lambda t:float(t['bestPair']))
i,k,l,x,y,z=map(int,[q[n]for n in 'iklxyz'])
f=q['file'];src=Path('../research_v20/bench_shadow_holdout')/(f+'.in')
route=(p/(f+'_v25.out')).read_text().split()
def shift(v,a,b,c):return v[:a]+v[b:c]+v[a:b]+v[c:]
def evaluate(v):
 t=b/'witness.out'; t.write_text(' '.join(v)+'\n')
 result=subprocess.check_output([b/'score',src,t],text=True)
 g=dict(t.split(': ',1)for t in result.splitlines())
 assert g['valid']=='yes'
 return g['points'],g['cost'],g['gain'],g['risk']
r=shift(route,i,k,l)
u=shift(r,x,y,z)
print(f,i,k,l,x,y,z)
for v in (route,r,u):print(*evaluate(v))
assert abs(float(evaluate(u)[0])-float(evaluate(route)[0])-float(q['bestPair']))<1e-9
