# usage: runmany.py OUT.csv BIN TL SEEDS WORKERS inst1 inst2 ...   (keeps routes in out/)
import sys,subprocess,csv,os,concurrent.futures as cf
from pathlib import Path
out,b,tl,seeds,w=sys.argv[1:6]; insts=sys.argv[6:]
jobs=[(i,s) for i in insts for s in seeds.split(',')]
def run(j):
    i,s=j; tag='%s.%s.%s.%s'%(Path(i).stem,Path(b).name.replace('@','_'),tl,s); r=str(Path(__file__).resolve().parent/'out'/tag)
    name,_,arm=b.partition('@'); arm,*kv=arm.split(':') if arm else ('0',)
    env=dict(os.environ,ROUTE_TL=tl,ROUTE_RNG=s,ROUTE_VERBOSE='1',ARM=arm or '0',**dict(x.split('=') for x in kv))
    with open(i) as fi,open(r,'w') as fo: p=subprocess.run([str(Path(__file__).resolve().parent/name)],stdin=fi,stdout=fo,stderr=subprocess.PIPE,text=True,env=env)
    sc=subprocess.check_output([str(Path(__file__).resolve().parent/'score'),i,r],text=True)
    pts=sc.split()[-1] if 'valid: yes' in sc else '0'
    return [Path(i).parent.name,Path(i).name,s,b,tl,pts,r]
with cf.ThreadPoolExecutor(int(w)) as ex, open(out,'a') as f:
    wr=csv.writer(f)
    for row in ex.map(run,jobs): wr.writerow(row); f.flush(); print(*row,flush=True)
