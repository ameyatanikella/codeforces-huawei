from workshop import *
from both import csv,effect,st,defaultdict,math
def report(t):
 a=defaultdict(dict)
 for row in csv.DictReader(open(d/(t+'.csv'))):
  n=row['name'];c=row['case'];p=float(row['points']);assert p>0
  if not n.startswith('yoke:'):continue
  m=int(n.split(':')[1])&32767
  it,ac,calls,directs,enters,ends,checks,count=map(int,next(y for y in (b/t/(c+'_'+n+'.log')).read_text().splitlines()if y.startswith('yoke ')).split()[1:])
  a[c][m]=[p,math.log(it)*100,math.log(ac+1)*100,checks,calls/1e3,directs,enters,ends,count]
 print(t,len(a),'profiles',sum(u[3]for g in a.values()for u in g.values()),'differential checks')
 print('mode v0   SE W L  logIt logAc calls direct recurse success eligible')
 for m in sorted(next(iter(a.values()))):
  print('%4d %+.3f %.3f %2d %2d'%(m,*effect([u[m][0]-u[0][0]for u in a.values()])[:4]),*('%.2f'%st.mean(u[m][j]-(u[0][j]if j<=2 else 0)for u in a.values())for j in [1,2,4,5,6,7,8]))
if __name__=='__main__':
 os.environ['PANEL']='1,2,5,7,9,10,11,15,16,17,21,23,25'
 trial('yokeCheck','headland',1,['yoke:'+str(m+32768)for m in [0,1,17,33,65,129,1041]],.84,3430915)
 report('yokeCheck')
 del os.environ['PANEL']
 trial('yokeCoast','headland',0,['yoke:'+str(m)for m in [0,1,3,5,9,17,33,65,81,129,257,513,1025,2049,4097]]+['longspur_min','koel_min','bluejay_min'],3.4,1337491)
 summary(['yokeCoast'])
 report('yokeCoast')
