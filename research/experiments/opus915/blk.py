import sys;sys.argv=['x','1.4','']
src=open('val.py').read().split("for c in sys.argv[2]")[0];exec(src)
S='/private/tmp/claude-501/s/292645140095/scratchpad/'
import os
for c,seeds in (('confirm372/p06_s02_N497.in',range(300,309)),('confirm372/p23_s00_N497.in',range(300,309)),('confirm372/p10_s00_N497.in',range(300,309))):
    D=load(c);N=D[0];P=[np.array([int(v)-1 for v in open(S+f'tr{c.replace("/","_")}{s}').read().split()]) for s in seeds]
    sc=[100*q*np.exp(-k-.002*e) for q,k,e in (ev(D,r) for r in P)];o=np.argsort(sc);b=P[o[-1]];w=P[o[0]]
    pb=np.argsort(b);Q,O,I,U=D[3].T
    # blocks of w: maximal runs consecutive in b
    bl=[];s=0
    for k in range(1,N+1):
        if k==N or pb[w[k]]!=pb[w[k-1]]+1: bl.append((s,k));s=k
    print(c,'best %.3f bad %.3f blocks %d'%(sc[o[-1]],sc[o[0]],len(bl)),'sizes',sorted([e-s for s,e in bl],reverse=True)[:14])
    mv=[(e-s,s,int(pb[w[s]]),O[w[s:e]].sum()/max(1,I[w[s:e]].sum())) for s,e in bl if e-s>=3]
    print('  len@bad->best ratioO/PIN:',' '.join('%d@%d->%d(%.2f)'%m for m in mv))
    print('  smith ratio by decile best:',' '.join('%.2f'%(O[b[k:k+N//10]].sum()/I[b[k:k+N//10]].sum()) for k in range(0,N-N//10+1,N//10)))
