from workshop import *
from both import csv,effect,st,defaultdict,math
def report(t):
 a=defaultdict(dict)
 for row in csv.DictReader(open(d/(t+'.csv'))):
  n=row['name'];c=row['case'];p=float(row['points']);assert p>0
  if not n.startswith('parallax:'):continue
  m=int(n.split(':')[1])&32767
  it,ac,count,flip,update,pairs,matched=map(int,next(y for y in (b/t/(c+'_'+n+'.log')).read_text().splitlines()if y.startswith('parallax ')).split()[1:])
  a[c][m]=[p,math.log(it)*100,math.log(ac+1)*100,count,flip,update,pairs,matched]
 print(t,len(a),'profiles',sum(u[6]for g in a.values()for u in g.values()),'checks')
 print('mode  v0   SE W L  logIt logAc calls flip price')
 for m in sorted(next(iter(a.values()))):
  print('%4d %+.3f %.3f %2d %2d'%(m,*effect([u[m][0]-u[0][0]for u in a.values()])[:4]),*('%.2f'%st.mean(u[m][j]-(u[0][j]if j<=2 else 0)for u in a.values())for j in range(1,6)))
 for tag,k in [('reverse',1),('reprice',2)]:
  x=[(g[0][0]+g[k][0]-g[k^3][0]-g[3][0])*.5 for g in a.values()]
  print(tag,'%+.4f %.4f %d/%d'%effect(x)[:4])
if __name__=='__main__':
 os.environ['PANEL']='1,4,6,10,11,13,16,17,20,23,24'
 trial('paraCheck','arroyo',0,['parallax:'+str(m+32768)for m in [0,1,2,3,1096,5252]],.47,445521)
 report('paraCheck')
 os.environ['PANEL']='1,2,3,4,5,6,7,8,11,12,13,14,16,17,18,19,20,21,23,25'
 trial('paraTurn','clearing',2,['parallax:'+str(m)for m in [0,1,2,3,4,8,16,32,64,128,256,516,1032,4104]],3.39,4141478)
 summary(['paraTurn'])
 report('paraTurn')
