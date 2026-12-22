import subprocess as sp,os,re,sys,statistics as st
from concurrent.futures import ThreadPoolExecutor as T
C='../../../bin/cf_local/cases/';SC='../../../bin/scorer';S='/private/tmp/claude-501/s/292645140095/scratchpad/'
TLp=sys.argv[1];NP=int(sys.argv[2]);UP=sys.argv[3]
cases=sys.argv[4].split(',')
def score(c,b):
    f=S+str(abs(hash((c,b,os.urandom(4)))));open(f,'wb').write(b)
    o=sp.run([SC,C+c,f],capture_output=True,text=True).stdout;os.remove(f);return float(re.search(r'points: ([\d.]+)',o)[1])
def par(j):
    c,s,t=j;o=sp.run(['./base_emu'],stdin=open(C+c),capture_output=True,env=dict(os.environ,ROUTE_TL=t,ROUTE_RNG=str(s))).stdout
    return c,s,t,o,score(c,o)
def mrg(j):
    c,ps=j;f=S+'u'+c.replace('/','_');open(f,'w').write('\n'.join(' '.join(p.decode().split()) for p in ps)+'\n')
    e=sp.run(['./un_cpu'],stdin=open(C+c),capture_output=True,text=True,env=dict(os.environ,DBG='1',KMX='2',SF='.6',ROUTE_TL='9',UP=UP,UN=f)).stderr
    return c,re.findall(r'pass (\d) best ([-\d.]+) free [-\d.]+ t ([\d.]+)',e)
with T(9) as ex: R=list(ex.map(par,[(c,100+s,TLp) for c in cases for s in range(NP)]+[(c,100+s,'4.75') for c in cases for s in range(2)]))
with T(6) as ex: M=dict(ex.map(mrg,[(c,[o for cc,s,t,o,_ in R if cc==c and t==TLp]) for c in cases]))
for c in cases:
    P=sorted((x for cc,s,t,o,x in R if cc==c and t==TLp),reverse=True);L=st.mean(x for cc,s,t,o,x in R if cc==c and t=='4.75')
    print(c[-15:-3],'long %.3f | parents best %+.3f mean %+.3f |'%(L,P[0]-L,st.mean(P)-L),' '.join('p%s %+.3f @%s'%(a,float(b)-L,t) for a,b,t in M[c]),flush=True)
