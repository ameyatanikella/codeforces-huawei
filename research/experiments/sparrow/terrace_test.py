from workshop import *
from both import csv,effect,st,defaultdict,math
def report(t):
 a=defaultdict(dict)
 for row in csv.DictReader(open(d/(t+'.csv'))):
  n=row['name'];c=row['case'];p=float(row['points']);assert p>0
  if not n.startswith('terrace:'):continue
  m=int(n.split(':')[1])&32767
  it,ac,asked,good,checks,other=map(int,next(y for y in (b/t/(c+'_'+n+'.log')).read_text().splitlines()if y.startswith('terrace ')).split()[1:])
  a[c][m]=[p,math.log(it)*100,math.log(ac+1)*100,checks,asked/1e3,good/max(1,asked),other/max(1,good)]
 print(t,len(a),'profiles',sum(u[3]for g in a.values()for u in g.values()),'exhaustive checks')
 print('mode  v0   SE W L  logIt logAc asks legal other')
 for m in sorted(next(iter(a.values()))):
  print('%4d %+.3f %.3f %2d %2d'%(m,*effect([u[m][0]-u[0][0]for u in a.values()])[:4]),*('%.3f'%st.mean(u[m][j]-(u[0][j]if j<=2 else 0)for u in a.values())for j in [1,2,4,5,6]))
if __name__=='__main__':
 os.environ['PANEL']='1,2,5,7,10,11,14,15,18,19,21,22,23'
 trial('terraceCheck','lowland',0,['terrace:'+str(m+32768)for m in [0,1,5,15,65,135]],.88,8157505)
 report('terraceCheck')
 os.environ['PANEL']='1,2,3,4,5,7,8,9,11,12,13,14,16,17,18,19,20,21,22,23,24,25'
 trial('terraceLarge','ascent',2,['terrace:'+str(m) for m in [0,1,3,5,7,9,11,17,33,65,129,257]],3.4,9043512)
 summary(['terraceLarge'])
 report('terraceLarge')
