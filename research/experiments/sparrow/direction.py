"""One comparable observation per version. Give the two local repetitions
equal weight. Restrict beta fitting to the earlier versions."""
from consistency import *
from collections import defaultdict
def ranks(x):
 a=sorted(set(x));b={t:(sum(q<t for q in x)+.5*sum(q==t for q in x)) for t in a}
 return [b[v]for v in x]
def panel(tag,order):
 by=defaultdict(lambda:defaultdict(list))
 for r in csv.DictReader((d/(tag+'.csv')).open()):
  k=r['name'].removesuffix(':r').removesuffix('_min')
  if k not in order or float(r['points'])<=0:continue
  cost=-int(r['cost'])/int(r['budget']);risk=-float(r['risk'])*.002
  h=float(r['points'])
  by[r['case']][k].append([h,cost,risk,math.log(h)-cost-risk,float(r['time'])])
 return {p:{k:list(map(st.mean,zip(*v)))for k,v in m.items()}for p,m in by.items()}
def raw(cells,keys):
 vals=defaultdict(list)
 for m in cells.values():
  v=[m[k]for k in keys]
  score,cost,safe,gain,wall=map(list,zip(*v))
  sd=max(.00001,st.stdev(score));mu=st.mean(score);cen=st.median(score)
  cols={'score':score,'log score':list(map(math.log,score)),'lower bill':cost,'lower risk':safe,'quality':gain,'bill+risk':[x+y for x,y in zip(cost,safe)],'quality+risk':[x+y for x,y in zip(gain,safe)],'efficiency':[x+y for x,y in zip(gain,cost)],'wall time':wall,'rank':ranks(score),'zscore':[(t-mu)/sd for t in score],'above median':[float(t>cen)for t in score],'stable':[-abs(t-cen)for t in score],'upside':[max(0,t-cen)for t in score],'floor':[min(0,t-cen)for t in score]}
  for name,x in cols.items():vals[name].append(x)
 return {k:list(map(st.mean,zip(*h)))for k,h in vals.items()}
def quick(tags):
 order=receipts(51)
 cells={(t,p):h for t in tags for p,h in panel(t,order).items() if len(h)>12}
 keys=[k for k in order if all(k in r for r in cells.values())and k!='harrier']
 y=[sum(order[k])for k in keys]
 print('tags',*tags,'n',len(keys),len(cells),'obs')
 for nm,v in raw(cells,keys).items():
  print('%-15s %+.3f rho=%.3f'%(nm,corr(v,y),corr(ranks(v),ranks(y))))
if __name__=='__main__':quick(sys.argv[1:])
