"""Before the next round, keep control identities, scores and influential cases apart."""
from duels import *
def contrast(rows,n,refs):
 v=[];w=[];buckets=defaultdict(list)
 for (t,c),r in sorted(rows.items()):
  a=float(r[n]['points'])
  pair=[a-float(r[y]['points'])for y in refs]
  v.append(25*st.mean(pair));w.append(pair);buckets[t].append(v[-1])
 return st.mean(v),st.stdev(v)/len(v)**.5,[st.mean(x) for x in buckets.values()],st.mean(sorted(v)[:-2]),[tally(t)for t in zip(*w)]
def investigate(tags):
 a=read(tags)
 controls=['dunlin_min','dunlin_min:r','kagu_min','kagu_min:r']
 names=[n for n in next(iter(a.values()))if n not in controls and not n.startswith(('v36','v38'))]
 q=[]
 print('candidate  combined  se   panels  drop top 2  each control pts  W/L  vs peafowl')
 for n in names:
  x,s,b,t,l=contrast(a,n,controls)
  p=[contrast(a,n,[v])[0]for v in controls]
  f=contrast(a,n,['peafowl_min'])[0]
  q.append((x,n,s,b,t,p,l,f))
 for x,n,s,b,t,p,l,f in sorted(q,reverse=True):
  arr=lambda a:' '.join('%+.3f'%x for x in a)
  print('%-16s'%n,arr([x,s]),arr(b),'|',arr([t]),'|',arr(p),'|',' '.join('%d/%d'%(i,j)for i,j,k in l),'|',arr([f]))
if __name__=='__main__':investigate(sys.argv[1:]or['onwardOne','onwardTwo'])
