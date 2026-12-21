"""Per-case and sibling-cluster error bars, the influence of each family, and validation."""
from bench import *
import re
def report(tags,variants,refs=['kagu','dunlin']):
 by=collections.defaultdict(lambda:collections.defaultdict(list))
 for tag in tags:
  for r in csv.DictReader((D/(tag+'.csv')).open()):
   if 'status' in r and r['status']!='OK':raise ValueError(r)
   arm=re.sub(':r[0-9]*(?=@|$)','',r['arm'])
   if arm.rsplit('@',1)[0]in refs:arm=arm.split('@')[0]
   k=r['case'];by[k][arm].append(float(r['score']))
 def mean(row,a):return st.mean(row[a])
 def gap(v):
  mu=st.mean(v.values());n=len(v)
  se=st.stdev(v.values())/n**.5
  groups=collections.defaultdict(list)
  for k,x in v.items():groups[k.partition('_s')[0]].append(x)
  sgrp=math.sqrt(sum((sum(x)-mu*len(x))**2 for x in groups.values())*len(groups)/max(1,len(groups)-1))/n
  ci=max(se,sgrp)*1.96
  med=st.median(v.values());frac=sum(x>1e-7 for x in v.values())/n
  h=sorted(v.values());l=round(n*.08);trim=st.mean(h[l:n-l]);omit=st.mean(h[:-1])
  return '%6.3f %.3f %.3f [%+.3f,%+.3f] %+.3f %+.3f %+.3f %3.1f%%'%(mu,se,sgrp,mu-ci,mu+ci,trim,omit,med,frac*100)
 for a in variants:
  print(a,'vs baseline  N    mean SE SE-cluster   CI95     trim8% ex-max median win')
  common={k:v for k,v in by.items() if all(v[x]for x in refs+[a])}
  for b in refs:
   values={k:25*(mean(v,a)-mean(v,b))for k,v in common.items()}
   for low in [0,400]:
    sel={k:v for k,v in values.items()if int(k.split('_N')[-1])>=low}
    if len(sel)>2:print('%-10s %s %4d'%(b,'ALL 'if not low else'400+',len(sel)),gap(sel))
if __name__=='__main__':report(sys.argv[1].split(','),sys.argv[2:])
