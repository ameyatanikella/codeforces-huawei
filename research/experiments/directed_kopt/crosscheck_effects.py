"""Lock an additive estimate on the first group, compare fresh exposures."""
from orthogonal import *
def training():
 a=raw('lkortho_a')
 assert len(a)==25
 est=measures(a)
 def xs(mask):return [1 if mask>>i&1 else -1 for i in range(16)]
 def forecast(m,which):
  a=xs(m)
  def effect(row):
   h,num,t,se,*_=row
   if which=='all':return t
   if which=='threshold':return (abs(t)>=1.35*se)*t
   if which=='shrunk':return math.copysign(max(0,abs(t)-se),t)
   if which=='cooling':return (h=='slow_cooling')*t
  return sum(x*effect(r)/2 for x,r in zip(a,est))
 return forecast
def verify():
 predict=training()
 b=raw('lkortho_b')
 print('Independent sets of 32',len(b))
 if len(b)<2:return
 for which in ['all','threshold','shrunk','cooling']:
  dif=[];cor=[];pr=[];best=[];worst=[]
  for row in b.values():
   vs=[(predict(m,which),v[0])for m,v in row.items()]
   avg=st.mean(z for _,z in vs)
   seq=sorted(vs,key=lambda q:-q[0])
   cor.append(st.correlation(*zip(*vs)))
   # Preserve ties at the boundary. A one-factor comparison includes
   # all 16 rows on each side instead of selecting half in file order.
   high=[z for v,z in seq if v>=seq[7][0]]
   low=[z for v,z in seq if v<=seq[-8][0]]
   dif.append(st.mean(high)-st.mean(low))
   pr.append(st.mean(z for z,_ in seq[:8])-st.mean(z for z,_ in seq[-8:]))
   best.append(st.mean(high)-avg)
   worst.append(st.mean(low)-avg)
  print('%10s mean r %.3f top %+.4f bottom %+.4f delta %.3f SE %.3f predicted %.3f correct %d'%(which,st.mean(cor),st.mean(best),st.mean(worst),st.mean(dif),st.stdev(dif)/len(dif)**.5,st.mean(pr),sum(v>0 for v in dif)))
if __name__=='__main__':verify()
