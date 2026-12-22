import sys
from anat3 import *
c=sys.argv[1];f=glob.glob(C+'relay1_fresh/'+c+'_s00*')[0];b=os.path.basename(f)[:-3];I=load(f)
N,L0,B,Q,O,PI,PO_,SS,RR,E,W=I;R=[]
for o in glob.glob(S+'*_'+b+'_*.out'):
    if not re.match(r'(int1|deep64|knob8)_',os.path.basename(o)):continue
    p=[int(x)-1 for x in open(o).read().split()]
    if len(p)==N:R.append((ev(I,p)[4],p))
R.sort(key=lambda x:-x[0]);p=R[0][1];g=sum(SS[p[k]*N+p[k+1]] for k in range(N-1))+sum(Q)
print(c,'points',round(R[0][0],3),'one S unit = %.2e in F; typical link'%(1/g),round(mean([SS[p[k]*N+p[k+1]] for k in range(N-1)]),1))
a=[0]*(N+1);q=[0]*(N+1)
for k,v in enumerate(p):a[k+1]=a[k]+O[v];q[k+1]=q[k]+PI[v]
print('share of token/price mass before position k:',' '.join(f'{k}:{a[k]/a[N]:.2f}/{q[k]/q[N]:.2f}' for k in range(0,N+1,45)))
items=[int(x) for x in sys.argv[2].split(',')]
for i in items:
    k0=p.index(i);base=None;o=[]
    for k in range(0,N,31):
        # cost of i if it sits before position k (others keep their order)
        A=a[k]-(O[i] if k>k0 else 0);Z=q[N]-q[k]-(PI[i] if k<=k0 else 0);o.append((PI[i]*A+O[i]*Z)/B)
    m=min(o);print(f'item {i} at {k0}: extra cost in S units at each 31st position:',' '.join('%.0f'%((x-m)*g) for x in o))
