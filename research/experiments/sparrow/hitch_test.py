from workshop import *
from duels import read,report,st,tally
modes=[0,1,2,4,8,16,32,36,64,128,192,256,512,1024,1156,2048]
def analyze(tag):
 rows=read([tag]);count=0
 for n in sorted(next(iter(rows.values()))):
  if not n.startswith('hitch:'):continue
  logs=[]
  for (g,c)in rows:
   a=(b/g/(c+'_'+n+'.log')).read_text().splitlines()
   logs.append(max((list(map(int,v.split()[1:]))for v in a if v.startswith('hitch ')),key=lambda y:y[0]))
  iters,accepted,calls,tried,paths,wins,checks,longer,total=map(sum,zip(*logs))
  if n=='hitch:0':assert calls==0
  else:assert tried>=paths>=wins>=longer and calls>=wins and total>=3*wins+2*longer
  count+=checks
  if tag=='hitchAudit':assert checks>0;continue
  v=[float(r[n]['points'])-float(r['hitch:0']['points'])for r in rows.values()]
  print(n,'steps %.3f calls %d attempts %d closed %d accepted %d length >=5 %d mean %.1f'%(iters/1e6,calls,tried,paths,wins,longer,total/max(1,wins)),'vs inactive %+.3f %.3f'%(25*st.mean(v),25*st.stdev(v)/len(v)**.5),tally(v))
 if tag=='hitchAudit':print('verified',count,flush=True)
 else:report([tag])
if __name__=='__main__':
 os.environ['PANEL']='1,2,4,6,9,10,13,17,19,20,23'
 trial('hitchAudit','headland',1,['hitch:'+str(v+32768)for v in [1,2,4,8,16,36,64,128,1024]],.79,166103)
 analyze('hitchAudit');del os.environ['PANEL']
 trial('hitchInlet','scree',0,['hitch:'+str(v)for v in modes],3.39,12345)
 analyze('hitchInlet')
