import sys,numpy as np,subprocess as sp,os,re
from concurrent.futures import ThreadPoolExecutor as T
C='../../../bin/cf_local/cases/';S='/private/tmp/claude-501/s/292645140095/scratchpad/'
def mk(c):
    x=open(C+c).read().split();N,L0,B=map(int,x[:3]);q=3+4*N;A=[x[3+4*i:7+4*i] for i in range(N)]
    M1=np.array(x[q:q+N*N],object).reshape(N,N).T;q+=N*N;M2=np.array(x[q:q+N*N],object).reshape(N,N).T;q+=N*N;M=int(x[q]);q+=1
    E=[x[q+2*i:q+2*i+2] for i in range(M)];q+=2*M;W=[x[q+2*i:q+2*i+2] for i in range(N)]
    a0=sum(int(a[2])*L0+int(a[1])*int(a[3]) for a in A);a1=sum(int(a[1])*L0+int(a[2])*int(a[3]) for a in A)
    f=S+'rev_'+c.replace('/','_')
    with open(f,'w') as o:
        o.write(f'{N} {L0} {B}\n');o.writelines(f'{a[0]} {a[2]} {a[1]} {a[3]}\n' for a in A)
        for Z in (M1,M2):o.writelines(' '.join(r)+'\n' for r in Z)
        o.write(f'{M}\n');o.writelines(f'{e[1]} {e[0]}\n' for e in E);o.writelines(f'{N+1-int(w[1])} {N+1-int(w[0])}\n' for w in W)
    return f,np.exp((a1-a0)/B)
def run(j):
    c,d,w=j;f,k=(C+c,1.) if d=='f' else rv[c]
    e=sp.run(['./wide'],stdin=open(f),capture_output=True,text=True,env=dict(os.environ,KMX='2',DBG='1',WW=str(w))).stderr
    m=re.findall(r'pass 1 best ([-\d.]+)',e);return c,d,w,float(m[0])*k if m else float('nan')
cs=sys.argv[2].split(',')
with T(9) as ex: rv=dict(zip(cs,ex.map(mk,cs)));R=list(ex.map(run,[(c,d,int(w)) for w in sys.argv[1].split(',') for c in cs for d in 'fb']))
D={(c,d,w):v for c,d,w,v in R}
for c in cs: print(c,' '.join('W%s fwd %.3f back %+.3f'%(w,D[c,'f',int(w)],D[c,'b',int(w)]-D[c,'f',int(w)]) for w in sys.argv[1].split(',')))
