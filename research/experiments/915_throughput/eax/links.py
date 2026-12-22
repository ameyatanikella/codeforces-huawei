import sys,math,statistics as st,glob,os
from region import load,parts,F,C
def q(v,p):v=sorted(v);return v[min(len(v)-1,int(p*len(v)))]
for c in sys.argv[1:]:
    I=load(C+c+'.in');N=I.N;S=[[float(x) for x in r] for r in I.S];R=[[float(x) for x in r] for r in I.R]
    rk={k:st.mean(sorted((S[i][j] for j in range(N) if j!=i),reverse=True)[k-1] for i in range(N)) for k in (1,2,3,5,10,24,50,100,250)}
    rs=[[int(x)-1 for x in l.split()] for l in open(f'sd8/{c}.all')][0];g=[S[rs[k]][rs[k+1]] for k in range(N-1)];rank=[sorted(S[rs[k]],reverse=True).index(S[rs[k]][rs[k+1]])+1 for k in range(N-1)]
    ri=[sorted((S[i][rs[k+1]] for i in range(N)),reverse=True).index(S[rs[k]][rs[k+1]])+1 for k in range(N-1)]
    O=[a[1] for a in I.a];P=[a[2] for a in I.a]
    print(c,'N',N,'edges',len(I.E),'| k-th best gain:',' '.join(f'{k}:{v:.0f}' for k,v in rk.items()),'| gains used: 10%% %.0f median %.0f 90%% %.0f'%(q(g,.1),q(g,.5),q(g,.9)),'| rank used (out/in): median %d/%d, 90%% %d/%d, 99%% %d/%d'%(q(rank,.5),q(ri,.5),q(rank,.9),q(ri,.9),q(rank,.99),q(ri,.99)),'| risk mean used %.3f all %.3f'%(st.mean(R[rs[k]][rs[k+1]] for k in range(N-1)),st.mean(map(st.mean,R))))
    print('    tokens 10/50/90%:',q(O,.1),q(O,.5),q(O,.9),' price',q(P,.1),q(P,.5),q(P,.9),' window width 10/50/90%:',*(q([h-l+1 for l,h in I.w],p) for p in (.1,.5,.9)))
    print('    row of one agent, sorted:',' '.join('%.0f'%x for x in sorted(S[rs[N//2]],reverse=True)[:60:3]))
