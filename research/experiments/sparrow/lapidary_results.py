"""Audit each incumbent and separate the effects of the finishing moves."""
from pathlib import Path
import sys,statistics as st,csv
d=Path(__file__).parent
b=Path("bin/sparrow")
def read(tags):
 medium=[];large=[]
 for tag in tags:
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   assert float(r['points'])>0
   if r['name']!='lapidary':continue
   f=b/tag/(r['case']+'_lapidary.log')
   if not f.exists():
    assert int(r['case'].split('_N')[-1])<25;continue
   ln=next(l for l in f.read_text().splitlines() if l.startswith('lapidary '))
   n,*items=map(float,ln.split()[1:])
   x=items[:4]+items[4::2];tim=items[5::2]
   assert len(x)==9 and min(x)>0 and x[:4]==sorted(x[:4]) and min(x[4:])>=x[3]
   assert abs(max(x)-float(r['points']))<1.e-7,(r,max(x))
   (medium if n<50 else large).append((x,tim))
 for name,g in [('medium',medium),('large',large)]:
  if not g:continue
  print(name,len(g),'arms     gain SE wins/losses mean time ms')
  for k,label in enumerate('merge1 band merge2 short4 short8 chains long4 long8 short8/4 long8/4'.split(),1):
   i=k if k<9 else 5+(k-9)*3
   j=min(i-1,3)if k<9 else i-1
   v=[25*(x[i]-x[j])for x,t in g]
   ms=1000*st.mean(t[i-4] for x,t in g)if i>=4 else 0
   print('%-10s%+.5f %.5f %2d/%2d %6.2f'%(label,st.mean(v),st.stdev(v)/len(v)**.5,sum(y>1.e-7 for y in v),sum(y< -1.e-7 for y in v),ms))
if __name__=='__main__':read(sys.argv[1:])
