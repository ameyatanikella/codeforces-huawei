import random
r=random.Random(8278117);cnt=0
def score(p):
 b=o=0
 for i in p:b+=o*price[i];o+=job[i]
 return b,sum(t[i][j] for i,j in zip(p,p[1:]))
for n in range(5,13):
 p=list(range(n));r.shuffle(p)
 job=[r.randrange(0,500) for _ in p];price=[r.randrange(0,500) for _ in p]
 po=[0];pp=[0]
 for i in p:po.append(po[-1]+job[i]);pp.append(pp[-1]+price[i])
 t=[[r.randrange(0,10001) if i!=n and j!=n else 0 for i in range(n+1)]for j in range(n+1)]
 v=p+[n]
 def e(i,j):return t[v[i-1]][v[j]]
 s0,z0=score(p)
 for a in range(n):
  for b in range(a+1,n+1):
   ox=po[b]-po[a];px=pp[b]-pp[a]
   for c in range(n):
    for d in range(c+1,n+1):
     if not(d<a or c>b):continue
     oy=po[d]-po[c];py=pp[d]-pp[c]
     for k in range(n+1):
      if a<=k<=b or c<=k<=d:continue
      out=[]
      for i in range(n+1):
       if i==a:out+=p[c:d]
       if i==k:out+=p[a:b]
       if i<n and not(a<=i<b or c<=i<d):out.append(p[i])
      u=(c>a)+(k<a)-(k<c)
      delta=(po[k]-po[a])*px-(pp[k]-pp[a])*ox+(po[a]-po[c])*py-(pp[a]-pp[c])*oy+u*(ox*py-px*oy)
      link=e(k,a)+e(b,k)-e(k,k)+e(a,c)+e(d,b)-e(a,a)-e(b,b)+e(c,d)-e(c,c)-e(d,d)
      assert (s0+delta,z0+link)==score(out),(p,a,b,c,d,k,delta,s0,score(out))
      cnt+=1
print(cnt)
