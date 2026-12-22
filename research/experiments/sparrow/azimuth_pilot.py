from workshop import *
from both import csv,effect,st,defaultdict,math
def report(t):
 a=defaultdict(dict)
 for row in csv.DictReader(open(d/(t+'.csv'))):
  n=row['name'];c=row['case'];p=float(row['points']);assert p>0
  if not n.startswith('azimuth:'):continue
  m=int(n.split(':')[1])&32767
  it,ac,checked,asks,uses,groups,changed=map(int,next(y for y in (b/t/(c+'_'+n+'.log')).read_text().splitlines()if y.startswith('rose ')).split()[1:])
  a[c][m]=[p,math.log(it)*100,math.log(ac+1)*100,checked,asks/max(1,it),uses/max(1,it),groups,changed/max(1,groups)]
 print(t,len(a),'profiles',sum(u[3]for g in a.values()for u in g.values()),'checks')
 print('mode  v0   SE W L  logIt logAc asks uses lists changed')
 for m in sorted(next(iter(a.values()))):
  print('%4d %+.3f %.3f %2d %2d'%(m,*effect([u[m][0]-u[0][0]for u in a.values()])[:4]),*('%.3f'%st.mean(u[m][j]-(u[0][j]if j<=2 else 0)for u in a.values())for j in [1,2,4,5,6,7]))
if __name__=='__main__':
 os.environ['PANEL']='1,3,5,7,10,11,13,15,19,21,24,25'
 trial('roseCheck','lowland',0,['azimuth:'+str(m+32768)for m in [0,1,3,65,533]],.57,467821)
 report('roseCheck')
 os.environ['PANEL']='1,2,3,4,5,7,8,9,10,12,13,14,15,17,18,19,21,22,23,24,25'
 trial('roseFlow','gully',2,['azimuth:'+str(m)for m in [0,1,2,3,5,9,17,33,65,129,257,513,515]],3.39,7141853)
 summary(['roseFlow'])
 report('roseFlow')
