"""Test the reconstruction on permutations and triples including dummy ends."""
from itertools import combinations
import random
def pairs(s):return set(zip([-1]+s,s+[-1]))
def rotate(s,l,c,h):return s[:l]+s[c:h]+s[l:c]+s[h:]
rng=random.Random(865917)
trials=0;loops=0;partials=0;inverse=0;closed=0
for n in range(2,21):
 positions=list(combinations(range(n+1),3))
 for _ in range(14):
  p=list(range(n));rng.shuffle(p)
  for a,b,c in positions:
   path=rotate(p,a,b,c)
   cuts=[a,a+c-b,c]
   assert rotate(path,*cuts)==p
   src=[(path+[-1])[i-1]for i in cuts]
   dst=[(path+[-1])[i]for i in cuts]
   original={(src[j],dst[(j+1)%3])for j in range(3)}
   new=set(zip(src,dst))
   assert original==pairs(p)-pairs(path) and new==pairs(path)-pairs(p)
   child=rotate(path,*rng.choice(positions));trials+=1
   for old,end in [(original,child),(new,p)]:
    h=pairs(end)
    left={y:x for x,y in h};right=dict(h)
    for x,y in old:
     if x==-1 or y==-1:continue
     u,v=left[y],right[x]
     if u==x:
      assert v==y
      loops+=1;continue
     assert v!=y
     partials+=1
     g=p.index(x)+1 if end is child else path.index(x)+1
     s=p if end is child else path
     k=s.index(u)+1 if u!=-1 else 0
     j=s.index(v)if v!=-1 else n
     if j==k or not(g<j and(k<g or k>j)or g>j and j<k<g):continue
     result=rotate(s,*sorted((g,j,k)))
     assert (x,v)in pairs(result)and(u,y)in pairs(result)
     closed+=1
     if end is p:
      inverse+=1;assert result==p
print('verified',trials,'triples',partials,'recovered endpoints',loops,'restored',closed,'one-move shortcuts',inverse,'exact inverses')
