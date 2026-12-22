#!/usr/bin/env python3
"""grid.py ARMSFILE OUT SEEDS panel:sib ... ; arms file lines: name TL KEY=VAL ..."""
import subprocess as sp,os,re,glob,sys,csv
from concurrent.futures import ThreadPoolExecutor
R='/Users/ameya/Downloads/files/';H=R+'research/experiments/popmerge/'
S='/private/tmp/claude-501/s/267289210362/scratchpad/gr/';os.makedirs(S,exist_ok=True)
arms=[l.split() for l in open(sys.argv[1]) if l.strip() and l[0]!='#'];out=sys.argv[2];seeds=range(1,int(sys.argv[3])+1)
cs=[(p,f) for a in sys.argv[4:] for p,s in [a.split(':')] for f in sorted(glob.glob(f'{R}bin/cf_local/cases/{p}/p*_s0{s}*.in')) if not re.search('/p(07|13|20|24)_',f)]
def job(j):
    p,f,a,q=j;b=os.path.basename(f)[:-3];o=f'{S}{out}_{p}_{b}_{a[0]}_{q}';e=dict(x.split('=') for x in a[2:]);exe=e.pop('BIN','popx')
    r=sp.run([H+exe],stdin=open(f),capture_output=True,env=dict(os.environ,ROUTE_TL=a[1],ROUTE_RNG=str(7300+q),**e));open(o,'wb').write(r.stdout)
    m=re.search(r'points: (\S+)',sp.run([R+'bin/scorer',f,o],capture_output=True,text=True).stdout)
    if not m or r.returncode:print('BAD',o,r.returncode,file=sys.stderr);return b+p,a[0],q,0.
    os.unlink(o);return b+p,a[0],q,float(m[1])
with ThreadPoolExecutor(int(os.environ.get('W','12'))) as P,open(H+out,'w') as h:
    w=csv.writer(h);w.writerow(['case','arm','seed','points'])
    for r in P.map(job,[(p,f,a,q) for p,f in cs for q in seeds for a in arms]):w.writerow(r);h.flush()
