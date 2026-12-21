"""Check whether movement, budget or precedence traits modify the slope.
These are exploratory summaries, not estimates from the validation panels."""
from lat_effect import *
from panel import feature
from functools import lru_cache
@lru_cache(None)
def traits(tag,c):
 folder=dict(latB='broad',latX='mixed',latI='indigo',latA='alpine',latT='heath')[tag]
 path=next((b/folder).glob(c+'_*.in'))
 n,a,m,f=feature(path)
 with path.open()as k:
  n0,l,cash=map(int,k.readline().split())
  z=[list(map(float,k.readline().split()))for i in range(n)]
  osum=sum(r[1]for r in z);psum=sum(r[2]for r in z)
  total=sum(abs(x[1]*psum-x[2]*osum)for x in z)/cash
  extra=max(.45,min(4.,.003*n/(total+.1)))
  fix=sum(x[2]*l+x[1]*x[3]for x in z)/cash
  p=.5*osum*psum/cash
  q=st.mean(x[0]for x in z)
 return (a,m,n,f,total,extra,fix,p,q)
def report(tags,scores=3):
 rows=load(tags)
 checks=[('sparse',0,.7),('dense',0,2.6),('mobile',1,.47),('large',2,400),('locked',3,.016),('potential',4,1.),('price',5,1.),('anchor',6,.19),('total',7,.51),('quality',8,31.)]
 tested='old taxStart origin depthEarly extend weight loose cutoff'.split()
 print('trait   halves',*['%13s'%a for a in tested])
 for name,c,h in checks:
  a=[x for x in rows if traits(*x[0])[c]<h];f=[x for x in rows if traits(*x[0])[c]>=h]
  if min(len(a),len(f))<120:continue
  ab=[fit(i,scores,.055)for i in (a,f)]
  out=[]
  for x in tested:
   (l,e),(r,s)=[t[names.index(x)]for t in ab]
   z=(r-l)/(e**2+s**2)**.5
   out.append('%+.2f/%+.2f%s'%(l,r,'**'if abs(z)>2.8 else '*'if abs(z)>2. else ' '))
  print('%-10s%2d/%2d'%(name,len(a)//15,len(f)//15),*out)
if __name__=='__main__':report(sys.argv[1:])
