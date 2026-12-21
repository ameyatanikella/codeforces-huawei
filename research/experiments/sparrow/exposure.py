"""Which part of the judge total varies most? All labels assigned from
earlier programs. Higher-variation cases defined before outcomes, no
case identities are printed or given to the solver."""
from predict import *
def high(m):
 k=round(len(m)*6/25)
 return set(sorted(range(len(m)),key=lambda j:-st.pstdev(m[j]))[:k])
def compare(a,pred,train,lo,end=0):
 seq=list(a);names=seq[lo:end if end else None]
 training=seq[slice(*train)]
 assert set(training).isdisjoint(names)
 h=high(list(zip(*(a[k]for k in training))))
 u=[sum(t for i,t in enumerate(a[k])if i in h)for k in names]
 v=[sum(t for i,t in enumerate(a[k])if i not in h)for k in names]
 y=[x+z for x,z in zip(u,v)]
 sd=st.stdev(y);share=st.covariance(y,u)/sd**2
 def select(x,r,n):
  j=max(range(len(x)),key=x.__getitem__)
  return names[j],(r[j]-st.mean(r))*25/n
 def pair(x):
  return str('%d/%d'%concord(x,y))
 m,n=select(u,v,19);j,q=select(v,u,6)
 print('%2d %2d-%-2d varShare %+.3f sd %.3f %.3f %.3f r %+.3f 6->19 %s %+.3f 19->6 %s %+.3f'%(train[1]-train[0],lo+1,lo+len(y),share,st.stdev(u),st.stdev(v),sd,corr(u,v),m,n,j,q))
 if pred:
  for key,z in pred.items():
   print('  %-6s'%key,*['%+.3f'%corr(z,t)for t in (y,u,v)],pair(z))
def measure(tags,l,r,train=(22,51)):
 o=order0()
 keys=list(o)[l:r];earlier=list(o)[slice(*train)]
 assert not set(keys)&set(earlier)
 data=[row for t in tags for row in panel(t,o).values()]
 assert len(data)==25*len(tags) and all(set(keys)<=set(z)for z in data)
 use=[k for k in earlier if all(k in z for z in data)]
 print('local',len(data),l+1,r,'reference programs',len(use))
 m=raw(dict(enumerate(data)),keys)
 chosen={nm:m[nm]for nm in ['score','rank','lower bill']}
 a=receipts(r)
 compare(a,chosen,(0,22),l,r)
 if l>=51:compare(a,chosen,(22,51),l,r)
 if len(use)!=len(earlier):
  print('Incomplete reference panel. Skipped');return
 top=high([[z[k][0]for k in use]for z in data])
 y=[o[k]for k in keys]
 for flag in (True,False):
  mx=raw({i:z for i,z in enumerate(data)if (i in top)==flag},keys)
  print(' high spread' if flag else ' low spread ',*['%s %+.3f %d/%d'%(nm,corr(mx[nm],y),*concord(mx[nm],y))for nm in chosen])
def test(n):
 x=receipts(n)
 for l,r in [(22,51),(51,75),(75,n),(22,n),(51,n)]:
  if r-l<6:continue
  compare(x,{},(0,22),l,r)
  if l>=51:compare(x,{},(22,51),l,r)
 p='bondC bondL resinA resinH quarryW quarryA'.split()
 measure(p,51,63)
 measure(['orchardC','orchardT'],51,75)
 if 'cove'in sys.argv:
  measure(['coveB','coveS'],51,75)
  measure(['coveB','coveS'],75,99)
if __name__=='__main__':test(int(sys.argv[1]))
