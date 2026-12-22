from workshop import *
from duels import *
arms=[0,1,2,3,4,5,7,8,9,17,33,49,65,81,128,129,133,137,257,513,1025,2049,4097]
def scan(tag,check=False):
 data=read([tag]);audits=0
 for n in sorted(k for k in next(iter(data.values()))if k.startswith('riprap:')):
  m=int(n.split(':')[1]);q=[];v=[]
  for (t,c),row in data.items():
   path=b/t/(c+'_'+n+'.log')
   s,=[l for l in path.read_text().splitlines()if l.startswith('riprap ')]
   q.append(list(map(float,s.split()[1:])))
   if not check:v.append(float(row[n]['points'])-float(row['riprap:0']['points']))
  it,ac,epochs,roll,start,valid,edges,proposal,gain=map(sum,zip(*q))
  assert roll<=epochs and (not m or epochs>0)
  if check:
   assert valid==roll;audits+=valid
  r=max(1,roll)
  print(n,'steps M, accepts k, epochs, rolled %, start %, changed, lifted, raw',round(it*1e-6,1),int(ac/1000),int(epochs),round(100*roll/max(1,epochs),2),round(100*start/r,1),round(edges/r,1),round(proposal/r,3),round(gain/r,3),('v0 %+.3f %.3f %s'%(st.mean(v)*25,st.stdev(v)*25/len(v)**.5,tally(v))if v else''),flush=True)
 if check:print(audits,'independent full checks');assert audits>0
 else:report([tag])
if __name__=='__main__':
 os.environ['PANEL']='1,2,4,5,9,13,17,20,25'
 trial('riprapAudit','narrows',1,['riprap:'+str(m+32768)for m in [1,5,7,49,137,257,1025,2049]],.61,213581)
 scan('riprapAudit',True);del os.environ['PANEL']
 trial('riprapCoast','bayfield',1,['riprap:'+str(m)for m in arms],3.39,12345-87123)
 scan('riprapCoast')
