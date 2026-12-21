from bench import read,st,math,sys
from collections import defaultdict
a=read(sys.argv[1])
for k in a:
 d=defaultdict(list)
 for f,s in a[k].items():
  if f in a['v39b'] and f in a['repeat']:d[f[:3]].append(s-(a['v39b'][f]+a['repeat'][f])*.5)
 if min(map(len,d.values()))<2:continue
 n=sum(map(len,d.values()))
 se=math.sqrt(sum(st.variance(v)/len(v) for v in d.values()))
 print(k,n,round(sum(st.mean(v)for v in d.values()),4),'+-',round(se,4),'wins',sum(x>1e-7 for v in d.values()for x in v),'loss',sum(x<-1e-7 for v in d.values()for x in v))
 if k not in ['v38','v36d','v39b','repeat']:print(' '.join('%s:%+.3f'%(p,st.mean(v))for p,v in sorted(d.items())))
