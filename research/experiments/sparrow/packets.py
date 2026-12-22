"""Characterize shared intact segments between independent trajectories.
No private cases and no input content treated as an identifier."""
from duels import *
def common(a,b):
 E=lambda x:set(zip(x,x[1:]))
 p=E(a)&E(b)
 pos={j:i for i,j in enumerate(a)}
 sizes=[1]
 for u,v in zip(a,a[1:]):
  if (u,v) in p:sizes[-1]+=1
  else:sizes.append(1)
 return len(p)/(len(a)-1),len(sizes),max(sizes),sum(x>=2 for x in sizes),sum(abs(pos[u]-i)for i,u in enumerate(b))/len(a)**2
if __name__=='__main__':
 for k in sys.argv[1:]:
  rows=read([k])
  a=[]
  for (tag,case),r in sorted(rows.items()):
   q=[]
   for n in ['dunlin_min','kagu_min','dunlin_min:r','kagu_min:r']:
    x=list(map(int,(b/tag/(case+'_'+n+'.out')).read_text().split()));q.append(x)
    assert sorted(x)==list(range(1,len(x)+1))
   vals=[float(r[n]['points'])for n in ['dunlin_min','kagu_min','dunlin_min:r','kagu_min:r']]
   scores=[common(q[i],q[j])for i in range(4)for j in range(i)]
   row=[len(x),st.stdev(vals),*map(st.mean,zip(*scores))]
   a.append(row)
   if 'DETAIL'in __import__('os').environ:print(case,*[round(v,4)for v in row])
  print(k,'size, sd, edge overlap, fragments, longest, number >=2, displacement')
  for z in [a,[x for x in a if x[1]>.01],[x for x in a if x[1]<=.01]]:
   if z:print(len(z),*[round(v,4)for v in map(st.mean,zip(*z))])
