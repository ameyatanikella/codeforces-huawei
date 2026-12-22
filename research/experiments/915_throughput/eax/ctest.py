# ctest.py DIR WORKERS PICK "name|K=V .." ... : corridor search around finished routes (PICK-th run of each case)
import sys,os,glob,re,subprocess as sp
from concurrent.futures import ThreadPoolExecutor
d,W,pick,*arms=sys.argv[1:];arms=[a.split('|') for a in arms];C='/Users/ameya/Downloads/files/bin/cf_local/cases/'
fs=sorted(glob.glob(f'{d}/*.{pick}'))
def run(j):
    f,(n,k)=j;x=os.path.basename(f).rsplit('.',1)[0];c=glob.glob(C+'*/'+x+'.in')[0]
    t=sp.run(['./fb5c',c,'/dev/null'],capture_output=True,env=dict(os.environ,ROUTE=f,**dict(q.split('=') for q in k.split()))).stderr.decode()
    m=re.search(r'input (\S+) change (\S+) K (\d+).*total (\S+)',t);return x,n,float(m[1]),float(m[2]),int(m[3]),float(m[4])
with ThreadPoolExecutor(int(W)) as ex:R=list(ex.map(run,[(f,a) for f in fs for a in arms]))
for x in sorted({r[0] for r in R}):
    q=[r for r in R if r[0]==x];print(x,f'{q[0][2]:.4f} |',' '.join(f'{r[1]} {r[3] if r[3]>-5 else -9:+.4f}(K{r[4]})' for r in q))
for a in arms:
    z=[r for r in R if r[1]==a[0]];print(a[0].ljust(12),'improved %d/%d, mean gain when keeping the better %+.4f (x25 %+.2f), instr %.1e'%(sum(r[3]>1e-6 for r in z),len(z),sum(max(0,r[3]) for r in z)/len(z),25*sum(max(0,r[3]) for r in z)/len(z),sum(r[5] for r in z)/len(z)))
