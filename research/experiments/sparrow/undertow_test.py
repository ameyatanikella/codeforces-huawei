from workshop import *
from duels import read,report,st,tally
modes=[0,1,2,4,6,8,10,16,18,32,34,64,66,128,130,256,258,264,322,148]
def analyze(tag):
 rows=read([tag]);tot=0
 for n in sorted(next(iter(rows.values()))):
  if not n.startswith('undertow:'):continue
  logs=[]
  for (g,c) in rows:
   a=(b/g/(c+'_'+n+'.log')).read_text().splitlines()
   logs.append(max((list(map(float,v.split()[1:]))for v in a if v.startswith('undertow ')),key=lambda y:y[0]))
  iters,accepted,hits,misses,cens,pred,nz,base,updated=map(sum,zip(*logs))
  if n=='undertow:0':assert not hits and not misses
  else:assert hits>0 and misses>=cens and nz>0 and pred>=nz and base>0 and updated>0
  tot+=hits
  if tag=='undertowCheck':continue
  v=[float(r[n]['points'])-float(r['undertow:0']['points'])for r in rows.values()]
  print(n,'steps %.3f samples %d misses %d modified %.4f MSE ratio %.4f'%(iters/1e6,hits,misses,nz/max(1,pred),updated/max(.0001,base)),'vs inactive %+.3f %.3f'%(25*st.mean(v),25*st.stdev(v)/len(v)**.5),tally(v))
 print('recorded returns',int(tot),flush=True)
 if tag!='undertowCheck':report([tag])
if __name__=='__main__':
 os.environ['PANEL']='2,4,6,7,9,10,11,13,17,19,20,22'
 trial('undertowCheck','headland',1,['undertow:'+str(v)for v in [0,1,2,4,8,18,32,64,130,258]],.78,50107)
 analyze('undertowCheck');del os.environ['PANEL']
 trial('undertowCove','cliffside',0,['undertow:'+str(v)for v in modes],3.39,12345)
 analyze('undertowCove')
