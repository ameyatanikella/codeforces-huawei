#!/usr/bin/env python3
"""lean.py OUT NRUNS WORKERS CASEGLOB[,..] BIN TL "name=off|on" ... : flip every part on/off at random in each run. lean.py OUT prints main effects (on -> off means dropping the part) and the largest pairs."""
import sys,os,json,random,glob,re,subprocess as sp,threading,collections
from concurrent.futures import ThreadPoolExecutor
H='/Users/ameya/Downloads/files/research/experiments/915_throughput/';SC='/private/tmp/claude-501/s/648241982013/scratchpad/lean/';os.makedirs(SC,exist_ok=True)
def report(out,pairs=6):
    names=json.load(open(H+out+'.lean'));by=collections.defaultdict(list);bad=0
    for l in open(H+out+'.leanl'):
        c,s,y,z=json.loads(l)
        if y>0:by[c].append((y,z))
        else:bad+=1
    D=[]
    for c,v in by.items():
        if len(v)<4:continue
        m=sum(y for y,_ in v)/len(v);k=(len(v)/(len(v)-1))**.5;D+=[((y-m)*k,z) for y,z in v]
    s=(sum(e*e for e,_ in D)/len(D))**.5;cl=3*s;D=[(max(-cl,min(cl,e)),z) for e,z in D];s=(sum(e*e for e,_ in D)/len(D))**.5;n=len(D)
    print(f'{out}: {n} runs, {bad} invalid, noise per run {25*s:.2f} per 25; effect of switching each part OFF, per 25 wide cases (±{25*2*s/n**.5:.3f})')
    mu=lambda v:sum(v)/len(v) if v else 0
    for i,nm in enumerate(names):
        e=25*(mu([x for x,z in D if z[i]=='0'])-mu([x for x,z in D if z[i]=='1']));print(f'  {nm[0]:9s} {e:+.3f}  t {e/(50*s/n**.5):+.1f}')
    R=[]
    for i in range(len(names)):
        for j in range(i):
            e=25*(mu([x for x,z in D if z[i]==z[j]])-mu([x for x,z in D if z[i]!=z[j]]));R.append((abs(e),e,names[j][0],names[i][0]))
    R.sort(reverse=True);print('  largest pair effects:',' '.join(f'{a}*{b} {e:+.2f}' for _,e,a,b in R[:pairs]))
if __name__=='__main__':
    if len(sys.argv)==2:report(sys.argv[1]);sys.exit()
    out,n,W,g,BIN,TL,*fac=sys.argv[1:];names=[(f.split('=')[0],)+tuple(f.split('=',1)[1].split('|')) for f in fac];json.dump(names,open(H+out+'.lean','w'));cases=[c for x in g.split(',') for c in sorted(glob.glob(x))]
    rng=random.Random(os.urandom(8));lock=threading.Lock();h=open(H+out+'.leanl','a');order=[]
    def job(i):
        with lock:
            if not order:order.extend(rng.sample(cases,len(cases)))
            c=order.pop();seed=rng.randrange(1,10**9);z=''.join(rng.choice('01') for _ in names)
        t=','.join(f'{k}={(off,on)[int(b)]}' for (k,off,on),b in zip(names,z))
        try:p=sp.run([H+BIN],stdin=open(c),capture_output=True,env=dict(os.environ,ROUTE_TL=TL,ROUTE_RNG=str(seed),TUNE=t),timeout=120).stdout
        except sp.TimeoutExpired:p=b''
        o=SC+f'{out}_{os.getpid()}_{threading.get_ident()}.out';open(o,'wb').write(p);q=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout;m=re.search(r'points: (\S+)',q);y=float(m[1]) if m and 'valid: yes' in q else -1.
        with lock:h.write(json.dumps([os.path.basename(c),seed,y,z])+'\n');h.flush()
    with ThreadPoolExecutor(int(W)) as ex:list(ex.map(job,range(int(n))))
    report(out)
