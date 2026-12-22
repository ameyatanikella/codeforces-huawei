from workshop import *
from both import csv,effect,st,defaultdict,math
def report(t):
 a=defaultdict(dict)
 for row in csv.DictReader(open(d/(t+'.csv'))):
  n=row['name'];c=row['case'];p=float(row['points']);assert p>0
  if not n.startswith('polaris:'):continue
  m=int(n.split(':')[1])&16383
  u=next(y for y in (b/t/(c+'_'+n+'.log')).read_text().splitlines()if y.startswith('polar ')).split()[1:]
  it,ac,groups,changed,ny=map(int,u[:5]);avg=float(u[5])
  assert groups*32==ny>=changed
  a[c][m]=[p,math.log(it)*100,math.log(ac+1)*100,groups,changed/max(ny,1),avg/max(1,groups)]
 print(t,len(a),'profiles',sum(u[3]*32 for g in a.values()for u in g.values()),'slots')
 print('mode  v0   SE W L  logIt logAc lists changed sum')
 for m in sorted(next(iter(a.values()))):
  print('%4d %+.3f %.3f %2d %2d'%(m,*effect([u[m][0]-u[0][0]for u in a.values()])[:4]),*('%.3f'%st.mean(u[m][j]-(u[0][j]if j<=2 else 0)for u in a.values())for j in range(1,6)))
if __name__=='__main__':
 os.environ['PANEL']='1,4,6,10,13,16,17,19,23,25'
 trial('polarCheck','arroyo',2,['polaris:'+str(m+16384)for m in [0,1,132,260,519]],.45,652632)
 report('polarCheck')
 os.environ['PANEL']='1,2,3,4,5,6,7,8,10,11,12,13,14,16,17,18,19,20,21,23,24,25'
 trial('polarFlow','clearing',0,['polaris:'+str(m)for m in [0,1,3,4,5,6,8,9,20,36,132,260,516,1030]],3.39,152639)
 summary(['polarFlow'])
 report('polarFlow')
