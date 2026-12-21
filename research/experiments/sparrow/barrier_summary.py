"""Use the three official releases and a matching experimental binary
to check implementation sensitivity. The third tested binary on Dunlin
differs from its sweep by the allowance, so it is shown separately."""
from release_pairs import *
def compare(tags):
 a=load(tags)
 print(len(a),'cases   release-control  live-control  diff(SE)   joint repeat delta SE')
 for h,k in [('manakin',260),('lorikeet',132),('jacamar',388)]:
  q=[]
  for v in a.values():
   r=compare_pair(v[h+'_min'],v['kagu_min'])[0]
   x=compare_pair(v['barrier:'+str(k)],v['barrier:8192'])[0]
   q.append([r,x,r-x,(r+x)/2])
  u,v,dx,y=zip(*q)
  def err(t):return st.stdev(t)/len(t)**.5
  print('%-11s %+.4f    %+.4f    %+.4f (%.4f)    %+.4f (%.4f)'%(h,st.mean(u),st.mean(v),st.mean(dx),err(dx),st.mean(y),err(y)))
if __name__=='__main__':
 for tags in [['barrierW','barrierA'],['barrierV','barrierI'],['barrierW','barrierA','barrierV','barrierI']]:compare(tags)
