from pathlib import Path
import subprocess as sp,os,sys,statistics as st,concurrent.futures as cf
d=Path('bin/flux')
def run(args):
 f,e=args
 p=sp.run([d/'sample'],stdin=f.open(),text=True,capture_output=True,env=dict(os.environ,RATE=e,CHECK='1'))
 if p.returncode:print(f.name,p.returncode,p.stderr[-100:]);return []
 data=[row.split()[1:] for row in p.stderr.splitlines()if row.startswith('assignment')]
 return [(e,i,*map(float,q),int(f.stem.split('N')[-1]))for i,q in enumerate(data)]
with cf.ThreadPoolExecutor(8)as pool:
 a=sum(pool.map(run,[(f,e)for f in sorted(Path('bin/cf_local/cases/s1217a').glob('p*_s00*.in'))for e in sys.argv[1:]]),[])
for e in sys.argv[1:]:
 for i in [0,1,4,9]:
  r=[x for x in a if x[0]==e and x[1]==i]
  print(e,i,len(r),*[round(st.mean(t),4)for t in [[x[2]for x in r],[x[3]/x[-1]for x in r],[x[4]for x in r],[x[5]for x in r]]])
