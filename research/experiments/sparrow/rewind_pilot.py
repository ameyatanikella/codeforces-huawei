from workshop import *
from both import csv,effect,st,defaultdict,math
def report(t):
 a=defaultdict(dict)
 for row in csv.DictReader(open(d/(t+'.csv'))):
  n=row['name'];c=row['case'];p=float(row['points']);assert p>0
  if not n.startswith('rewind_lab:'):continue
  it,ac,tried,paths,legal,got,multi,records,checks,life=map(int,next(y for y in (b/t/(c+'_'+n+'.log')).read_text().splitlines()if y.startswith('rewind ')).split()[1:])
  assert tried>=paths>=legal>=got>=multi
  a[c][int(n.split(':')[1])&4095]=[p,math.log(it)*100,tried,paths,legal,got,multi,records,checks,life/max(got,1)]
 print(t,len(a),'profiles, complete checks',sum(u[8]for g in a.values()for u in g.values()))
 print('mode  v0   SE W L  logIt tried paths legal got multi records checks age')
 for m in sorted(next(iter(a.values()))):
  print('%4d %+.3f %.3f %2d %2d %+.1f'%(m,*effect([u[m][0]-u[0][0]for u in a.values()])[:4],st.mean(u[m][1]-u[0][1]for u in a.values())),*('%.1f'%st.mean(u[m][j]for u in a.values())for j in range(2,10)))
if __name__=='__main__':
 os.environ['PANEL']='2,6,7,13,16,17,18,21,22,25'
 trial('rewindCheck','thicket',2,['rewind_lab:'+str(m+4096)for m in [0,1,1171,133,73]],.48,8418301)
 report('rewindCheck')
 os.environ['PANEL']='1,2,3,4,5,7,8,10,12,13,14,16,17,18,19,20,21,23,24,25'
 trial('rewindFlow','ascent',0,['rewind_lab:'+str(m)for m in [0,1,3,5,9,17,65,129,513,1033]],3.39,645117)
 summary(['rewindFlow'])
 report('rewindFlow')
