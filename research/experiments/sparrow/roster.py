"""Evaluate release choices over all matching end-to-end screens. Family
means give each independently specified shape one vote. The alternatives
always see the same time limit, case, and temperature seed as the control."""
from panel import *
import re
from itertools import combinations
def data(names):
 times={}
 for sh in d.glob('b*.sh'):
  for line in sh.read_text().splitlines():
   if 'bench.py 'not in line:continue
   tag,root,ids,tl,*arms=line.split('bench.py ')[1].split()
   if tag=='gateB' or not root.startswith('@')or len(ids)>4:continue
   prefix=root.split('/')[-1]
   if prefix not in ('broad','mixed','atlas','indigo','heath','alpine','forest'):continue
   if float(tl)<float(os.getenv('LOW','1.22')):continue
   times[tag]=(prefix,float(tl))
 times['gateB2']=('broad',1.25)
 rows=[]
 for tag,(folder,tl) in times.items():
  p=d/(tag+'.csv')
  if not p.exists():continue
  if os.getenv('ALLOW')and tag not in os.getenv('ALLOW').split():continue
  tb=defaultdict(lambda:defaultdict(list))
  for r in csv.DictReader(p.open()):
   name=r['name'].removesuffix(':r').removesuffix('_min')
   if name not in names:continue
   if float(r['points'])<=0 or abs(float(r['time'])-tl)>.12:continue
   tb[r['case']][name].append(float(r['points']))
  for c,g in tb.items():
   if not all(m in g for m in names):continue
   n,deg,mob,fix=feature(b/folder/(c+'.in'))
   y=[25*(st.mean(g[m])-st.mean(g[names[0]]))for m in names]
   rows.append((folder,c[:3],tag,c,tl,(n,deg,mob,fix),y))
 return rows
def summary(t):
 s=sum(t)/len(t)
 e=st.stdev(t)/len(t)**.5 if len(t)>1 else 0.
 return s,e
def metrics(rows):
 v=defaultdict(list)
 for folder,key,tag,c,tl,f,y in rows:v[folder,key].append(y)
 agg={k:list(map(st.mean,zip(*a)))for k,a in v.items()}
 return list(zip(*(x for x in agg.values())))
def show(a,names):
 print('Base',names[0],'arms',*names[1:])
 print('condition       n fam',*['%13s'%m for m in names[1:]])
 for k,test in [('all',lambda n,a,b,c:1),('zero',lambda n,a,b,c:a==0.),('sparse',lambda n,a,b,c:0.<a<.8),('middle',lambda n,a,b,c:.8<=a<2.8),('dense',lambda n,a,b,c:a>=2.8),('locked',lambda n,a,b,c:b<.32),('partial',lambda n,a,b,c:.32<=b<.7),('loose',lambda n,a,b,c:b>=.7),('free',lambda n,a,b,c:a==0. and b>.7),('small',lambda n,a,b,c:n<311),('large',lambda n,a,b,c:n>=400),('long',lambda *x:1)]:
  r=[z for z in a if test(*z[-2]) and (k!='long'or z[4]>=2.2)]
  if not r:continue
  m=metrics(r)
  print('%-11s %5d %3d'%(k,len(r),len(m[0])),*['  %+5.2f/%4.2f'%summary(q)for q in m[1:]])
def choose(rows,names):
 # Rules use only the input. Each evaluation predicts a held-out panel
 # using a different set of model families. Compare with fixed choices.
 key=list(sorted(set(r[0]for r in rows)))
 def stat(t):
  return summary([st.mean(r)for r in t.values()])
 for split in range(5):
  def which(f):
   n,m,p,fixed=f
   return [0,int(m>=.2),int(m>=2),int(m>=.2)+int(m>=2),int(m>=.2)+int(m>=2)+3*(p>=.65)][split]
  results=defaultdict(list);counts=defaultdict(int)
  for fold in key:
   train=defaultdict(list)
   for r in rows:
    if r[0]!=fold:train[which(r[-2])].append(r)
   if not train:return
   overall=metrics([r for r in rows if r[0]!=fold])
   for r in rows:
    if r[0]!=fold:continue
    group=train[which(r[-2])]
    scores=metrics(group) if group else overall
    rank=[(sum(x)+5*st.mean(t))/(len(x)+5)for x,t in zip(scores,overall)]
    j=max(range(len(scores)),key=rank.__getitem__)
    results[r[:2]].append(r[-1][j])
    counts[names[j]]+=1
  print('rule',split,'%+.3f +/- %.3f'%stat(results),dict(counts))
if __name__=='__main__':
 from leader import control
 names=sys.argv[1:]or list(dict.fromkeys([control().removesuffix('_min'),'spinnaker','kestrel','osprey','peregrine','linnet']))
 rows=data(names);show(rows,names);choose(rows,names)
