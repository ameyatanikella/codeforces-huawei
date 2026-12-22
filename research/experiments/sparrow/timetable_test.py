from timetable import *
from both import csv,st,effect,defaultdict
def report(tag):
 a=defaultdict(dict)
 for row in csv.DictReader(open(d/(tag+'.csv'))):
  n=row['name'];c=row['case'];p=float(row['points']);assert p>0
  if not n.startswith('timetable:'):continue
  m=int(n.split(':')[1])
  lines=(b/tag/(c+'_'+n+'.log')).read_text().splitlines()
  h=next(l for l in lines if l.startswith('timing ')).split()[1:]
  epochs=[tuple(map(float,x.split()[2:]))for x in lines if x.startswith('period ')]
  a[c][m]=[p,*map(int,h),epochs]
 print(tag,len(a),'profiles',sum(u[3]for g in a.values()for u in g.values()),'checks')
 for m in masks():
  assert m.bit_count()==4
  print('mask',''.join('+' if m>>i&1 else '-'for i in range(8)),'N',len(a),m,'%+.3f %.3f %d %d'%effect([g[m][0]-g[0][0]for g in a.values()])[:4])
 assert all(sum((m>>i)&1 for m in masks())==7 for i in range(8))
 print('period and mean trade across the other seven, W/L, million steps, accept k, share legal, relative deficit in log score x1000, average T/scale, debt')
 total=[0.]*8
 for i in range(8):
  def compare(g,j):
   def group(h):return st.mean(g[m][j]for m in masks()if m>>i&1==h)
   return group(1)-group(0)
  diff=[compare(g,0)for g in a.values()]
  ep=[g[0][4]for g in a.values() if len(g[0][4])==8]
  z=[[e[i][2]/1e6,e[i][3]/1e3,e[i][1]/e[i][0],(e[-1][4]-e[i][5])*1e3,e[i][6],e[i][7]]for e in ep]
  print(i,'%+.3f %.3f %d %d'%effect(diff)[:4],*(f'{st.mean(col):.3f}'for col in zip(*z)))
if __name__=='__main__':
 groups=['timetable:'+str(v)for v in [0]+masks()]
 trial('timeCoast','scree',0,groups+['terrace:3','terrace:11','terrace:257','yoke:3','yoke:129','longspur_min','koel_min','bluejay_min'],3.39,5103445)
 summary(['timeCoast'])
 report('timeCoast')
