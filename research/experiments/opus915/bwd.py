import sys,os,re,glob,subprocess as sp,statistics as st
from concurrent.futures import ThreadPoolExecutor as T
C='../../../bin/cf_local/cases/';cs=[c for g in sys.argv[1].split(',') for c in sorted(glob.glob(C+g))];arms=sys.argv[2:]
def run(j):
    c,a=j;e=sp.run(['./bwd_emu'],stdin=open(c),capture_output=True,text=True,env=dict(os.environ,KMX='2',DBG='1',SF='.5',ROUTE_TL='4.75',**dict(x.split('=') for x in a.split('|')))).stderr
    m=re.findall(r'pass \d best ([-\d.]+) free ([-\d.]+)',e);return float(m[-1][1]) if m else float('nan')
J=[(c,a) for c in cs for a in arms]
with T(9) as ex: D=dict(zip(J,ex.map(run,J)))
F=sorted({c.split('/')[-1][:3] for c in cs});print('arm | '+' | '.join(F)+' | sum±se | wins')
for a in arms:
    m=[];se=0;w=0;n=0
    for f in F:
        v=[D[c,a]-D[c,arms[0]] for c in cs if c.split('/')[-1][:3]==f];m.append(st.mean(v));se+=st.variance(v)/len(v);w+=sum(x>0 for x in v);n+=len(v)
    print(a,'|',' | '.join('%+.3f'%x for x in m),'| %+.3f±%.3f | %d/%d'%(sum(m),se**.5,w,n))
