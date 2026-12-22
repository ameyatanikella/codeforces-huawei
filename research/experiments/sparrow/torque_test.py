from workshop import *
from duels import read,report,st,tally
modes=[0,1,2,3,9,10,11,17,18,19,35,67,131,259,515]
def stats(tag):
 a=read([tag]);total=0
 for name in sorted(next(iter(a.values()))):
  if not name.startswith('torque:'):continue
  v=[];q=[]
  for (g,c),row in a.items():
   src=(b/g/(c+'_'+name+'.log')).read_text().splitlines()
   q.append(max((list(map(int,v.split()[1:]))for v in src if v.startswith('torque ')),key=lambda y:y[0]))
   if tag!='torqueAudit':v.append(float(row[name]['points'])-float(row['torque:0']['points']))
  it,ac,updates,lows,hyp,checks,test=map(sum,zip(*q))
  total+=lows+checks
  if tag=='torqueAudit':
   assert lows>0 and (not int(name.split(':')[1])&2 or checks>0);continue
  print(name,it//1000,ac//1000,updates,test,'vs inactive %+.3f %.3f'%(25*st.mean(v),25*st.stdev(v)/len(v)**.5),tally(v))
 if tag=='torqueAudit':print('verified',total,flush=True)
 else:report([tag])
if __name__=='__main__':
 os.environ['PANEL']='1,2,3,6,9,10,12,15,19,20,22,23'
 trial('torqueAudit','headland',0,['torque:'+str(v+32768)for v in [1,2,3,10,35,67,131,515]],.69,670853)
 stats('torqueAudit');del os.environ['PANEL']
 trial('torquePier','cliffside',0,['torque:'+str(v)for v in modes],3.39,12345)
 stats('torquePier')
