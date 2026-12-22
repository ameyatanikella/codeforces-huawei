import subprocess as sp,sys,os,re,csv
from concurrent.futures import ThreadPoolExecutor
C='/Users/ameya/Downloads/files/bin/cf_local/cases/'
# usage: scale.py OUT PANEL SIBS WORKERS "name:bin:TL:seed[:IRATE]" ...
out,panel,sibs,W,*arms=sys.argv[1:]
import glob
cases=[f for f in sorted(glob.glob((panel+'/*.in' if panel[0]=='.' else C+panel+'/*.in'))) if re.search(r'_s0([%s])_'%sibs,f)]
def run(j):
    f,a=j;n,b,tl,seed,*r=a.split(':')
    env=dict(os.environ,ROUTE_TL=tl,ROUTE_RNG=seed,STAT='1')
    if r and r[0]:env['IRATE']=r[0]
    for kv in r[1:]:
        k,v=kv.split('=');env[k]=v
    p=sp.run([b],stdin=open(f),capture_output=True,env=env)
    o=f'/private/tmp/claude-501/s/648241982013/scratchpad/{out}_{os.path.basename(f)[:-3]}_{n}.out'
    open(o,'wb').write(p.stdout)
    s=sp.run(['/Users/ameya/Downloads/files/bin/scorer',f,o],capture_output=True,text=True).stdout
    m=re.search(r'points: (\S+)',s)
    it=re.search(rb'iters (\d+)',p.stderr)
    return os.path.basename(f)[:-3],n,float(m[1]) if 'valid: yes' in s else -1.0,int(it[1]) if it else 0
jobs=[(f,a) for f in cases for a in arms]
with open(out+'.csv','w') as h,ThreadPoolExecutor(int(W)) as P:
    w=csv.writer(h);w.writerow(['case','arm','points','iters'])
    for r in P.map(run,jobs): w.writerow(r);h.flush()
