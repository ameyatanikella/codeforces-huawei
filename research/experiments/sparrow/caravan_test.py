from workshop import *
from duels import read,report,st,tally
modes=[0,1,2,4,8,16,32,64,128,256,512,1024,1026,1028,1056,1152,1536,2048,3072]
def analyze(tag):
 rows=read([tag]);count=0
 for n in sorted(next(iter(rows.values()))):
  if not n.startswith('caravan:'):continue
  logs=[]
  for (g,c)in rows:
   a=(b/g/(c+'_'+n+'.log')).read_text().splitlines()
   logs.append(max((list(map(int,v.split()[1:]))for v in a if v.startswith('caravan ')),key=lambda y:y[0]))
  iters,accepted,batches,blocks,offered,kept,broken,checks=map(sum,zip(*logs))
  if n=='caravan:0':assert batches==0
  else:assert 0<kept<=offered and batches<=blocks
  count+=checks
  if tag=='caravanAudit':assert checks>0;continue
  v=[float(r[n]['points'])-float(r['caravan:0']['points'])for r in rows.values()]
  print(n,'steps %.3f blocks %.1f offered %d moves %d finish %d'%(iters/1e6,blocks/max(1,batches),offered,kept,broken),'vs inactive %+.3f %.3f'%(25*st.mean(v),25*st.stdev(v)/len(v)**.5),tally(v))
 if tag=='caravanAudit':print('verified',count,flush=True)
 else:report([tag])
if __name__=='__main__':
 os.environ['PANEL']='1,2,4,6,9,10,13,17,19,20,23'
 trial('caravanAudit','headland',1,['caravan:'+str(v+32768)for v in [1,2,4,8,16,32,128,512,1024,3072]],.79,791095)
 analyze('caravanAudit');del os.environ['PANEL']
 trial('caravanCoast','pumice',0,['caravan:'+str(v)for v in modes],3.39,12345)
 analyze('caravanCoast')
