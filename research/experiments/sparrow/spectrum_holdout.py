"""A single contrast chosen on Broad and Mixed. Retain all other
columns as nuisance predictors. The normalized Hadamard change of
coordinates allows the sum to have a cluster error of its own."""
from spectrum_results import *
from lat_effect import dot
def combined(rows):
 p,q,r=[names.index(t)for t in ('gate','timeout','fan')]
 v=[]
 for group,x,*y in rows:
  a,b,c=x[p],x[q],x[r];t=list(x)
  t[p]=(a+b+c)/math.sqrt(3);t[q]=(a-b)/math.sqrt(2);t[r]=(a+b-2*c)/math.sqrt(6)
  v.append((group,t,*y))
 print(len(rows),'randomized pairs')
 for j in [2,3,4,5]:
  h,e=fit(v,j)[p];k=math.sqrt(3)
  print(['score','scaled','log steps','log accepted'][j-2],'%+.4f (%.4f)'%(k*h,k*e))
def forecast(train,other):
 beta=[x[0]for x in fit(train)]
 diffs=[];rates=defaultdict(list)
 for g,x,y,w,*_ in other:
  pred=dot(x,beta)
  if abs(y)>1.e-7:
   rates[g].append([int(y*pred>0),y*(1 if pred>0 else -1)])
   diffs.append((pred,w))
 z=[list(map(st.mean,zip(*h)))for h in rates.values()]
 q=list(zip(*z))
 print('held-out nonzero pairs',len(diffs),'correlation %.3f'%st.correlation(*zip(*diffs)))
 print('mean sign accuracy, advantage of predicted better member',' '.join('%.4f (%.4f)'%(st.mean(g),st.stdev(g)/len(g)**.5)for g in q))
if __name__=='__main__':
 x=design(['spectrumB','spectrumX'])[0];y=design(sys.argv[1:])[0]
 combined(x);combined(y);forecast(x,y)
