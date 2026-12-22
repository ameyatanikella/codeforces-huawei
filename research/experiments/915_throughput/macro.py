import sys
from anat3 import *
c=sys.argv[1];n=int(sys.argv[2]) if len(sys.argv)>2 else 26
f=glob.glob(C+'relay1_fresh/'+c+'_s00*')[0];b=os.path.basename(f)[:-3];I=load(f);N=I[0];O,PI,W=I[4],I[5],I[10]
R=[]
for o in glob.glob(S+'*_'+b+'_*.out'):
    if not re.match(r'(int1|deep64|knob8)_',os.path.basename(o)):continue
    p=[int(x)-1 for x in open(o).read().split()]
    if len(p)==N:R.append((ev(I,p)[4],p))
R.sort(key=lambda x:-x[0]);R=[R[i] for i in range(0,len(R),max(1,len(R)//14))]
mo,mp=mean(O),mean(PI);w=[(PI[i]*mo+O[i]*mp)/(2*mo*mp) for i in range(N)]
pos=[]
for y,p in R:
    q=[0]*N
    for k,v in enumerate(p):q[v]=k
    pos.append(q)
var=sorted(range(N),key=lambda i:-w[i]*sd([q[i] for q in pos]))[:n]
var.sort(key=lambda i:mean([q[i] for q in pos]))
print('item: weight O/mean PIN/mean window |',' '.join('%.3f'%y for y,_ in R))
for i in var: print(f'{i:4d} {w[i]:5.2f} {O[i]/mo:5.2f} {PI[i]/mp:5.2f} [{W[i][0]:3d},{W[i][1]:3d}] |',' '.join('%6d'%q[i] for q in pos))
