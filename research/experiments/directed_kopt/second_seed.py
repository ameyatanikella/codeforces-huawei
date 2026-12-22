from scoreboard import dataset
from common import *
def summary(i):
 a=dataset();first,second=a['pathlk'+str(i)],a['confirm'+str(i)]
 print('Two-run mean displayed',round(.5*(first['shown']+second['shown']),5),'vs raw',round(sum(a['mean'+str(i)]['v']),6))
 for t in ['pathlk47','kagu','kg','du','sp','control']:
  d=[x-y for x,y in zip(a['mean'+str(i)]['v'],a[t]['v'])]
  print(t,'diff %+.5f no biggest %+.5f wins %d losses %d'%(sum(d),sum(d)-max(d),sum(q>1.e-7 for q in d),sum(q< -1.e-7 for q in d)))
 print('estimated scatter for each observed duplicate')
 for t in ['kg','du','sp','mean'+str(i)]:
  if t in ('kg','du','sp'):cases={'kg':('kagu','kagu2'),'du':('dunlin','dunlin00a'),'sp':('spoonbill','spoonbillb')}[t]
  else:cases=['pathlk'+str(i),'confirm'+str(i)]
  x,y=[a[z]for z in cases];d=[q-r for q,r in zip(x['v'],y['v'])]
  print(t,'spread %.3f root half sum of squares %.3f'%(x['shown']-y['shown'],math.sqrt(sum(q*q for q in d)*.5)))
if __name__=='__main__':summary(int(sys.argv[1]))
