from pocket import *
from duels import *
def stats(t,check=False):
 R=read([t]);count=0
 for v in sorted(h for h in next(iter(R.values()))if h.startswith('pocket:')):
  logs=[]
  for _,p in R:
   text=(b/t/(p+'_'+v+'.log')).read_text()
   line,=[l for l in text.splitlines()if l.startswith('pocket ')]
   logs.append(list(map(float,line.split()[1:])))
  calls,tried,partial,checked,done,deep,dep2,changed,gained,sec=map(sum,zip(*logs))
  count+=checked
  if check:
   assert calls>0 and checked>=partial and tried>0
   if int(v.split(':')[1])&128:assert changed==0
  print(v,'calls Msteps used displaced multiple variable checked log-gain sec',int(calls),round(tried*1e-6,1),*[int(x)for x in (done,deep,dep2,changed,checked)],round(gained,5),round(sec/len(R),3))
 if check:assert count>1000
 else:report([t])
if __name__=='__main__':
 os.environ['PANEL']='1,2,4,5,6,9,12,15,17,18,21,23'
 trial('pocketCheck','foreshore',0,['pocket:'+str(32768+i)for i in [1,4,8,64,128,1024,2048,8224,6160]],.71,71968)
 stats('pocketCheck',True);del os.environ['PANEL']
 trial('pocketFront','scree',0,['pocket:'+str(v)for v in opts],3.39,12345)
 stats('pocketFront')
