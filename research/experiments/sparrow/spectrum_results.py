"""Estimate feature effects from opposite design pairs. The half-difference
eliminates the instance and even-order terms. The within-instance pair mean
eliminates odd-order terms and reveals a prespecified set of interactions.
Cluster uncertainty by generator family."""
from spectrum import names,b,d
from lat_effect import fit
from collections import defaultdict
import sys,statistics as st,csv,math
pairs=['gate+memo','gate+reply','gate+tight','gate+fan','gate+four','gate+sample','gate+price',
       'gate+recovery','four+fan','alternate+hold','alternate+history','hold+history','fan+history',
       'alternate+fan','hold+fan','echo+fan','history+echo','history+reply','history+acceptOld',
       'tight+recovery','tight+discount','depth+early','depth+recovery','depth+tight','archive+reply',
       'priceLink+price','memo+reply','fan+nearest','mirror+archive','mirror+echo','price+early',
       'priceLink+early','target+early','target+gate','cap+history','cap+gate','cap+price','fourWide+nearest']
def design(tags,names=names,pairs=pairs,prefix='spectrum'):
 idx=[tuple(names.index(u)for u in s.split('+')) for s in pairs]
 first=[];second=[]
 for tag in tags:
  by=defaultdict(dict)
  for r in csv.DictReader(open(d/(tag+'.csv'))):
   a=r['name'];c=r['case']
   if not a.startswith(prefix+':')or float(r['points'])<=0:continue
   lines=[l.split()for l in (b/tag/(c+'_'+a+'.log')).read_text().splitlines()]
   m={l[0]:list(map(int,l[1:]))for l in lines if l and l[0]in ('mask','metric')}
   if 'metric' not in m:continue
   by[c][int(a[len(prefix)+1:])]=(m['mask'][0],25*float(r['points']),*m['metric'])
  for c,v in by.items():
   if len(v)<8:continue
   spread=max(.25,st.stdev(y[1]for y in v.values()))
   avg=[]
   for j,(mask,h,it,ac)in v.items():
    if j%2 or j+1 not in v:continue
    other,q,steps,acc=v[j+1]
    assert mask^other==0xffffffff
    x=[1 if mask&(1<<k)else -1 for k in range(len(names))]
    # Report the actual on minus off effect.
    k=(tag,c[:3])
    first.append((k,x,h-q,(h-q)/spread,math.log(it/steps),math.log((ac+1)/(acc+1))))
    avg.append(([x[u]*x[w]for u,w in idx],(h+q)/2))
   if len(avg)<3:continue
   center=list(map(st.mean,zip(*(row[0]for row in avg))))
   level=st.mean(row[1]for row in avg)
   for z,y in avg:
    dz=y-level
    second.append(((tag,c[:3]),[u-v for u,v in zip(z,center)],dz,dz/spread,0,0))
 return first,second
def evaluate(rows,labels,tags,how):
 g=fit(rows);r=fit(rows,2)
 group=[fit([x for x in rows if x[0][0]==tag]) for tag in tags]
 u=fit(rows,4);v=fit(rows,5)
 print(len(rows),'pairs',how,len(set(x[0] for x in rows)),'groups')
 print('variable          norm     se     t     mean     se  step%   kept% by panel')
 for j in sorted(range(len(labels)),key=lambda j:-abs(g[j][0])/max(1e-8,g[j][1])):
  print('%-17s %+.3f %.3f %5.2f   %+.3f %5.3f %5.1f %5.1f'%(labels[j],*g[j],g[j][0]/max(g[j][1],1.e-12),*r[j],100*u[j][0],100*v[j][0]),*['%+.2f'%q[j][0] for q in group])
if __name__=='__main__':
 t=sys.argv[1:];a,h=design(t);evaluate(a,names,t,'on/off');evaluate(h,pairs,t,'interactions')
