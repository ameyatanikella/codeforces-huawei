#!/usr/bin/env python3
"""doe2.py OUT CONFIG.json NRUNS WORKERS PANELS : sweep around a centre.
CONFIG: {"fixed":{name:val}, "factors":{name:[low,centre,high]}, "toggles":{name:[normal,alternative]}}.
8% of runs use Crowd's own settings (tag O), 8% the exact centre (tag C), the rest are perturbed (tag P)."""
import sys,os,json,random,glob,re,subprocess as sp,threading
from concurrent.futures import ThreadPoolExecutor
H='/Users/ameya/Downloads/files/research/experiments/915_throughput/';C='/Users/ameya/Downloads/files/bin/cf_local/cases/'
SC='/private/tmp/claude-501/s/648241982013/scratchpad/doe/';os.makedirs(SC,exist_ok=True)
SD=dict(p23=.069,p06=.060,p10=.050,p03=.045,p14=.034,p04=.028,p17=.027,p16=.024,p22=.021,p15=.020,p02=.019,p25=.017,p01=.016,p21=.014,p09=.013,p19=.013,p18=.012,p12=.010,p05=.008,p08=.008,p11=.008)
if __name__=='__main__':
    out,cfg,n,W,panels=sys.argv[1:6];BIN=H+(sys.argv[6] if len(sys.argv)>6 else 'g_tune5');cf=json.load(open(cfg));json.dump(cf,open(H+out+'.cfg','w'))
    cases={f:[c for p in panels.split(',') for c in sorted(glob.glob(C+p+'/'+f+'_*.in'))] for f in SD}
    rng=random.Random(os.urandom(8));fam=list(SD);wt=[SD[f] for f in fam];lock=threading.Lock();h=open(H+out+'.jsonl','a')
    fx=','.join(f'{k}={v:g}' if abs(v)<1e6 else f'{k}={int(v)}' for k,v in cf['fixed'].items())
    def job(i):
        f=rng.choices(fam,wt)[0];c=rng.choice(cases[f]);seed=rng.randrange(1,10**9);u=rng.random();tag='O' if u<.08 else 'C' if u<.16 else 'P';z='';t=[fx] if tag!='O' else []
        for k,(l,m,hh) in cf['factors'].items():
            x=rng.choice((-1,0,0,1)) if tag=='P' else 0;z+='-0+'[x+1]
            if tag!='O':t.append(f'{k}={(l,m,hh)[x+1]:g}')
        for k,(a,b) in cf['toggles'].items():
            x=rng.random()<.2 if tag=='P' else False;z+='+' if x else '0'
            if tag!='O':t.append(f'{k}={int((a,b)[x])}')
        e=dict(os.environ,ROUTE_TL='1.25',ROUTE_RNG=str(seed),TUNE=','.join(x for x in t if x))
        p=sp.run([BIN],stdin=open(c),capture_output=True,env=e);o=SC+f'{out}_{os.getpid()}_{threading.get_ident()}.out';open(o,'wb').write(p.stdout)
        m=re.search(r'points: (\S+)',(s:=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout));y=float(m[1]) if m and 'valid: yes' in s else -1.
        with lock:h.write(json.dumps([os.path.relpath(c,C),seed,y,tag,z])+'\n');h.flush()
    with ThreadPoolExecutor(int(W)) as ex:list(ex.map(job,range(int(n))))
