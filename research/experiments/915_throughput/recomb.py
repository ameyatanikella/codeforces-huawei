import subprocess as sp,os,re,glob,sys,csv
from concurrent.futures import ThreadPoolExecutor
S='/private/tmp/claude-501/s/648241982013/scratchpad/r_'
sib,out,panel=sys.argv[1:4]
B='./donor'
cs=[f for f in sorted(glob.glob(f'/Users/ameya/Downloads/files/bin/cf_local/cases/{panel}/p*_s0{sib}*.in')) if not re.search('/p(07|13|20|24|16)_',f)]
ARMS={'L1':(0,0,0,1.0),'8x.06':(8,.06,.3,.52),'4x.12a':(4,.12,.3,.52),'4x.12b':(4,.12,.5,.52),'2x.25':(2,.25,.5,.5),'L2':(0,0,0,2.0),'8x.12':(8,.12,.3,1.04),'4x.25':(4,.25,.5,1.0)}
def go(f,name,tl,seed,**e):
    o=S+os.path.basename(f)[:-3]+'_'+name
    if not os.path.exists(o) or name[0]!='d':
        p=sp.run([B],stdin=open(f),capture_output=True,env=dict(os.environ,ROUTE_TL=str(tl),ROUTE_RNG=str(seed),**e));open(o,'wb').write(p.stdout)
    return float(re.search(r'points: (\S+)',sp.run(['/Users/ameya/Downloads/files/bin/scorer',f,o],capture_output=True,text=True).stdout)[1]),o
def job(j):
    f,a,q=j;k,l,fr,tl=ARMS[a]
    if not k:return os.path.basename(f)[:-3],a,q,go(f,f'{a}_{q}',tl,900+q)[0]
    d=[go(f,f'd{a}_{q}_{i}',l,1000*q+i+7) for i in range(k)]
    return os.path.basename(f)[:-3],a,q,go(f,f'{a}_{q}',tl,900+q,DONORS=','.join(o for _,o in d),FR0=str(fr),FREEZE='0.7')[0]
with ThreadPoolExecutor(6) as P,open(out,'w') as h:
    w=csv.writer(h);w.writerow(['case','arm','seed','points'])
    for r in P.map(job,[(f,a,q) for f in cs for q in (1,2) for a in ARMS]):w.writerow(r);h.flush()
