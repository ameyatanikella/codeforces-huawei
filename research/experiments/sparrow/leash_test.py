from leash import *
from duels import *
def stats(t,check=False):
 R=read([t]);count=0
 for v in sorted(h for h in next(iter(R.values()))if h.startswith('leash:')):
  logs=[]
  for _,p in R:
   text=(b/t/(p+'_'+v+'.log')).read_text()
   x,=[l for l in text.splitlines()if l.startswith('leash ')]
   logs.append(list(map(int,x.split()[1:])))
  samples,opened,owed,screen,checked,projected,healed,closed,changed,_,steps,accepted=map(sum,zip(*logs))
  assert opened<=samples and owed>=opened
  if check:assert checked>0 and projected>0 and changed>0
  count+=checked
  print(v,'live share, mean reversed, largest number, projected, rescues, resets, steps, accepted',round(opened/max(1,samples),3),round(owed/max(1,samples),2),max(row[9]for row in logs),projected,healed,closed,steps,accepted)
 if check:assert count>1000;print('independent crossing counts',count)
 else:report([t])
if __name__=='__main__':
 os.environ['PANEL']='1,2,3,6,7,8,9,11,14,16,19,20,23,25'
 trial('leashCheck','foreshore',0,['leash:'+str(32768+i)for i in [1,2,4,8,16,32,64,128,258,512,1028]],.80,84236)
 stats('leashCheck',True);del os.environ['PANEL']
 trial('leashCliff','headland',0,['leash:'+str(v)for v in modes],3.39,12345)
 stats('leashCliff')
