from workshop import *
from duels import read,report,st,tally
import math
arms=[0,1,9,2,10,3,11,4,12,5,13,6,14,33,41,65,73,129,137,134,142,166,174]
def inspect(tag):
 data=read([tag])
 count=0
 for n in sorted(next(iter(data.values()))):
  if not n.startswith('thermal:'):continue
  a=[]
  for _,p in data:
   f=b/tag/(p+'_'+n+'.log')
   lines=[list(map(float,v.split()[1:]))for v in f.read_text().splitlines()if v.startswith('thermal ')]
   assert lines
   a.append(max(lines,key=lambda q:q[0]))
  q=[sum(c)for c in zip(*a)];count+=q[2]
  v=max(q[3],1);avg=q[4]/v;dev=(max(0,q[5]/v-avg*avg))**.5
  if n!='thermal:0':assert avg>.53 and avg<2
  print(n,'steps M, accepted k, audited, mean, sd',round(q[0]/1e6,1),round(q[1]/1e3),int(q[2]),round(avg,4),round(dev,4))
 if tag=='thermalCheck':assert count>0
 else:
  for m in arms[1:]:
   if m&8:continue
   n='thermal:'+str(m)
   twin='thermal:'+str(m+8)
   x=[float(r[n]['points'])-float(r[twin]['points'])for r in data.values()]
   print(n,'vs opposite','%+.3f %.3f'%(st.mean(x)*25,st.stdev(x)*25/len(x)**.5),tally(x))
  report([tag])
if __name__=='__main__':
 os.environ['PANEL']='2,5,7,9,11,12,20,24'
 trial('thermalCheck','scree',1,['thermal:'+str(32768+m)for m in [1,3,6,14,41,129,174]],.53,13077)
 inspect('thermalCheck')
 del os.environ['PANEL']
 trial('thermalCoast','headland',1,['thermal:'+str(m)for m in arms]+['longspur_min'],3.39,101129)
 inspect('thermalCoast')
