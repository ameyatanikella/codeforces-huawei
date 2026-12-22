import subprocess as sp,os,sys,re
from concurrent.futures import ThreadPoolExecutor as T
import numpy as np
C='../../../bin/cf_local/cases/';S='/private/tmp/claude-501/s/292645140095/scratchpad/'
cs=sys.argv[2].split(',');K=range(300,300+int(sys.argv[3]))
def run(j):
    c,s=j;f=S+f'tr{c.replace("/","_")}{s}'
    r=sp.run(['./tr_emu'],stdin=open(C+c),capture_output=True,env=dict(os.environ,ROUTE_TL=sys.argv[1],ROUTE_RNG=str(s)));open(f,'wb').write(r.stdout)
    o=sp.run(['../../../bin/scorer',C+c,f],capture_output=True,text=True).stdout
    return c,[float(x) for x in r.stderr.split()],float(re.search(r'points: ([\d.]+)',o)[1])
with T(9) as ex: R=list(ex.map(run,[(c,s) for c in cs for s in K]))
print('corr of level at progress f with final score; sd final\nf      '+' '.join('%5.2f'%(.05*(i+1)) for i in range(1,19,1)))
acc=[]
for c in cs:
    X=[(a,b) for cc,a,b in R if cc==c];n=min(len(a) for a,_ in X);A=np.array([a[:n] for a,_ in X]);y=np.array([b for _,b in X])
    r=[np.corrcoef(A[:,i],y)[0,1] for i in range(1,min(n,19))];acc.append(r+[np.nan]*(18-len(r)))
    print(c[-15:-9],' '.join('%+5.2f'%v for v in r),'sd %.3f'%y.std(ddof=1))
print('mean  ',' '.join('%+5.2f'%v for v in np.nanmean(np.array(acc),0)))
