from workshop import *
import outrigger,glacier
from duels import read,report,st,tally
def collate(tag,domain):
 rows=read([tag]);total=0
 for n in sorted(next(iter(rows.values()))):
  if n.split(':')[0]!=domain:continue
  logs=[]
  for (g,c)in rows:
   a=(b/g/(c+'_'+n+'.log')).read_text().splitlines()
   prefix='ice 'if domain=='outrigger' else 'onward '
   logs.append(max((list(map(int,v.split()[1:]))for v in a if v.startswith(prefix)),key=lambda y:y[0]))
  data=list(map(sum,zip(*logs)))
  if domain=='onward':
   chances,attempts,wins,misses,steps,accepted=data
   assert wins+misses==attempts
   if n!='onward:0':assert attempts>0
   total+=attempts
   print(n,steps//1000,attempts,round(wins/max(1,attempts),3),'switched',wins)
  else:
   steps,accepted,tested,asked,opens,checks,wins,paid=data
   assert checks>0
   total+=checks
   print(n,steps//1000,tested,opens,checks)
 print(domain,'checks' if tag=='onwardCheck'else'trials',total,flush=True)
if 'build'in sys.argv:
 a=outrigger.other(glacier.adapt(dunlin()))
 a=a.replace('if(repeat0&&(ice&4096)&&!(opens&127))','if((ice&4096)&&!(tested&127))')
 assert '!(tested&127)' in a
 save('outrigger',safe(a))
elif 'audit'in sys.argv:
 os.environ['PANEL']='1,2,4,6,9,10,11,13,17,19,20,23,25'
 trial('onwardCheck','headland',1,['onward:'+str(v+32768)for v in [1,4,8,16,32,64,128,136]]+['outrigger:4149','outrigger:4253','outrigger:4100'],.76,80801)
 collate('onwardCheck','onward');collate('onwardCheck','outrigger')
else:
 opts=[0,1]
 batch=['onward:'+str(m)for m in opts]+[x+'_min'for x in ('sandgrouse','peafowl','needletail','finfoot','motmot','kori','spinetail')]
 keys=['onwardOne','onwardTwo']
 for i,(tag,panel)in enumerate(zip(keys,['scree','headland'])):
  trial(tag,panel,1,batch,3.39,12345-87123)
  collate(tag,'onward');report(keys[:i+1],batch)
