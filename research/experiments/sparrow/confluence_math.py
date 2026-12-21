"""Exhaustive test of both orientations, including first/last cuts."""
import random
r=random.Random(17527)
tests=[0,0,0]
for n in range(2,32):
 path=list(range(n));r.shuffle(path)
 g=[[r.randrange(100001)for y in path]for x in path]
 b=[[r.randrange(1001)for y in path]for x in path]
 o=[r.randrange(100001)for x in path];p=[r.randrange(100001)for x in path]
 def arc(m,x,y):return m[path[x-1]][path[y]] if x and y<n else 0
 def grade(q):
  s=c=0
  for a in q:c+=s*p[a];s+=o[a]
  return [c,*[sum(m[u][v]for u,v in zip(q,q[1:]))for m in (g,b)]]
 v=grade(path)
 O=[0];P=[0]
 for z in path:O.append(O[-1]+o[z]);P.append(P[-1]+p[z])
 for i in range(1,n+1):
  for j in range(n):
   for w in range(n+1):
    if not(w<i<j or i<j<w or j<w<i):continue
    a,h,c=sorted((w,i,j));z=path[:a]+path[h:c]+path[a:h]+path[c:]
    following=(i if w>j else j)if i<j else i+j-w
    assert z[following-1:following+1]==[path[i-1],path[j]]
    assert path[i-1]!=path[j]
    pay=(O[w]-O[i])*(P[j]-P[i])-(P[w]-P[i])*(O[j]-O[i])
    d=[pay,*[arc(m,i,j)+arc(m,j,w)+arc(m,w,i)-arc(m,i,i)-arc(m,j,j)-arc(m,w,w)for m in (g,b)]]
    assert grade(z)==[x+y for x,y in zip(v,d)]
    tests[0 if w<i<j else 1 if i<j<w else 2]+=1
print(sum(tests),'reconstructions',tests)
