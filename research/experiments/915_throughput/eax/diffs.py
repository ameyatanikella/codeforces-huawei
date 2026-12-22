# how two independent good routes differ: common sub-paths, how far they are displaced, and what single block moves would do
import glob,os,statistics as st,math,collections
from region import load,F,valid,C
for f in sorted(glob.glob('sd8/*.all')):
    c=os.path.basename(f)[:-4];I=load(C+c+'.in');rs=[[int(x)-1 for x in l.split()] for l in open(f)];N=I.N;U=sum(a[0] for a in I.a)+100*(N-1)
    pt=[math.exp(F(I,r))*100/U for r in rs];rows=[]
    for a in range(len(rs)):
        for b in range(a+1,len(rs)):
            A,B=rs[a],rs[b];pa={x:k for k,x in enumerate(A)};pb={x:k for k,x in enumerate(B)}
            nb={B[k]:B[k+1] for k in range(N-1)};com=sum(nb.get(A[k])==A[k+1] for k in range(N-1))
            seg=[];s=0
            for k in range(1,N+1):
                if k==N or nb.get(A[k-1])!=A[k]:seg.append((s,k));s=k
            # order of the common pieces in B, longest increasing run = pieces that keep their relative order
            order=[pb[A[s]] for s,e in seg];w=[e-s for s,e in seg];best=[0]*len(seg)
            for i in range(len(seg)):best[i]=w[i]+max([best[j] for j in range(i) if order[j]<order[i]] or [0])
            keep=max(best);disp=[abs(pa[x]-pb[x]) for x in A]
            rows.append((N-1-com,len(seg),N-keep,st.mean(disp),max(disp),sum(d>50 for d in disp)))
    q=[st.mean(r[i] for r in rows) for i in range(6)];mn=min(rows)
    print(f'{c} pts {min(pt):.3f}..{max(pt):.3f} | links that differ {q[0]:.0f} of {N-1} (closest pair {mn[0]}) common pieces {q[1]:.0f}, agents out of order {q[2]:.0f}, mean shift {q[3]:.1f}, max {q[4]:.0f}, shifted >50: {q[5]:.0f}')
