"""Compare incremental improvement over archived routes. E.g.
python3 research/experiments/sparrow/increment.py fordB fordX
Bit 32768 activates internal validation only."""
from pathlib import Path
import sys,csv,statistics as st,collections
d=Path(__file__).parent
def show(tags):
 rows=collections.defaultdict(list);family=collections.defaultdict(list)
 count=0
 for tag in tags:
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   z=r['stats'].split();raw=int(r['arm']);m=raw&~32768
   if not z or z[0]not in ('nest','ford'):raise ValueError(z)
   steps,states,built,changes,disp=map(int,z[1:6])
   if z[0]=='ford':count+=built if raw&32768 else 0;full=built/steps if steps else 0
   else:count+=int(z[7]);full=-1
   q=25*float(r['delta'])
   rows[m].append((q,1000*float(r['time']),steps,states*.001,full,changes,disp))
   family[tag,r['case']].append(q)
 print(' '.join(tags),len(family),'inputs, checked',count,'partial or full paths by direct recomputation')
 print('mode      N  mean25    SE  wins best25   ms    jobs     kDP  complete   gains agents')
 def report(m,x):
  a=list(map(st.mean,zip(*x)));s=[v[0] for v in x]
  se=st.stdev(s)/len(s)**.5 if len(s)>1 else 0.
  text='%7s %3d %+.4f %.4f %3d %6.3f'% (m,len(s),a[0],se,sum(u>1e-7 for u in s),max(s))
  if len(a)>1:text+=' %5.1f %6.1f %7.1f %8s %6.2f %6.1f'%(*a[1:4],'-' if a[4]<0 else '%.1f%%'%(a[4]*100),*a[5:])
  return a[0]-.6*se,text
 print(report('oracle',[(max(v),)for v in family.values()])[1])
 for _,line in sorted([report(m,x)for m,x in rows.items()],reverse=True):print(line)
if __name__=='__main__':show(sys.argv[1:])
