"""forkrun.py CASE WORKERS PARENTS KIDS F0,F0,..: how much of the final score is already decided at each point of a run"""
import sys,os,re,subprocess as sp
from concurrent.futures import ThreadPoolExecutor
case=sys.argv[1];W,PA,K=map(int,sys.argv[2:5]);fs=sys.argv[5].split(',')
def one(j):
    f,p=j;e=dict(os.environ,F0=f,KIDS=str(K),ROUTE_TL='1.26',ROUTE_RNG=str(300+p*41));x=sp.run(['./forkx'],stdin=open(case),capture_output=True,env=e,text=True).stderr
    m=re.search(r'parent walk (\S+) best (\S+) T (\S+)',x);return f,float(m[1]),float(m[2]),float(m[3]),[float(y) for y in re.findall(r'kid \d+ (\S+)',x)]
with ThreadPoolExecutor(W) as ex:R=list(ex.map(one,[(f,p) for f in fs for p in range(PA)]))
mean=lambda v:sum(v)/len(v)
print(os.path.basename(case),f'{PA} parents x {K} continuations')
for f in fs:
    q=[r for r in R if r[0]==f];g=mean([mean(r[4]) for r in q]);w=mean([sum((y-mean(r[4]))**2 for y in r[4])/(K-1) for r in q]);b=sum((mean(r[4])-g)**2 for r in q)/(PA-1)-w/K;b=max(b,0)
    c=0;mw=mean([r[1] for r in q]);cv=sum((r[1]-mw)*(mean(r[4])-g) for r in q);c=cv/((sum((r[1]-mw)**2 for r in q)*sum((mean(r[4])-g)**2 for r in q))**.5 or 1)
    print(f'  frozen at {f}: final mean {g:.4f}, still open sd {w**.5:.4f}, already decided sd {b**.5:.4f} ({100*b/(b+w or 1):.0f}% decided), T {mean([r[3] for r in q]):.4f}, walk level predicts final r={c:+.2f}')
