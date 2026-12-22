"""Check all boundaries of the centered cut scan and exact survival
inside an old coalition before combining the two experiments."""
import random
def check():
 rng=random.Random(61479)
 count=agree=0
 for N in range(1,42):
  for mn in range(0,N+1):
   for mx in range(mn,N+1):
    for k in range(mn,mx+1):
     for side in [True,False]:
      v=[]
      for t in range(mx-mn+1):
       step=(t+1)>>1;inside=min(k-mn,mx-k)
       w=k+((step if side==(t%2==1) else -step)if t<=2*inside else (1 if k-mn<mx-k else -1)*(t-inside))
       v.append(w)
      assert sorted(v)==list(range(mn,mx+1)) and len(set(v))==len(v) and v[0]==k
      count+=1
  for _ in range(60):
   spans={};orig=list(range(N));rng.shuffle(orig)
   k=0
   while k<N:
    e=min(N,k+rng.randrange(1,17))
    for i in range(k,e):spans[orig[i]]=orig[k:e]
    k=e
   s=orig[:]
   for r in range(4):
    a=rng.randrange(N);h=rng.randrange(N);s[a],s[h]=s[h],s[a]
   for rev in [False,True]:
    p=s[::-1]if rev else s;before=orig[::-1]if rev else orig
    for x in p:
     for di in [1,-1]:
      seq=spans[x][::-1]if rev else spans[x]
      rank=seq.index(x);at=p.index(x);old=before.index(x)
      k=len(seq)-rank if di==1 else rank+1
      y=1
      while y<k and 0<=at+y*di<N and before.index(p[at+y*di])==old+y*di:y+=1
      best=max(r for r in range(1,k+1)if all(0<=at+di*i<N and p[at+di*i]==seq[rank+di*i] for i in range(r)))
      assert y==best;agree+=1
 print(count,'centered scans;',agree,'preserved group lengths, both orientations.')
if __name__=='__main__':check()
