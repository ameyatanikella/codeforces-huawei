"""Check whether the paired gradients persist on another generator, and
estimate single-parameter curvature from the means of the symmetric trials.
All response values are within-case contrasts. A scale floor means trivially
solved cases can have no more influence than challenging ones."""
from lat_effect import *
def means(tags):
 grouped=defaultdict(dict)
 for tag in tags:
  for r in csv.DictReader(open(d/(tag+'.csv'))):
   if not r['name'].startswith('latitude:') or not float(r['points'])>0:continue
   c=r['case'];j=int(r['name'].split(':')[1])
   grouped[tag,c][j]=25*float(r['points'])
 by=defaultdict(list)
 for tag in tags:
  seen=defaultdict(int)
  for r in csv.DictReader(open(d/(tag+'.csv'))):
   if not r['name'].startswith('latitude:'):continue
   j=int(r['name'].split(':')[1]);c=r['case'];g=grouped[tag,c]
   if j%2 or j+1 not in g or len(g)<16:continue
   line=(b/tag/(c+'_'+r['name']+'.log')).read_text().splitlines()
   row=next((s for s in line if s.startswith('lat ')),None)
   if not row:continue
   x=list(map(float,row.split()[1:]));by[tag,c].append((x,(g[j]+g[j+1])*.5))
 rows=[]
 for (tag,c),v in by.items():
  spread=max(.25,st.stdev(grouped[tag,c].values()))
  m=st.mean(q for _,q in v)
  q=list(map(st.mean,zip(*[[t*t for t in x]for x,_ in v])))
  for x,z in v:
   rows.append(((tag,c[:3]),[t*t-h for t,h in zip(x,q)],z-m,(z-m)/spread))
 return rows
def crossover(tags):
 raw=load(tags)
 odd=fit(raw)
 even=fit(means(tags),3,.01)
 print('axis         slope    se     bend   se  target')
 for i in sorted(range(len(odd)),key=lambda i:-abs(odd[i][0])/max(.001,odd[i][1])):
  a,b1=odd[i];c,e=even[i]
  opt=-a/(2*c)if c<-.75*e else float('nan')
  print('%-12s %+.3f %.3f  %+.3f %.3f %+.2f'%(names[i],a,b1,c,e,opt))
 if len(tags)<2:return
 for key in tags:
  train=[r for r in raw if r[0][0]!=key];test=[r for r in raw if r[0][0]==key]
  if len(test)<12 or len(train)<20:continue
  beta=fit(train)
  print('test',key,len(test),'pairs')
  for cut in [0,1,2,3]:
   coeff=[v if abs(v)>cut*e else 0. for v,e in beta]
   p=[dot(x[1],coeff)for x in test];y=[r[3] for r in test]
   if not any(p):continue
   z=dot(p,y)/(dot(p,p)*dot(y,y))**.5
   hit=st.mean([float(x*t>0)for x,t in zip(p,y)if abs(t)>1.e-6])
   p25=st.mean([r[2]*(1 if g>0 else -1)for r,g in zip(test,p)])
   print('min t',cut,'n',sum(x!=0 for x in coeff),'corr %.3f success %.3f lift %+.3f'%(z,hit,p25))
if __name__=='__main__':crossover(sys.argv[1:])
