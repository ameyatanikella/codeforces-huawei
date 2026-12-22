import sys,glob,os
from anat3 import *
c=sys.argv[1];A,B0=sys.argv[2],sys.argv[3]
f=glob.glob(C+'relay1_fresh/'+c+'_s00*')[0];b=os.path.basename(f)[:-3];I=load(f);N=I[0]
rd=lambda n:[int(x)-1 for x in open(S+n.replace('_','_'+b+'_',1)+'.out').read().split()]
p,q=rd(A),rd(B0);pq=[0]*N
for k,v in enumerate(q):pq[v]=k
bl=[];k=0
while k<N:
    j=k
    while j+1<N and pq[p[j+1]]==pq[p[j]]+1:j+=1
    bl.append((k,j-k+1,pq[p[k]]));k=j+1
print(c,A,'%.3f'%ev(I,p)[4],B0,'%.3f'%ev(I,q)[4],'blocks',len(bl),'len>=5:',sum(1 for x in bl if x[1]>=5),'items in len>=5:',sum(x[1] for x in bl if x[1]>=5))
# inversions between blocks, weighted by items, by distance
inv=0;big=0
for i in range(len(bl)):
    for j in range(i+1,len(bl)):
        if bl[i][2]>bl[j][2]:
            inv+=bl[i][1]*bl[j][1]
            if min(bl[i][1],bl[j][1])>=5: big+=bl[i][1]*bl[j][1]
print('item inversions',inv,'of which both blocks>=5 long:',big)
print(' '.join(f'{a}+{l}>{x-a:+d}' for a,l,x in bl)[:2600])
# cumulative F difference along position (A minus B), in points
sc=100*math.exp(ev(I,p)[3])/(sum(I[3])+100*(N-1))
def prof(r):
    N,L0,B,Q,O,PI,PO,SS,R,E,W=I;q0=sum(Q);g=sum(SS[r[k]*N+r[k+1]] for k in range(N-1));cx=L0;o=[];t=0
    for k,v in enumerate(r):
        if k:t+=SS[r[k-1]*N+v]/(q0+g)-.002*R[r[k-1]*N+v]
        t-=(cx*PI[v]+O[v]*PO[v])/B;cx+=O[v];o.append(t)
    return o
a,b2=prof(p),prof(q)
print('running difference in points every N/20:',' '.join('%.3f'%((a[k]-b2[k])*sc) for k in range(N//20-1,N,N//20)))
