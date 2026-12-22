#!/usr/bin/env python3
"""fuse.py DIR GROUPSIZE TL WORKERS GLOB [BONUS]: lock the links shared by a group of independent routes, solve again, compare with the best parent"""
import sys,os,glob,re,subprocess as sp,statistics as st
from concurrent.futures import ThreadPoolExecutor
d,m,tl,W,g=sys.argv[1:6];m=int(m);bonus=sys.argv[6] if len(sys.argv)>6 else '30';C='/Users/ameya/Downloads/files/bin/cf_local/cases/pA/';sc='/Users/ameya/Downloads/files/bin/scorer';SC='/private/tmp/claude-501/s/648241982013/scratchpad/reg/'
def score(c,f):
    t=sp.run([sc,C+c+'.in',f],capture_output=True,text=True).stdout;q=re.search(r'points: (\S+)',t);return float(q[1]) if 'valid: yes' in t else -1
cs=sorted(os.path.basename(f)[:-4] for x in g.split(',') for f in glob.glob(f'{d}/{x}.all'));J=[(c,k) for c in cs for k in range(8//m)]
def run(j):
    c,k=j;par=[f'{d}/{c}.{s}' for s in range(k*m+1,k*m+m+1)];f=f'{SC}fuse_{d}_{c}_{m}_{k}_{tl}';open(f,'w').write('\n'.join(open(p).read() for p in par))
    p=sp.run(['./g_fix'],stdin=open(C+c+'.in'),capture_output=True,text=True,env=dict(os.environ,FIX=f,FIXM=str(m),ROUTE_TL=tl,BONUS=bonus,ROUTE_RNG=str(k+5)));open(f+'.o','w').write(p.stdout);y=score(c,f+'.o');os.unlink(f);os.unlink(f+'.o')
    return c,k,[score(c,q) for q in par],y,re.search(r'locked (\d+)',p.stderr)[1]
allm={c:st.mean(score(c,f'{d}/{c}.{s}') for s in range(1,9)) for c in cs}
with ThreadPoolExecutor(int(W)) as ex:R=list(ex.map(run,J))
A=[];B=[]
for c in cs:
    q=[r for r in R if r[0]==c];A+=[r[3]-allm[c] for r in q];B+=[max(r[2])-allm[c] for r in q]
    print(c,'locked',' '.join(r[4] for r in q),'| best parent',' '.join('%+.3f'%(max(r[2])-allm[c]) for r in q),'| after merging',' '.join('%+.3f'%(r[3]-allm[c]) for r in q))
print(f'groups of {m}, merge time {tl}: x25 vs one run: best parent {25*st.mean(B):+.2f}, merged {25*st.mean(A):+.2f}, better of both {25*st.mean(max(a,b) for a,b in zip(A,B)):+.2f}')
