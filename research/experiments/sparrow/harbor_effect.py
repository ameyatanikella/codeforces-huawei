"""Compare matched policies within the rank-projection experiment.
Pool repeated contrasts before measuring uncertainty across families."""
from paired import *
def report(tags):
 table=stack(tags,'harbor:0')
 effects={67108864:'keep model',16384:'allow current',268435456:'refresh often',536870912:'refresh fast',1048576:'no incoming',4096:'keep old score',1:'warmer',2:'favor present'}
 arms=set.intersection(*[set(int(k[7:]) for k in a if k.startswith('harbor:'))for a in table.values()])
 if len(arms)<24:raise ValueError('still running')
 for bit,term in effects.items():
  pairs=[(k,k|bit)for k in arms if not(k&bit)and k|bit in arms]
  if not pairs:continue
  groups=defaultdict(list)
  for (p,n),r in table.items():
   x={int(k[7:]):v for k,v in r.items()if k.startswith('harbor:')}
   groups[p,n[:3]].append(st.mean(25*(x[j]-x[i]) for i,j in pairs))
  rows={a:st.mean(v)for a,v in groups.items()}
  g=list(rows.values())
  print('%-15s %2d %+.3f %.3f %2d/%d'%(term,len(pairs),st.mean(g),st.stdev(g)/len(g)**.5,sum(v>1.e-7 for v in g),len(g)),*['%+.3f'%st.mean(x for (q,_),x in rows.items() if q==k)for k in tags])
if __name__=='__main__':report(sys.argv[1:])
