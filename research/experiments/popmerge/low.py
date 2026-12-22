#!/usr/bin/env python3
"""scale.py PANEL SIB OUT SEEDS : long single runs vs donors+merge at matched instruction budgets"""
import subprocess as sp,os,re,glob,sys,csv
from concurrent.futures import ThreadPoolExecutor
R='/Users/ameya/Downloads/files/';H=R+'research/experiments/popmerge/'
S='/private/tmp/claude-501/s/267289210362/scratchpad/pm/';os.makedirs(S,exist_ok=True)
panel,sib,out,seeds=sys.argv[1],sys.argv[2],sys.argv[3],int(sys.argv[4])
cs=[f for f in sorted(glob.glob(f'{R}bin/cf_local/cases/{panel}/p*_s0{sib}*.in')) if not re.search('/p(07|13|20|24)_',f)]
# name: donors, donor TL, FR0, final TL. Unit TL 1.0 = one judge-equivalent run.
ARMS={'L1':(0,0,0,1.),'L2':(0,0,0,2.),'P1_3x25':(3,.25,.55,.25),'P1_2x35':(2,.35,.55,.3),'P1_2x25':(2,.25,.4,.5),'P2_3x5':(3,.5,.55,.5),'P2_5x3':(5,.3,.55,.5),'P2_6x25':(6,.25,.55,.5),'P2_2x75':(2,.75,.6,.5)}
def run(f,o,tl,seed,**e):
    p=sp.run([H+'donor'],stdin=open(f),capture_output=True,env=dict(os.environ,ROUTE_TL=str(tl),ROUTE_RNG=str(seed),**e))
    open(o,'wb').write(p.stdout)
    m=re.search(r'points: (\S+)',sp.run([R+'bin/scorer',f,o],capture_output=True,text=True).stdout)
    return float(m[1])
def job(j):
    f,a,q=j;b=os.path.basename(f)[:-3];k,l,fr,tl=ARMS[a];pre=f'{S}{panel}_{b}_{a}_{q}'
    if not k:return b,a,q,run(f,pre,tl,5100+q)
    d=[];
    for i in range(k):
        o=f'{pre}_d{i}';run(f,o,l,1000*q+17*i+7);d.append(o)
    return b,a,q,run(f,pre,tl,5100+q,DONORS=','.join(d),FR0=str(fr),FREEZE='0.7')
with ThreadPoolExecutor(6) as P,open(H+out,'w') as h:
    w=csv.writer(h);w.writerow(['case','arm','seed','points'])
    for r in P.map(job,[(f,a,q) for f in cs for q in range(1,seeds+1) for a in ARMS]):w.writerow(r);h.flush()
