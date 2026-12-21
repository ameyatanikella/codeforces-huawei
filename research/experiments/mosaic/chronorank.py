from pathlib import Path
import subprocess as sp,concurrent.futures as cf,sys,os,statistics as st
d=Path('bin/mosaic')
def one(arg):
 f,params=arg
 b=Path('bin/cf_local/runs/market100')/(f.stem+'_v38_original.out')
 with f.open('rb')as src:
  z=sp.run([d/'chronoprobe',b],stdin=src,capture_output=True,text=True,check=True,env=dict(os.environ,**dict(x.split('=')for x in params.split(','))))
 return f.name[:3],params,[float(x)for x in z.stdout.split()]
files=[f for f in sorted(Path('bin/cf_local/cases/s1217a').glob('p*_s00*.in')) if f.name[:3]!='p20']
params=sys.argv[1:]
jobs=[(f,q)for f in files for q in params]
with cf.ThreadPoolExecutor(8)as pool:data=list(pool.map(one,jobs))
for q in params:
 for wide in (1,0):
  tab=[x for k,p,x in data if p==q and (not wide or k in ('p03','p10','p23'))]
  s=list(map(sum,zip(*tab)))
  print(q,'wide' if wide else 'all',int(s[0]),*['%.4f'%(x/s[0]) for x in s[1:]])
