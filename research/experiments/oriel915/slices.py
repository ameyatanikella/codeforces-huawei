from learn import *
def report(train,root):
 x={k:v.astype(float)for k,v in zip(keys,train)}
 mask=(x['win']<5)&((x['depth']==0)==root)
 x={k:v[mask] for k,v in x.items()}
 print('root',root)
 for k in (['surplus','win','mid','peak']if root else ['surplus','score','peak','mid']):
  keep=x['frac']>.52
  ordered=np.argsort(x[k][keep])
  print(k, 'mean paid/time, p95/avg, Δ per us')
  for part in np.array_split(ordered,6):
   def get(j):return x[j][keep][part]
   c=get('usec').clip(.0,35).mean()
   print('%+.3f %.3f %.3f %.4f %.5f'%(get(k).mean(),get('paid').mean(),c,get('paid').mean()/c,get('delta').mean()/c))
if __name__=='__main__':
 t=read(False)
 for root in [True,False]:report(t,root)
