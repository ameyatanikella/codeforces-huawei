from workshop import *
from both import csv,effect,st,defaultdict,math
def report(t):
 a=defaultdict(dict)
 for row in csv.DictReader(open(d/(t+'.csv'))):
  n=row['name'];c=row['case'];p=float(row['points']);assert p>0
  if not n.startswith('recourse:'):continue
  m=int(n.split(':')[1])&16383
  it,ac,calls,extra,hits,checks=map(int,next(y for y in (b/t/(c+'_'+n+'.log')).read_text().splitlines()if y.startswith('recourse ')).split()[1:])
  a[c][m]=[p,math.log(it)*100,math.log(ac+1)*100,calls,extra,hits,checks]
 print(t,len(a),'profiles',sum(u[6]for g in a.values()for u in g.values()),'checks')
 print('mode  v0   SE W L  logIt logAc calls extra closings')
 for m in sorted(next(iter(a.values()))):
  print('%4d %+.3f %.3f %2d %2d'%(m,*effect([u[m][0]-u[0][0]for u in a.values()])[:4]),*('%.2f'%st.mean(u[m][j]-(u[0][j]if j<=2 else 0)for u in a.values())for j in range(1,6)))
if __name__=='__main__':
 os.environ['PANEL']='3,4,5,6,11,13,16,17,20,23,24'
 trial('recourseCheck','crater',1,['recourse:'+str(m+16384)for m in [0,1,269,275,401]],.48,728351)
 report('recourseCheck')
 os.environ['PANEL']='1,2,3,4,6,7,8,9,11,12,13,14,16,17,18,19,21,22,23,24'
 trial('recourseFlow','clearing',1,['recourse:'+str(m)for m in [0,1,3,5,9,13,17,33,65,129,256,257]],3.39,512590)
 summary(['recourseFlow'])
 report('recourseFlow')
