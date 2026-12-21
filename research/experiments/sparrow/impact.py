from aggregate import *
import math
def panel(tag,root,names):
 tab=read([tag]);rows=[]
 for c,v in tab.items():
  if not set(names)<=v.keys():continue
  p=next((b/root).glob(c+'.in'));n=int(c.split('N')[-1])
  with p.open()as f:
   h=f.readline().split()
   for j in range(3*n):f.readline()
   m=int(f.readline().strip())
   for j in range(m):f.readline()
   mob=st.mean(y-x for x,y in (tuple(map(int,f.readline().split())) for j in range(n)))/n
  spread=st.stdev(v.values())
  rows.append((c,n,m/n,mob,spread,[25*(v[x]-v['spinnaker'])for x in names]))
 return rows
b=Path('bin/sparrow')
if __name__=='__main__':
 names=sys.argv[1:]or['sweep:1024','raven_min','lark_min','talon_min','rook_min']
 rows=panel('atlasA','atlas',names)+panel('fixedB','broad',names)
 print('condition     count spread',*names)
 for name,cond in [('all',lambda x:True),('small',lambda x:x[1]<=310),('big',lambda x:x[1]>=400),('few arcs',lambda x:x[2]<.2),('medium',lambda x:.2<=x[2]<2),('many arcs',lambda x:x[2]>=2),('rigid',lambda x:x[3]<.35),('loose',lambda x:x[3]>=.75),('low variance',lambda x:x[4]<.015),('medium var',lambda x:.015<=x[4]<.05),('high var',lambda x:x[4]>=.05)]:
  a=[v for v in rows if cond(v)]
  if not a:continue
  print('%-13s%3d %.4f'%(name,len(a),st.mean(v[4]for v in a)),*['%+.2f'%st.mean(y) for y in zip(*(v[-1]for v in a))])
