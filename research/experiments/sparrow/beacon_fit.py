"""Summarize effects of static vs feedback schedules. Report the share
of actual acceptances which started with an archived edge alongside the
share requested, and do a paired comparison to the constant 25% policy."""
from paired import *
def show(tags):
 modes=set();data=defaultdict(list)
 b=Path('bin/sparrow')
 for tag in tags:
  prefix='beaconStats:'if tag.startswith('glow')else 'beacon:';base=prefix+'2';table=read([tag],base)
  for c,g in table.items():
   for k,q in g.items():
    if not k.startswith(prefix):continue
    m=int(k.split(':')[1]);modes.add(m)
    f=b/tag/(c+'_'+k+'.log')
    if not f.exists():continue
    l=next(t for t in f.read_text().splitlines()if t.startswith('beacon '))
    n,ok,new,old,total,repair,a,r=map(float,l.split()[1:])
    if ok<1:continue
    data[m,tag,c[:3]].append([25*(q-g[base]),n/1e6,ok/1000,old/(new+old),repair/ok,a/8,r/8])
 print('mode    n    d25    se   Msteps kAC history repairs quick   fan')
 for m in sorted(modes):
  h=[list(map(st.mean,zip(*v)))for k,v in data.items()if k[0]==m]
  if len(h)<2:continue
  q=list(map(st.mean,zip(*h)))
  print('%8d %2d %+.3f %.3f   %5.2f %4.0f  %.3f   %.3f  %.3f %.3f'%(m,len(h),q[0],st.stdev(r[0]for r in h)/len(h)**.5,*q[1:]))
if __name__=='__main__':show(sys.argv[1:])
