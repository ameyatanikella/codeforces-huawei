#!/usr/bin/env python3
"""mkpop.py DIR SCALE COUNT WORKERS case.. : COUNT short Crowd routes per case (SCALE = share of a judge run), one file per case"""
import sys,os,subprocess as sp
from concurrent.futures import ThreadPoolExecutor
H='/Users/ameya/Downloads/files/research/experiments/915_throughput/';C='/Users/ameya/Downloads/files/bin/cf_local/cases/'
d,sc,k,w=sys.argv[1],float(sys.argv[2]),int(sys.argv[3]),int(sys.argv[4]);os.makedirs(d,exist_ok=True);cs=sys.argv[5:]
def run(j):
    c,s=j;return sp.run([H+'g_crowd'],stdin=open(C+c+'.in'),capture_output=True,text=True,env=dict(os.environ,ROUTE_TL=str(1.26*sc),ROUTE_RNG=str(300+s*77))).stdout.split()
J=[(c,s) for c in cs for s in range(k)]
with ThreadPoolExecutor(w) as ex:R=list(ex.map(run,J))
for c in cs:open(f'{d}/{os.path.basename(c)}.pop','w').write('\n'.join(' '.join(r) for (a,_),r in zip(J,R) if a==c)+'\n')
