import sys,os,re,subprocess as sp,tempfile
from concurrent.futures import ThreadPoolExecutor
R='/Users/ameya/Downloads/files/';C=R+'bin/cf_local/cases/';T='/private/tmp/claude-501/s/292645140095/scratchpad/';os.makedirs(T,exist_ok=True)
def run(f,tl,**e): return sp.run(['./bk_cpu'],stdin=open(f),capture_output=True,text=True,env=dict(os.environ,ROUTE_TL=str(tl),**e))
def score(f,o):
    p=T+f'{os.getpid()}_{abs(hash((f,o)))}.o';open(p,'w').write(o);q=sp.run([R+'bin/scorer',f,p],capture_output=True,text=True).stdout;os.remove(p)
    return float(re.search(r'points: (\S+)',q)[1])
def job(a):
    c,ws=a;f=C+c;o=run(f,2.2).stdout;b=score(f,o);pos={int(v):k+1 for k,v in enumerate(o.split())}
    L=open(f).read().rstrip('\n').split('\n');n=int(L[0].split()[0]);r=[c[:22],f'{b:.4f}']
    for w in ws:
        g=T+c.replace('/','_')+f'.{w}'
        W=[list(map(int,x.split())) for x in L[-n:]]
        W=[(max(l,pos[i+1]-w),min(h,pos[i+1]+w)) for i,(l,h) in enumerate(W)]
        open(g,'w').write('\n'.join(L[:-n]+[f'{l} {h}' for l,h in W])+'\n')
        z=run(g,5,KMX='2',BK='999',DBG='1',SF='.5');s=re.findall(r'free (\S+) t (\S+)',z.stderr);r.append(f'w{w}: {float(s[-1][0])-b:+.4f} ({s[-1][1]}s)');os.remove(g)
    return ' '.join(r)
with ThreadPoolExecutor(8) as ex:
    for x in ex.map(job,[(f'confirm371/{p}_s0{s}_{n}.in',(15,30,50)) for p,n in (('p02','N406'),('p04','N335'),('p06','N497'),('p10','N497'),('p17','N406'),('p08','N332'),('p23','N497')) for s in (0,1)]): print(x,flush=True)
