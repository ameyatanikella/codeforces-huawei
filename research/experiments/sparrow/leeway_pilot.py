from workshop import *
from both import csv,effect,st,defaultdict,math
def report(t):
 a=defaultdict(dict)
 for r in csv.DictReader(open(d/(t+'.csv'))):
  n=r['name'];c=r['case'];p=float(r['points']);assert p>0
  if not n.startswith('leeway:'):continue
  u=next(y for y in(b/t/(c+'_'+n+'.log')).read_text().splitlines()if y.startswith('leeway '))
  it,ac,opened,steps,partial,closed,inc,relay,checks,clean=map(int,u.split()[1:])
  assert opened>=closed>=inc and closed>=relay and closed>=clean
  a[c][int(n.split(':')[1])&4095]=[p,math.log(it)*100,opened,steps,partial,closed,inc,relay,checks,clean]
 print(t,len(a),'profiles, complete checks',sum(u[8]for g in a.values()for u in g.values()))
 print('mode  v0   SE W L  logIt opened steps partial closed extended relay checks clean')
 for m in sorted(next(iter(a.values()))):
  print('%4d %+.3f %.3f %2d %2d %+.1f'%(m,*effect([u[m][0]-u[0][0]for u in a.values()])[:4],st.mean(u[m][1]-u[0][1]for u in a.values())),*('%.1f'%st.mean(u[m][j]for u in a.values())for j in range(2,10)))
if __name__=='__main__':
 os.environ['PANEL']='3,5,7,11,13,15,17,18,21,25'
 trial('leewayCheck','broad',2,['leeway:'+str(m+4096)for m in [0,1,19,105,569]],.49,6289124)
 report('leewayCheck')
 os.environ['PANEL']='2,3,4,5,7,8,9,10,12,13,14,15,17,18,19,20,22,23,24,25'
 trial('leewayFlow','gully',1,['leeway:'+str(m)for m in [0,1,3,5,9,17,33,129,513,1041]],3.39,8417512)
 summary(['leewayFlow'])
 report('leewayFlow')
