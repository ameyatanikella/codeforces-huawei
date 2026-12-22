import sys,math,statistics as st
from region import load,parts,F,C
c,x,y=sys.argv[1:4];I=load(C+c+'.in');rs=[[int(q)-1 for q in l.split()] for l in open(f'sd8/{c}.all')];N=I.N;U=sum(a[0] for a in I.a)+100*(N-1);pt=lambda r:100*math.exp(F(I,r))/U
A,B=rs[int(x)],rs[int(y)];print(c,'points %.4f %.4f'%(pt(A),pt(B)))
for r in (A,B):
    Q,G,E,co=parts(I,r);print('  gain per link %.2f  cost/budget %.4f  risk %.2f | log parts: ln(Q+G) %.5f'%(G/(N-1),co/I.B,E,math.log(Q+G)))
pb={v:k for k,v in enumerate(B)};nb={B[k]:B[k+1] for k in range(N-1)};seg=[];s=0
for k in range(1,N+1):
    if k==N or nb.get(A[k-1])!=A[k]:seg.append((s,k));s=k
order=sorted(range(len(seg)),key=lambda i:pb[A[seg[i][0]]]);rank={i:q for q,i in enumerate(order)}
ratio=lambda s,e:sum(I.a[v][2] for v in A[s:e])/max(1,sum(I.a[v][1] for v in A[s:e]))
print(len(seg),'pieces; in A order: length@start in A -> start in B')
print(' '.join(f'{e-s}@{s}>{pb[A[s]]}' for s,e in seg))
