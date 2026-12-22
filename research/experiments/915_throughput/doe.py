#!/usr/bin/env python3
"""Vary every setting at once. doe.py OUT NRUNS WORKERS CENTER.json|- [BIN] [panel,panel..]
Each run: random case (families weighted by their run-to-run noise), random seed, every factor at
low/centre/high with probability 1/4,1/2,1/4. Appends one JSON line per run to OUT.jsonl."""
import sys,os,json,random,glob,re,subprocess as sp,threading
from concurrent.futures import ThreadPoolExecutor
H='/Users/ameya/Downloads/files/research/experiments/915_throughput/'
sys.path.insert(0,H)
from tunable import P
C='/Users/ameya/Downloads/files/bin/cf_local/cases/'
SC='/private/tmp/claude-501/s/648241982013/scratchpad/doe/'
os.makedirs(SC,exist_ok=True)
SD=dict(p23=.0602,p06=.0361,p03=.0350,p10=.0252,p17=.0222,p16=.0182,p02=.0163,p15=.0157,p04=.0144,p14=.0141,p18=.0130,p01=.0129,p09=.0127,p25=.0124,p22=.0121,p19=.0092,p11=.0087,p21=.0078,p08=.0048,p05=.0035,p12=.0031)
out,n,W,cen,*rest=sys.argv[1:]
BIN=rest[0] if rest else H+'tune_i'
panels=(rest[1] if len(rest)>1 else 'doe1_fresh,doe2_fresh,doe3_fresh').split(',')
TL=os.environ.get('DTL','1.1')
lev={k:list(v[1:3])+[v[0],v[3]] for k,v in P.items()}   # low,high,centre,isint
if cen!='-':
    for k,v in json.load(open(cen)).items(): lev[k]=v
cases={f:[c for p in panels for c in sorted(glob.glob(C+p+'/'+f+'_*.in'))] for f in SD}
rng=random.Random(os.urandom(8));fam=list(SD);wt=[max(SD[f],.006) for f in fam]
lock=threading.Lock();h=open(H+out+'.jsonl','a')
def job(i):
    f=rng.choices(fam,wt)[0];c=rng.choice(cases[f]);seed=rng.randrange(1,10**9);z={};t=[];base=rng.random()<.06
    for k,(l,u,m,isint) in lev.items():
        x=0 if base else rng.choice((-1,0,0,1));z[k]=x;v=(l,m,u)[x+1]
        t.append(f'{k}={int(v) if isint else round(v,6)}')
    e=dict(os.environ,ROUTE_TL=TL,ROUTE_RNG=str(seed),TUNE=','.join(t))
    p=sp.run(['nice','-n','10',BIN],stdin=open(c),capture_output=True,env=e)
    o=SC+f'{out}_{os.getpid()}_{threading.get_ident()}.out';open(o,'wb').write(p.stdout)
    s=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout
    m=re.search(r'points: (\S+)',s);y=float(m[1]) if m and 'valid: yes' in s else -1.
    with lock:
        h.write(json.dumps([os.path.relpath(c,C),seed,y,''.join('-0+'[x+1] for x in z.values())])+'\n');h.flush()
with ThreadPoolExecutor(int(W)) as ex: list(ex.map(job,range(int(n))))
