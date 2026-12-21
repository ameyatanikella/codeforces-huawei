"""Local transfer across pre-existing panels, with no learned scores.
A test is one locally generated input. One profile with two seeds is
kept in the same half in all splits. No judge points enter weighting."""
from predict import *
from itertools import combinations
def fields(tags,keys,individual=False):
 groups=defaultdict(list)
 # Keep generator families in one group even with two sibling seeds.
 tagIndex={'observeL':'bondL','observeM':'juniperM'}
 for t in tags:
  h=defaultdict(lambda:defaultdict(list))
  for r in csv.DictReader((d/(t+'.csv')).open()):
   k=r['name'].removesuffix(':r').removesuffix('_min')
   if t.startswith('observe'):
    if not k.startswith('observe_'):continue
    k=k[8:]
   if k not in keys:continue
   assert 1.48<float(r['time'])<2.3 and float(r['points'])>0
   bill=-int(r['cost'])/int(r['budget']);risk=-.002*float(r['risk']);v=float(r['points'])
   h[r['case']][k].append((v,bill,risk,math.log(v)-bill-risk,float(r['time'])))
  assert len(h)==25 and all(set(key)==set(keys)for key in h.values()),t
  for c,v in h.items():
   groups[tagIndex.get(t,t)].append({k:[e[:4]for e in q]if individual else list(map(st.mean,zip(*q)))for k,q in v.items()})
 return groups
def summary(start,end,tags,save=False):
 official=order0();key=list(official)[start:end];y=[official[k] for k in key]
 groups=fields(tags,key)
 g=list(groups);a=len(g)
 names=['score','rank','zscore','log score','lower bill','lower risk','quality']
 counts=[len(x)for x in groups.values()]
 print(start+1,end,'entries',len(y),'inputs',sum(counts),'groups',a)
 measurements=[raw(dict(enumerate(rows)),key)for rows in groups.values()]
 # Enumerate unordered splits when there are few panels. Preserve a
 # matching sample size and equal weight per independent held-out case.
 halves=[]
 for j in range(a):
  for r in combinations(range(1,a),j):
   l=[0,*r];s=[i for i in range(a)if i not in l]
   if sum(counts[i]for i in l)*2==sum(counts):halves.append((l,s))
 print('split pairs',len(halves))
 print('measure        across halves   pair agree    local to CF  CF pairs  omit local panel   omit solver')
 block={}
 for name in names:
  v=[m[name]for m in measurements]
  def agg(t):return [sum(row[i]*counts[i]for i in t)/sum(counts[i]for i in t)for row in zip(*v)]
  local=agg(range(a));block[name]=local
  rs=[];win=total=0
  for l,s in halves:
   u,b=agg(l),agg(s)
   rs.append(corr(u,b));w,c=concord(u,b)
   win+=w;total+=c
  leave=[corr(agg([i for i in range(a)if i!=j]),y)for j in range(a)]
  r,rho,_,mi,ma,vs,percent=corrs(local,y)
  print('%-14s %+.3f      %5.1f%%       %+.3f          %5.1f%%  %+.3f %+.3f    %+.3f %+.3f'%(name,st.mean(rs)if rs else 0,100*win/max(total,1),r,percent,min(leave),max(leave),mi,ma))
 print('CF score with each group',' '.join('%s %+.2f'%(x,corr(m['score'],y))for x,m in zip(g,measurements)))
 if save:
  stem='resample'+str(end)+'_'+str(sum(counts))
  with (d/(stem+'.csv')).open('w')as out:
   w=csv.writer(out);w.writerow(['version','points',*names])
   for i,k in enumerate(key):w.writerow([k,y[i],*[block[m][i]for m in names]])
 return block
if __name__=='__main__':
 add=sys.argv[1:]
 summary(22,50,'rowanP rowanT juniperV juniperM wakeD wakeF bondC bondL observeL observeM'.split()+add,True)
 summary(22,63,'bondC bondL observeL observeM'.split()+add,True)
 summary(51,63,'bondC bondL observeL observeM'.split()+add)
