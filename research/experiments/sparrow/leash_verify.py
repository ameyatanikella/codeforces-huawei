"""Enumerate each rotation on already partly inverted precedence DAGs."""
import random,itertools
def check():
 r=random.Random(620253);tests=up=down=0
 for n in range(3,15):
  for rep in range(12):
   E=[(i,j)for i in range(n)for j in range(i+1,n)if r.random()<.22]
   s=list(range(n))
   if rep%2:r.shuffle(s)
   def inv(z):
    d={u:i for i,u in enumerate(z)}
    return sum(d[u]>d[v]for u,v in E)
   bad=inv(s)
   for a,b,c in itertools.combinations(range(n+1),3):
    x,y=s[a:b],s[b:c];sign=1
    if len(y)<len(x):x,y,sign=y,x,-1
    delta=sum(sign*((u in x and v in y)-(v in x and u in y)) for u,v in E)
    assert inv(s[:a]+s[b:c]+s[a:b]+s[c:])==delta+bad
    tests+=1;up+=delta>0;down+=delta<0
 print(tests,'order changes',up,'increases',down,'decreases')
if __name__=='__main__':check()
