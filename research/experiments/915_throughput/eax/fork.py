#!/usr/bin/env python3
"""fork.py OUT TL FIRST SECOND "forks" WORKERS: same start until the fork, then different luck. How much of the final spread is already decided?"""
import sys,os,glob,re,csv,subprocess as sp,statistics as st,collections
from concurrent.futures import ThreadPoolExecutor
out,tl,A,Bn,fk,W=sys.argv[1:7];A=int(A);Bn=int(Bn);fk=[float(x) for x in fk.split(',')];C='/Users/ameya/Downloads/files/bin/cf_local/cases/pA/';sc='/Users/ameya/Downloads/files/bin/scorer';SC='/private/tmp/claude-501/s/648241982013/scratchpad/fork/';os.makedirs(SC,exist_ok=True)
cs=sorted(os.path.basename(f)[:-4] for f in glob.glob('sd8/*.all'))
def calls(c):
    t=sp.run(['./g_fork'],stdin=open(C+c+'.in'),capture_output=True,text=True,env=dict(os.environ,TRACE='1',ROUTE_TL=tl)).stderr;return c,re.search(r'calls (\d+)',t)[1]
def run(j):
    c,a,f,b=j;o=f'{SC}{c}_{a}_{f}_{b}';p=sp.run(['./g_fork'],stdin=open(C+c+'.in'),capture_output=True,text=True,env=dict(os.environ,ROUTE_TL=tl,CALLS=K[c],ROUTE_RNG=str(100+a),FORK=str(f),SEED2=str(7*b+1),TRACE='1'));open(o,'w').write(p.stdout)
    t=sp.run([sc,C+c+'.in',o],capture_output=True,text=True).stdout;os.unlink(o);q=re.search(r'points: (\S+)',t);y=float(q[1]) if 'valid: yes' in t else -1
    tr=[l for l in p.stderr.split('\n') if l.startswith('TR')];return c,a,f,b,y,'|'.join(' '.join(l.split()[i] for i in (1,3,5,7)) for l in tr)
with ThreadPoolExecutor(int(W)) as ex:
    K=dict(ex.map(calls,cs));R=list(ex.map(run,[(c,a,f,b) for c in cs for a in range(A) for f in fk for b in range(Bn)]))
csv.writer(open(out+'.csv','w')).writerows(R)
print('fork | spread between different starts, spread within same start (x25 points) | share decided before the fork')
for f in fk:
    v=[]
    for c in cs:
        g=[[r[4] for r in R if r[0]==c and r[1]==a and r[2]==f] for a in range(A)];w=st.mean(st.variance(x) for x in g);m=st.variance([st.mean(x) for x in g])-w/Bn;v.append((max(m,0),w))
    b=st.mean(x[0] for x in v);w=st.mean(x[1] for x in v);print(f'{f:.2f} | {25*b**.5:.2f} {25*w**.5:.2f} | {b/(b+w):.0%}')
