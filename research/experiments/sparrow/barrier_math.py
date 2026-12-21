"""The second block swap may proceed only if it repairs every crossing
precedence created by the first, and creates none of its own. Verify
this characterization against recomputation on complete permutations."""
from itertools import combinations
import random
rng=random.Random(3875961)
def rot(p,a,b,d):return p[:a]+p[b:d]+p[a:b]+p[d:]
def run():
 tests=repairs=novel=0
 for n in range(3,11):
  base=list(range(n));moves=list(combinations(range(n+1),3))
  for it in range(44):
   p=rng.choice([.08,.25,.55,.90])
   links=[q for q in combinations(base,2)if rng.random()<p]
   for a,b,d in rng.sample(moves,min(len(moves),16)):
    x=rot(base,a,b,d)
    broken=[(i+d-b,j+a-b)for i,j in links if a<=i<b<=j<d]
    if not broken:continue
    assert sorted(broken)==sorted((x.index(i),x.index(j))for i,j in links if x.index(i)>x.index(j))
    source,target=zip(*broken)
    low=min(target);mid=min(source);bot=max(target);top=max(source)
    arcs=[(x.index(i),x.index(j))for i,j in links]
    for l,c,r in moves:
     y=rot(x,l,c,r)
     ok=all(y.index(i)<y.index(j)for i,j in links)
     safe=l<=low and bot<c<=mid and top<r and not any(l<=i<c<=j<r for i,j in arcs)
     assert ok==safe,(n,base,x,y,(l,c,r),broken)
     tests+=1;repairs+=ok;novel+=ok and y!=base
 print('barrier certificates',tests,repairs,novel,flush=True)
if __name__=='__main__':run()
