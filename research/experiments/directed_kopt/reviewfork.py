from common import *
def stats():
 rows=[s.split() for s in (j/'fitfork.log').read_text().splitlines()if 'test N' in s]
 for h in rows:
  z=dict(zip(h[h.index('switched')::2],h[h.index('switched')+1::2]));n=int(h[4]);both=int(h[11]);a=int(h[9]);b=int(h[10])
  first=int(z['new_top'])
  print(h[1], 'first-pick success %.2f%% to %.2f%%, upper union %.2f%%, saved calls %d'%(100*a/n,100*first/n,100*(a+b-both)/n,first-a))
def batch(t):
 rows=list(csv.DictReader((f/(t+'.csv')).open()))
 c={}
 for r in rows:
  n=r['tag']
  if not n.startswith('lktutor:'):continue
  m=list(map(int,(g/t/(r['id']+'_'+n+'.log')).read_text().split()[1:]))
  c.setdefault(n,{})[r['id']]=m
 for n,d in c.items():
  overlap=sorted(set(d)&set(c['lktutor:0']))
  if len(overlap)<6:continue
  x=[d[k]for k in overlap];y=[c['lktutor:0'][k]for k in overlap]
  a=list(map(st.mean,zip(*x)));b=list(map(st.mean,zip(*y)))
  print(n,len(x),'step %+.2f%% repairs %+.2f%% delta pp %+.3f swap %.1f%%'%(100*(a[0]/b[0]-1),100*(a[2]/b[2]-1),100*(a[2]/a[1]-b[2]/b[1]),100*a[4]/max(1,a[3])))
if __name__=='__main__':stats();batch('lktutor_a')
