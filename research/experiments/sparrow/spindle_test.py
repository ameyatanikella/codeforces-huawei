from workshop import *
from both import csv,effect,st,defaultdict,math
def report(t):
 a=defaultdict(dict)
 for row in csv.DictReader(open(d/(t+'.csv'))):
  n=row['name'];c=row['case'];p=float(row['points']);assert p>0
  if not n.startswith('spindle:'):continue
  m=int(n.split(':')[1])&32767
  it,ac,checks,asks,lens,cuts,hits=map(int,next(y for y in (b/t/(c+'_'+n+'.log')).read_text().splitlines()if y.startswith('spindle ')).split()[1:])
  a[c][m]=[p,math.log(it)*100,math.log(ac+1)*100,checks,asks/max(1,it),lens/max(1,asks),cuts/max(1,it),hits/max(1,it)*1e3]
 print(t,len(a),'profiles',sum(u[3]for g in a.values()for u in g.values()),'checks')
 print('mode  v0   SE W L  logIt logAc asks len cuts hits')
 for m in sorted(next(iter(a.values()))):
  print('%4d %+.3f %.3f %2d %2d'%(m,*effect([u[m][0]-u[0][0]for u in a.values()])[:4]),*('%.3f'%st.mean(u[m][j]-(u[0][j]if j<=2 else 0)for u in a.values())for j in [1,2,4,5,6,7]))
if __name__=='__main__':
 os.environ['PANEL']='1,3,6,9,11,13,14,16,19,21,24,25'
 trial('spindleCheck','lowland',2,['spindle:'+str(m+32768)for m in [0,3,7,31,519,1159]],.64,4646741)
 report('spindleCheck')
 os.environ['PANEL']='1,2,3,4,5,7,8,9,10,12,13,14,15,16,17,18,19,21,22,23,24,25'
 trial('spindleLarge','pampas',0,['spindle:'+str(m)for m in [0,1,2,3,4,7,9,11,15,23,39,71,135,263,516,1027]],3.4,903915)
 summary(['spindleLarge'])
 report('spindleLarge')
