import sys,os
from concurrent.futures import ThreadPoolExecutor
from band import run,score
case=sys.argv[1];S=int(sys.argv[2])
with ThreadPoolExecutor(int(sys.argv[3])) as ex:R=list(ex.map(lambda s:run(case,5000+s*31),range(S)))
Y=[score(case,r,f'd{i}') for i,r in enumerate(R)];R=[[int(x) for x in r.split()] for r in R];n=len(R[0]);print(os.path.basename(case),'scores',' '.join('%.4f'%y for y in Y))
for a in range(S):
    for b in range(a+1,S):
        A,B=R[a],R[b];pa={u:i for i,u in enumerate(A)};pb={u:i for i,u in enumerate(B)};la=set(zip(A,A[1:]));lb=set(zip(B,B[1:]));sa=set();prof=[]
        for k in range(n):
            for x in(A[k],B[k]):sa^={x}
            prof.append(len(sa)//2)
        z=sorted(abs(pa[u]-pb[u]) for u in A);cuts=[k+1 for k in range(n-1) if prof[k]==0]
        print(f'  {a}-{b} score diff {Y[a]-Y[b]:+.4f} shared links {100*len(la&lb)/(n-1):.0f}%, moved >10: {sum(x>10 for x in z)}, >50: {sum(x>50 for x in z)}, median move {z[n//2]}, clean cut points {len(cuts)}; swapped-in agents at each tenth:',' '.join(str(prof[int(n*q/10)]) for q in range(1,10)))
