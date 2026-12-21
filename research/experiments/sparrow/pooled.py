from differences import *
from math import sqrt
def pooled(tags,baselines,names):
 print('method           n fam    pts     se   gain   risk   bill   arcs  move   max  loops')
 for name in names:
  by=collections.defaultdict(list)
  for tag in tags:
   folder= ('broad' if tag.endswith('B') else 'mix' if tag.endswith('X') else tag)
   for ref in baselines:
    for c,z in data(tag,ref,name):by[folder,c[:3]].append(z)
  if len(by)<5:continue
  fam=[list(map(st.mean,zip(*rows)))for rows in by.values()]
  acc=list(map(st.mean,zip(*fam)))
  err=25*st.stdev(r[0]for r in fam)/sqrt(len(by))
  print('%-15s%4d %3d %+6.3f %6.3f'%(name,sum(map(len,by.values())),len(by),25*acc[0],err),*['%+6.3f'%(25*x)for x in acc[1:4]],*['%5.3f'%x for x in acc[4:7]],'%5.1f'%acc[7])
if __name__=='__main__':pooled(sys.argv[1].split(','),sys.argv[2].split(','),sys.argv[3:])
