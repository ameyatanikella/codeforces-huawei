#!/usr/bin/env python3
"""simrun.py OUT WORKERS SEEDS V1,V2,.. CASEFILE_OR_GLOB...: judge-length GCC runs, appended to OUT.csv; finished runs are skipped"""
import sys,os,glob,csv,re,threading,subprocess as sp
from concurrent.futures import ThreadPoolExecutor
D='/Users/ameya/Downloads/files/research/experiments/915_throughput/sim/';T='/private/tmp/claude-501/s/648241982013/scratchpad/sim/';os.makedirs(T,exist_ok=True)
def go(out,W,seeds,vs,cases):
    f=D+out+'.csv';done=set()
    if os.path.exists(f):done={tuple(r[:3]) for r in csv.reader(open(f))}
    jobs=[(c,v,s) for s in range(seeds) for c in cases for v in vs if (os.path.relpath(c,'/Users/ameya/Downloads/files'),v,str(s)) not in done]
    lock=threading.Lock();h=open(f,'a');w=csv.writer(h)
    def run(j):
        c,v,s=j;e=dict(os.environ)
        if s:e['ROUTE_RNG']=str(7001+s*911)
        o=f'{T}{out}_{os.getpid()}_{threading.get_ident()}.out'
        try:p=sp.run([D+'bin/'+v],stdin=open(c),capture_output=True,env=e,timeout=60);open(o,'wb').write(p.stdout);q=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout
        except sp.TimeoutExpired:q=''
        m=re.search(r'points: (\S+)',q);y=float(m[1]) if m and 'valid: yes' in q else -1.
        with lock:w.writerow([os.path.relpath(c,'/Users/ameya/Downloads/files'),v,s,y]);h.flush()
    with ThreadPoolExecutor(W) as ex:list(ex.map(run,jobs))
if __name__=='__main__':
    out,W,S,vs,*g=sys.argv[1:];go(out,int(W),int(S),vs.split(','),[c for x in g for c in sorted(glob.glob(x))])
