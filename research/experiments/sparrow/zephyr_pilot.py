from workshop import *
from both import csv,effect,st,defaultdict,math
def report(t):
 a=defaultdict(dict)
 for row in csv.DictReader(open(d/(t+'.csv'))):
  n=row['name'];c=row['case'];p=float(row['points']);assert p>0
  if not n.startswith('zephyr:'):continue
  m=int(n.split(':')[1])&16383
  u=next(y for y in (b/t/(c+'_'+n+'.log')).read_text().splitlines()if y.startswith('zephyr ')).split()[1:]
  it,ac,groups,live,checks=map(int,u[:5]);avg=float(u[5])
  a[c][m]=[p,math.log(it)*100,math.log(ac+1)*100,groups,live,checks,avg/max(1,live)]
 print(t,len(a),'profiles',sum(u[5]for g in a.values()for u in g.values()),'checks')
 print('mode  v0   SE W L  logIt logAc groups live checked amp')
 for m in sorted(next(iter(a.values()))):
  print('%4d %+.3f %.3f %2d %2d'%(m,*effect([u[m][0]-u[0][0]for u in a.values()])[:4]),*('%.2f'%st.mean(u[m][j]-(u[0][j]if j<=2 else 0)for u in a.values())for j in range(1,7)))
if __name__=='__main__':
 os.environ['PANEL']='3,4,6,10,13,16,17,20,23,24'
 trial('zephyrCheck','lowland',1,['zephyr:'+str(m+16384)for m in [0,1,515,1029,2097]],.45,838410)
 report('zephyrCheck')
 os.environ['PANEL']='1,2,3,4,5,6,7,8,10,12,13,14,16,17,18,19,20,22,23,25'
 trial('zephyrPilot','ascent',1,['zephyr:'+str(m)for m in [0,1,3,5,9,17,33,65,129,257,513,1025,2049]],3.39,185231)
 summary(['zephyrPilot'])
 report('zephyrPilot')
