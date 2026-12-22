#!/usr/bin/env python3
"""parms.py OUT SEEDS WORKERS CASEGLOB "name|BIN|TUNE|TL" ... : paired comparison on plain cases, first arm = reference. parms.py OUT prints the table again.
Points per test; the last column scales to 25 tests."""
import sys,os,glob,re,csv,subprocess as sp,threading,collections,random
from concurrent.futures import ThreadPoolExecutor
H='/Users/ameya/Downloads/files/research/experiments/915_throughput/';SC='/private/tmp/claude-501/s/648241982013/scratchpad/arms/';os.makedirs(SC,exist_ok=True)
def table(out):
    d=collections.defaultdict(dict);order=[]
    for c,a,s,y in csv.reader(open(H+out+'.csv')):
        if a not in order:order.append(a)
        d[c,s][a]=float(y)
    ref=open(H+out+'.ref').read();bad=collections.Counter(a for q in d.values() for a,y in q.items() if y<0);R=[]
    for a in order:
        if a==ref:continue
        by=collections.defaultdict(list)
        for (c,s),q in d.items():
            if a in q and ref in q and q[a]>0 and q[ref]>0:by[c].append(q[a]-q[ref])
        m=[sum(v)/len(v) for v in by.values()];n=len(m)
        if n<3:continue
        x=sum(m)/n;se=(sum((z-x)**2 for z in m)/(n-1)/n)**.5;w=sum(z>1e-9 for z in m);l=sum(z<-1e-9 for z in m)
        R.append((a,x,se,n,sum(map(len,by.values())),w,l))
    for a,x,se,n,k,w,l in R:print(f'{a:12s} {x:+.4f}±{se:.4f}  t {x/(se or 1):+4.1f}  better/worse on {w}/{l} of {n} cases, {k} pairs  => {25*x:+.2f}±{25*se:.2f} per 25'+(f'  INVALID {bad[a]}' if bad[a] else ''))
    if bad[ref]:print('reference invalid',bad[ref])
if __name__=='__main__':
    if len(sys.argv)==2:table(sys.argv[1]);sys.exit()
    out,S,W,g,*arms=sys.argv[1:];arms=[(a+'|||').split('|')[:4] for a in arms]
    if not os.path.exists(H+out+'.ref'):open(H+out+'.ref','w').write(arms[0][0])
    f=H+out+'.csv';done={tuple(r[:3]) for r in csv.reader(open(f))} if os.path.exists(f) else set()
    cases=[c for x in g.split(',') for c in sorted(glob.glob(x))];jobs=[(c,a,s) for s in range(int(S)) for c in cases for a in arms if (os.path.basename(c),a[0],str(s)) not in done]
    lock=threading.Lock();h=open(f,'a');w=csv.writer(h)
    def run(j):
        c,(n,b,t,tl),s=j;e=dict(os.environ,ROUTE_TL=tl or '1.26',ROUTE_RNG=str(7001+s*911),TUNE=t)
        try:p=sp.run([H+(b or 'g_tune6')],stdin=open(c),capture_output=True,env=e,timeout=90).stdout
        except sp.TimeoutExpired:p=b''
        o=f'{SC}{out}_{os.getpid()}_{threading.get_ident()}.out';open(o,'wb').write(p);m=re.search(r'points: (\S+)',(q:=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout))
        with lock:w.writerow([os.path.basename(c),n,s,float(m[1]) if m and 'valid: yes' in q else -1.]);h.flush()
    with ThreadPoolExecutor(int(W)) as ex:list(ex.map(run,jobs))
    table(out)
