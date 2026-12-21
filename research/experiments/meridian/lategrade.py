from reportfit import *
def grade():
 bins=defaultdict(list)
 for i,r in data():
  if r[3]!=0 or r[0]<.54:continue
  bins[i,int(r[0]*10)].append(r)
 def values(x):
  f,T,d,__,margin,h,g,low,peak,mid,bottom,adjust,adj2,_,_,fee,bill,tip,q=x[:19]
  # Limit of the old preliminary estimate. We recorded actual debt and
  # root allowance, but not the extra exponential draw on the old path.
  key=.4611*min(2,q)+.2091*h-.895*g-.2493*min(1,max(-1,bill))+1.4348*peak
  merit=q-.55*fee-.41*h-.215*g+.295*peak+1.255*adjust+.14*bill+.28*tip+.131*x[22]+.071*x[23]-.09*x[27]
  ref=key+.33*(merit-key)
  gain=.784*margin-1.354*h-.927*g+2.966*peak+2.102*adjust-1.868*adj2-.151*fee-.664*bill+.894*tip+.278*x[22]+.099*x[23]-.1*x[27]
  cheap=.5346*margin-1.577*h-1.059*g+2.721*peak+2.163*adjust-1.351*adj2-.036*fee-.473*bill+1.052*tip+.252*x[22]+.135*x[23]-.169*x[27]
  return key,ref,gain,cheap,.5*ref+.25*gain,.5*ref+.25*cheap
 for a in bins.values():
  a[:]=[(values(x),x)for x in a]
 print('attempts, kept, accepted, improved, improved/cost, summed gain/cost, raw cost')
 for mode in range(6):
  rows=[]
  for bucket,a in bins.items():
   a.sort(key=lambda x:x[0][mode],reverse=True)
   rows.extend(x[1]for x in a[:len(a)//4])
  n=len(rows);cost=sum(.47+.53*x[37]for x in rows)
  pos=sum(x[39]>.002 for x in rows)
  g=sum(x[39]for x in rows)
  print(mode,n,round(sum(x[36]for x in rows)/n,4),round(pos/n,4),round(pos/cost,4),round(g/cost,6),int(cost))
if __name__=='__main__':grade()
