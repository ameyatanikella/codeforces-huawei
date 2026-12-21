"""Estimate one-toggle effects on matched inputs. Average across all
identical settings of other toggles before computing clustered errors."""
from paired import *
labels=['history','bill','start','extend','lower','credit','expiry','depth','ramp','cap']
def compare(codes,tags):
 dat=stack(tags);group=codes.split(',')
 by=defaultdict(list)
 rates=defaultdict(list);raw=defaultdict(list)
 for (p,c),s in dat.items():
  sets=[{int(k.split(':')[1]):y for k,y in s.items()if k.startswith(pre+':')and y>0}for pre in group]
  pool=[v for a in sets for v in a.values()]
  if len(pool)<5:continue
  scale=max(st.stdev(pool),.006)
  for j in range(23):
   bit=1<<j;dif=[]
   for a in sets:
    dif.extend(a[m|bit]-v for m,v in a.items()if not(m&bit)and m|bit in a)
   if dif:
    x=st.mean(dif)
    by[p,c[:3],j].append((x*25,x/scale,len(dif)))
 for (k,c,j),v in by.items():
  raw[j].append(list(map(st.mean,zip(*v))))
  rates[j,k].append(st.mean(x[0]for x in v))
 print(codes,'families  pairs    mean25     SE   scaled      SE  wins  panels')
 def err(v):
  if len(v)<2:return 0.
  return st.stdev(v)/math.sqrt(len(v))
 for j,v in sorted(raw.items()):
  if len(v)<5:continue
  y,q,n=zip(*v)
  nm=labels[j]if codes.startswith('aim')and j<len(labels) else str(1<<j)
  print('%-10s %4d %6.2f   %+.3f %6.3f   %+.3f %6.3f   %2d'%(nm,len(v),st.mean(n),st.mean(y),err(y),st.mean(q),err(q),sum(x>1e-7 for x in y)),*['%+.3f'%st.mean(rates[j,k])for k in tags if rates[j,k]])
if __name__=='__main__':compare(sys.argv[1],sys.argv[2:])
