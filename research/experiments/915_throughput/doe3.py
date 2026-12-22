#!/usr/bin/env python3
"""doe3.py OUT NRUNS WORKERS CENTER.json|- CASEGLOB [BIN] : sweep every setting on plain cases, GCC build, one judge run each.
4% of runs are Crowd's own settings (tag O), 6% the centre (tag C), the rest perturbed (tag P): each factor low/centre/high with odds 1/4,1/2,1/4."""
import sys,os,json,random,glob,re,subprocess as sp,threading
from concurrent.futures import ThreadPoolExecutor
from tunable import P,EXTRA
H='/Users/ameya/Downloads/files/research/experiments/915_throughput/';SC='/private/tmp/claude-501/s/648241982013/scratchpad/doe/';os.makedirs(SC,exist_ok=True)
def factors(center):
    F={k:[l,v,h,i] for k,(v,l,h,i) in P.items()}
    for k in ('h1','h2','h3','h4','h5','q1','q2','q3p','q4','q5','w1','w2','w3','w4','w5','lam'):v,l,h,i=EXTRA[k];F[k]=[l,v,h,i]
    if center!='-':
        for k,(l,h,v,i) in json.load(open(center)).items():F[k]=[l,v,h,i]
    return F
if __name__=='__main__':
    out,n,W,center,g=sys.argv[1:6];BIN=H+(sys.argv[6] if len(sys.argv)>6 else 'g_tune5');F=factors(center);cases=sorted(glob.glob(g))
    json.dump(F,open(H+out+'.fac','w'));rng=random.Random(os.urandom(8));lock=threading.Lock();h=open(H+out+'.jsonl','a')
    fm=lambda k,x:f'{k}={int(x)}' if F[k][3] else f'{k}={x:.5g}'
    def job(i):
        c=rng.choice(cases);seed=rng.randrange(1,10**9);u=rng.random();tag='O' if u<.04 else 'C' if u<.10 else 'P';z='';t=[]
        for k,(l,m,hh,_) in F.items():
            x=rng.choice((-1,0,0,1)) if tag=='P' else 0;z+='-0+'[x+1]
            if tag!='O':t.append(fm(k,(l,m,hh)[x+1]))
        e=dict(os.environ,ROUTE_TL='1.26',ROUTE_RNG=str(seed),TUNE=','.join(t))
        try:p=sp.run([BIN],stdin=open(c),capture_output=True,env=e,timeout=60).stdout
        except sp.TimeoutExpired:p=b''
        o=SC+f'{out}_{os.getpid()}_{threading.get_ident()}.out';open(o,'wb').write(p)
        s=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout;m=re.search(r'points: (\S+)',s);y=float(m[1]) if m and 'valid: yes' in s else -1.
        with lock:h.write(json.dumps([os.path.basename(c),seed,y,tag,z])+'\n');h.flush()
    with ThreadPoolExecutor(int(W)) as ex:list(ex.map(job,range(int(n))))
