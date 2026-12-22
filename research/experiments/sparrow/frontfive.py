from duels import *
from both import obs
names=['sandgrouse','oilbird','sheathbill']
def show():
 v=obs();a=read(['cordS2','cordS3'])
 y={n:[25*float(r[n+'_min']['points'])for r in a.values()]for n in names+['dunlin','kagu']}
 for n in ['dunlin','kagu']:y[n]=[(u+25*float(r[n+'_min:r']['points']))*.5 for u,r in zip(y[n],a.values())]
 for ref in ['dunlin','kagu','sandgrouse']:
  for n in names:
   if ref==n:continue
   diff=[t-p for t,p in zip(y[n],y[ref])]
   off=[p-q for p,q in zip(v[n][2],v[ref][2])]
   m=st.mean(diff)
   print(n,ref,'S2/S3/mean/SE %+.3f %+.3f %+.3f %.3f vs CF %+.3f (%+.3f unrounded) official omit biggest win/loss %+.3f %+.3f'%(st.mean(diff[:25]),st.mean(diff[25:]),m,st.stdev(diff)/len(diff)**.5,v[n][1]-v[ref][1],sum(off),sum(off)-max(off),sum(off)-min(off)))
if __name__=='__main__':show()
