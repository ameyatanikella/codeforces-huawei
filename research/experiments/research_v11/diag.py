# usage: diag.py INST OUT_A OUT_B  -> F components of both routes and their structural overlap
import sys,math
def load(path):
    t=open(path).read().split();i=0
    def nx():
        nonlocal i;i+=1;return t[i-1]
    N,L0,B=int(nx()),int(nx()),int(nx())
    Q=[];O=[];PIN=[];POUT=[]
    for _ in range(N): Q.append(float(nx()));O.append(int(nx()));PIN.append(int(nx()));POUT.append(int(nx()))
    S=[[float(nx()) for _ in range(N)] for _ in range(N)]
    R=[[float(nx()) for _ in range(N)] for _ in range(N)]
    M=int(nx());E=[(int(nx())-1,int(nx())-1) for _ in range(M)]
    W=[(int(nx())-1,int(nx())-1) for _ in range(N)]
    return dict(N=N,L0=L0,B=B,Q=Q,O=O,PIN=PIN,POUT=POUT,S=S,R=R)
def comp(I,p):
    G=sum(I['S'][a][b] for a,b in zip(p,p[1:]));Ek=sum(I['R'][a][b] for a,b in zip(p,p[1:]))
    ctx=I['L0'];c=0
    for a in p: c+=I['PIN'][a]*ctx+I['POUT'][a]*I['O'][a];ctx+=I['O'][a]
    QG=sum(I['Q'])+G
    return dict(logQG=math.log(QG),cost=c/I['B'],E=0.002*Ek,F=math.log(QG)-c/I['B']-0.002*Ek,G=G)
I=load(sys.argv[1])
pa=[int(x)-1 for x in open(sys.argv[2]).read().split()];pb=[int(x)-1 for x in open(sys.argv[3]).read().split()]
A=comp(I,pa);Bc=comp(I,pb)
la=set(zip(pa,pa[1:]));lb=set(zip(pb,pb[1:]))
common=len(la&lb)
# blocks of B = maximal runs of consecutive links shared with A
blocks=1+sum(1 for l in zip(pb,pb[1:]) if l not in la)
pos={v:i for i,v in enumerate(pa)}
disp=sorted(abs(pos[v]-i) for i,v in enumerate(pb))
print('%s dF=%+.5f dlogQG=%+.5f dcost=%+.5f dE=%+.5f | cost/B %.4f->%.4f | shared links %d/%d blocks %d | displacement median %d p90 %d max %d'%(
 sys.argv[1].split('/')[-1],Bc['F']-A['F'],Bc['logQG']-A['logQG'],-(Bc['cost']-A['cost']),-(Bc['E']-A['E']),A['cost'],Bc['cost'],common,len(pa)-1,blocks,disp[len(disp)//2],disp[int(.9*len(disp))],disp[-1]))
