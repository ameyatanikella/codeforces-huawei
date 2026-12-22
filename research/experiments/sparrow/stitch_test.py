from workshop import *
from duels import read,report,st,tally
modes=[0,1,2,4,8,10,12,16,18,20,32,34,64,66,128,130,132,256,258,260]
def stats(tag):
 rows=read([tag]);verified=0
 for n in sorted(next(iter(rows.values()))):
  if n.split(':')[0]!='stitch':continue
  logs=[]
  for (g,c) in rows:
   a=(b/g/(c+'_'+n+'.log')).read_text().splitlines()
   logs.append(max((list(map(int,v.split()[1:]))for v in a if v.startswith('stitch ')),key=lambda y:y[0]))
  steps,accepted,asks,hits,twins,wins,checks,partial=map(sum,zip(*logs))
  assert hits<=asks and twins*2<=hits
  verified+=checks
  if tag=='stitchAudit':assert checks>0;continue
  v=[float(r[n]['points'])-float(r['stitch:0']['points'])for r in rows.values()]
  print(n,steps//1000,accepted//1000,asks,hits,twins,wins,partial,'vs inactive %+.3f %.3f'%(25*st.mean(v),25*st.stdev(v)/len(v)**.5),tally(v))
 if tag=='stitchAudit':print('verified',verified,flush=True)
 else:report([tag])
if __name__=='__main__':
 os.environ['PANEL']='1,2,4,6,9,10,13,17,19,23'
 trial('stitchAudit','scree',1,['stitch:'+str(v+32768)for v in [1,2,4,8,18,32,64,128,260]],.73,29801)
 stats('stitchAudit');del os.environ['PANEL']
 trial('stitchCape','pumice',0,['stitch:'+str(v)for v in modes],3.39,12345)
 stats('stitchCape')
