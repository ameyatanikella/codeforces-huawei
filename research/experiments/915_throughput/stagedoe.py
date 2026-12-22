#!/usr/bin/env python3
"""stagedoe.py OUT NRUNS WORKERS CONFIG.json CASEGLOB[,..] [BIN]: sweep a few settings. CONFIG {"fixed":{..},"factors":{name:[low,centre,high]}}.
10% Crowd as is (O), 10% centre (C), rest perturbed (P). stagedoe.py OUT prints the fit."""
import sys,os,json,random,glob,re,subprocess as sp,threading,collections
from concurrent.futures import ThreadPoolExecutor
H='/Users/ameya/Downloads/files/research/experiments/915_throughput/';SC='/private/tmp/claude-501/s/648241982013/scratchpad/doe/';os.makedirs(SC,exist_ok=True)
def report(out):
    cf=json.load(open(H+out+'.cfg'));names=list(cf['factors']);by=collections.defaultdict(list);bad=0
    for l in open(H+out+'.jsonl'):
        c,s,y,t,z=json.loads(l)
        if y>0:by[c].append((y,t,z))
        else:bad+=1
    D=[]
    for c,v in by.items():
        P=[y for y,t,z in v if t=='P']
        if len(P)<3:continue
        m=sum(P)/len(P);k=(len(P)/(len(P)-1))**.5;D+=[((y-m)*(k if t=='P' else 1),t,z) for y,t,z in v]
    P=[(e,z) for e,t,z in D if t=='P'];mu=lambda v:sum(v)/len(v) if v else 0.;s=(sum(e*e for e,_ in P)/len(P))**.5;clip=3*s;P=[(max(-clip,min(clip,e)),z) for e,z in P]
    A={t:[e for e,q,_ in D if q==t] for t in 'OC'};d=mu(A['C'])-mu(A['O']);sd=s*(1/max(1,len(A['C']))+1/max(1,len(A['O'])))**.5
    print(f'{out}: {len(P)} perturbed, {len(A["O"])} Crowd, {len(A["C"])} centre, invalid {bad}, noise {s:.3f}. Centre minus Crowd {d:+.4f}±{sd:.4f} per test ({25*d:+.2f}±{25*sd:.2f} per 25)')
    for k,n in enumerate(names):
        g={x:[e for e,z in P if z[k]==x] for x in '-0+'};a,b,c=(mu(g[x]) for x in '-0+');na,nb,nc=(max(1,len(g[x])) for x in '-0+');sl=(c-a)/2;se=s*(1/na+1/nc)**.5/2;be=(a+c)/2-b;bs=s*(1/na/4+1/nc/4+1/nb)**.5;l,m,h=cf['factors'][n]
        print(f'  {n:9s} {l:g}|{m:g}|{h:g}'.ljust(32),f'slope {sl:+.4f} t {sl/se:+4.1f}   bend {be:+.4f} t {be/bs:+4.1f}')
if __name__=='__main__':
    if len(sys.argv)==2:report(sys.argv[1]);sys.exit()
    out,n,W,cfg,g=sys.argv[1:6];BIN=H+(sys.argv[6] if len(sys.argv)>6 else 'g_tune7');cf=json.load(open(cfg));json.dump(cf,open(H+out+'.cfg','w'));cases=[c for x in g.split(',') for c in sorted(glob.glob(x))]
    rng=random.Random(os.urandom(8));lock=threading.Lock();h=open(H+out+'.jsonl','a');fx=[f'{k}={v:g}' for k,v in cf['fixed'].items()]
    def job(i):
        with lock:c=rng.choice(cases);seed=rng.randrange(1,10**9);u=rng.random();tag='O' if u<.10 else 'C' if u<.20 else 'P';X=[rng.choice((-1,0,0,1)) if tag=='P' else 0 for _ in cf['factors']]
        t=[] if tag=='O' else fx+[f'{k}={v[x+1]:.5g}' for (k,v),x in zip(cf['factors'].items(),X)]
        try:p=sp.run([BIN],stdin=open(c),capture_output=True,env=dict(os.environ,ROUTE_TL='1.26',ROUTE_RNG=str(seed),TUNE=','.join(t)),timeout=90).stdout
        except sp.TimeoutExpired:p=b''
        o=SC+f'{out}_{os.getpid()}_{threading.get_ident()}.out';open(o,'wb').write(p);m=re.search(r'points: (\S+)',(q:=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout));y=float(m[1]) if m and 'valid: yes' in q else -1.
        with lock:h.write(json.dumps([os.path.basename(c),seed,y,tag,''.join('-0+'[x+1] for x in X)])+'\n');h.flush()
    with ThreadPoolExecutor(int(W)) as ex:list(ex.map(job,range(int(n))))
    report(out)
