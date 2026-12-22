#!/usr/bin/env python3
"""fixedwork.py OUT SEEDS WORKERS CASEGLOB STEP "name|BIN|TUNE" ... : paired comparison at the SAME number of search steps (step clock), so cost does not matter"""
import sys,os,glob,re,csv,subprocess as sp,threading
from concurrent.futures import ThreadPoolExecutor
from parms import table,H,SC
out,S,W,g,step,*arms=sys.argv[1:];arms=[(a+'||').split('|')[:3] for a in arms]
if not os.path.exists(H+out+'.ref'):open(H+out+'.ref','w').write(arms[0][0])
f=H+out+'.csv';done={tuple(r[:3]) for r in csv.reader(open(f))} if os.path.exists(f) else set()
cases=[c for x in g.split(',') for c in sorted(glob.glob(x))];jobs=[(c,a,s) for s in range(int(S)) for c in cases for a in arms if (os.path.basename(c),a[0],str(s)) not in done]
lock=threading.Lock();h=open(f,'a');w=csv.writer(h);I={}
def run(j):
    c,(n,b,t),s=j;e=dict(os.environ,FAKE_STEP=step,STAT='1',ROUTE_RNG=str(7001+s*911),TUNE=t,WIDE=t)
    q=sp.run([H+b],stdin=open(c),capture_output=True,env=e,timeout=300);p=q.stdout;z=re.search(rb'instr (\S+)',q.stderr)
    o=f'{SC}{out}_{os.getpid()}_{threading.get_ident()}.out';open(o,'wb').write(p);v=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout;m=re.search(r'points: (\S+)',v)
    with lock:w.writerow([os.path.basename(c),n,s,float(m[1]) if m and 'valid: yes' in v else -1.]);h.flush();I.setdefault(n,[]).append(float(z[1]) if z else 0)
with ThreadPoolExecutor(int(W)) as ex:list(ex.map(run,jobs))
table(out);r=I.get(arms[0][0])
if r:print('instructions vs reference: '+'  '.join(f'{k} {sum(v)/len(v)/(sum(r)/len(r)):.2f}x' for k,v in I.items()))
