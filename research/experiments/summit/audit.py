import subprocess, pathlib, os, concurrent.futures as cf,sys
d=pathlib.Path('bin/stride')
exe=sys.argv[1]
o=d/(exe+'_audit')
o.mkdir(exist_ok=True)
def test(f):
 p=o/(f.stem+'.out')
 with f.open() as g,p.open('w')as h:
  r=subprocess.run([d/exe],stdin=g,stdout=h,stderr=subprocess.PIPE,text=True,check=True,env=dict(os.environ,ROUTE_TL='.63'))
 s=subprocess.check_output([d/'score',f,p],text=True)
 assert s.startswith('valid: yes'),f
 return [float(t) for t in r.stderr.split()] or [0]*3
with cf.ThreadPoolExecutor(8) as pool:
 res=list(pool.map(test,sorted((d/'holdprism').glob('*.in'))))
print('valid',len(res),'trials, accepted, net log change:',[sum(x) for x in zip(*res)],'cases with accepts',sum(t[1]>0 for t in res))
