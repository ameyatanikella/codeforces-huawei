import sys,os,re,glob,subprocess as sp,statistics as st
from concurrent.futures import ThreadPoolExecutor as T
C='../../../bin/cf_local/cases/';cs=[c for g in sys.argv[1].split(',') for c in sorted(glob.glob(C+g))];H=sys.argv[2].split(',');W0=sys.argv[3]
def run(j):
    c,a=j;e=sp.run(['./bw_emu'],stdin=open(c),capture_output=True,text=True,env=dict(os.environ,KMX='2',DBG='1',SF='.5',ROUTE_TL='4.75',BK='0',W0=W0,HB=a)).stderr
    m=re.findall(r'pass (\d) best [-\d.]+ free ([-\d.]+) t ([\d.]+)',e);d={x[0]:(float(x[1]),float(x[2])) for x in m};return d.get('0',(0,0)),d.get('1',(0,0))
J=[(c,a) for c in cs for a in H]
with T(9) as ex: D=dict(zip(J,ex.map(run,J)))
g=[];o=[]
for c in cs:
    p0=[D[c,h][0][0] for h in H];p1=[D[c,h][1][0] for h in H];b=H.index('20');k=max(range(len(H)),key=lambda i:p0[i]);g.append((c.split('/')[-1][:3],p1[k]-p1[b]));o.append(max(p1)-p1[b])
    print(c.split('/')[-1][:7],'tiny',' '.join('%+.3f'%(x-p0[b]) for x in p0),'| full',' '.join('%+.3f'%(x-p1[b]) for x in p1),'| pick',H[k],'t0 %.2f'%D[c,'20'][0][1])
for f in sorted({x for x,_ in g}): print(f,'pick gain %+.3f'%st.mean(v for x,v in g if x==f),end='; ')
print('oracle %+.3f'%st.mean(o))
