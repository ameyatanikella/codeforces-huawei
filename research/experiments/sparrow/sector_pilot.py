from workshop import *
from both import csv,effect,st,defaultdict,math
def report(t):
 a=defaultdict(dict)
 for row in csv.DictReader(open(d/(t+'.csv'))):
  n=row['name'];c=row['case'];p=float(row['points']);assert p>0
  if not n.startswith('sector:'):continue
  m=int(n.split(':')[1])&16383
  it,ac,groups,links,hit,reach=map(int,next(y for y in (b/t/(c+'_'+n+'.log')).read_text().splitlines()if y.startswith('sector ')).split()[1:])
  size=min(int(c.split('N')[-1]),18 if m&2 else 143 if m&4 else 57)
  a[c][m]=[p,math.log(it)*100,math.log(ac+1)*100,groups,hit/max(1,links),reach/max(1,groups*size)]
 print(t,len(a),'profiles',sum(u[3]for g in a.values()for u in g.values()),'groups')
 print('mode  v0   SE W L  logIt logAc groups hit reach')
 for m in sorted(next(iter(a.values()))):
  print('%4d %+.3f %.3f %2d %2d'%(m,*effect([u[m][0]-u[0][0]for u in a.values()])[:4]),*('%.3f'%st.mean(u[m][j]-(u[0][j]if j<=2 else 0)for u in a.values())for j in range(1,6)))
if __name__=='__main__':
 os.environ['PANEL']='4,6,7,11,13,15,16,19,23,25'
 trial('sectorCheck','lowland',2,['sector:'+str(m+16384)for m in [0,1,3,5,1025,2049]],.48,8418301)
 report('sectorCheck')
 os.environ['PANEL']='1,2,4,5,6,8,9,10,12,13,14,16,17,18,19,20,21,23,24,25'
 trial('sectorFlow','gully',2,['sector:'+str(m)for m in [0,1,3,5,9,17,33,65,129,513,1025,2049,12289]],3.39,245117)
 summary(['sectorFlow'])
 report('sectorFlow')
