from cause import *
from collections import defaultdict
def split(tags):
 x=read(tags)
 vals=defaultdict(list)
 for key,v in x.items():
  for idx,n in enumerate(methods):
   names=['dunlin','dunlin~','lkcause:0']
   score=lambda u:float(v[u]['points'])
   ref=st.mean(map(score,names))
   t=key[0]
   j=key[1]
   group=int(j[1:3]);A=(group-1)%5;N=int(j.split('N')[-1])
   arm='lkcause:'+str(idx)
   def out(q):
    return list(map(int,(g/t/(j+'_'+q+'.out')).read_text().split()))
   def arc(q):return dict(zip(q,q[1:]+[-1]))
   p=arc(out(arm));y=arc(out('dunlin'));z=arc(out('dunlin~'))
   mismatch=lambda a,b:sum(a[u]!=b[u]for u in a)/N
   changed=.5*(mismatch(p,y)+mismatch(p,z))-mismatch(y,z)
   vals[n].append((25*(score(arm)-ref),A,N,changed,t))
 print('omitted | avg | 1st panel | 2nd panel | few constraints | many constraints | small | large | changed vs control %')
 for n,z in sorted(vals.items(),key=lambda p:sum(y[0]for y in p[1])):
  diff=lambda rule:st.mean([x for x,m,h,_,t in z if rule(m,h,t)]or[0])
  q=[st.mean(y[0]for y in z),diff(lambda m,h,t:t.endswith('_a')),diff(lambda m,h,t:t.endswith('_b')),diff(lambda m,h,t:m<2),diff(lambda m,h,t:m>=3),diff(lambda m,h,t:h<=350),diff(lambda m,h,t:h>=420),100*st.mean(y[3]for y in z)]
  print('%-11s'%n,*['%+.3f'%v for v in q])
if __name__=='__main__':split(sys.argv[1:]or['lkcause_a','lkcause_b'])
