from workshop import *
from duels import read,report,st,tally
modes=[0,1,3,5,9,17,25,65,129,257,513,1025,1027,2049,4097,4353,6145,6657]
def inspect(tag):
 rows=read([tag])
 totals=[]
 for n in next(iter(rows.values())):
  if not n.startswith('palisade:'):continue
  q=[]
  for (g,c)in rows:
   lines=(b/g/(c+'_'+n+'.log')).read_text().splitlines()
   q.append(max((list(map(int,v.split()[1:]))for v in lines if v.startswith('palisade ')),key=lambda x:x[0]))
  steps,accepted,armed,checked,bypassed,rounds=map(sum,zip(*q))
  assert armed==checked+bypassed
  totals.append([armed,checked,bypassed,rounds])
  if n!='palisade:0':assert checked>0
  if tag=='palisadeCheck':continue
  v=[float(r[n]['points'])-float(r['palisade:0']['points'])for r in rows.values()]
  print(n,round(steps*1.e-6,1),round(accepted*.001),round(armed/max(1,rounds),1),round(checked/max(1,armed),3),'vs inactive %+.3f %.3f'%(25*st.mean(v),25*st.stdev(v)/len(v)**.5),tally(v))
 print('added, checked, released after lift, rounds',*map(sum,zip(*totals)),flush=True)
 if tag!='palisadeCheck':report([tag])
if __name__=='__main__':
 os.environ['PANEL']='2,4,6,10,12,13,17,20,23'
 trial('palisadeCheck','scree',1,['palisade:'+str(v+32768)for v in [1,3,5,9,257,1027,6657]],.71,772101)
 inspect('palisadeCheck');del os.environ['PANEL']
 trial('palisadeCoast','scree',1,['palisade:'+str(v)for v in modes]+['swfast3','swfast129','yoke:3','yoke:129','terrace:257'],3.39,12345)
 inspect('palisadeCoast')
