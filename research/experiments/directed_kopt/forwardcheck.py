"""Estimate the precision of local and judge-side comparisons. Aggregate
predefined metrics per solver and measure prediction on the same cases.
Report leave-one-solver-out sensitivity and cross-panel reproducibility.
"""
from generalize import *
def metrics(groups):
 data=read(groups)
 variants=[a for a in sorted(set.intersection(*(set(r)for r in data.values())))if '~' not in a and ':'not in a and a not in ('v38','v36d')]
 names=['mean','vote','scaled','trim','cost','gain','risk']
 record=defaultdict(list)
 for k,row in data.items():
  def avg(t,attr):return st.mean(float(row[v][attr])for v in (t,t+'~')if v in row)
  scores=[avg(t,'points')for t in variants]
  sd=st.pstdev(scores);mu=st.mean(scores)
  ref=st.mean(avg(t,'points') for t in ['dunlin','spoonbill','judge403035776','kaguc'])
  for i,t in enumerate(variants):
   x=scores[i];v=st.mean((x-y>1.e-6)-(x-y< -1.e-6)for y in scores)
   record[t].append([25*(x-ref),v,(x-mu)/(.012+sd),25*(x-mu),-avg(t,'cost')/avg(t,'budget'),avg(t,'gain')/int(k[-1].split('N')[-1]),-avg(t,'risk')])
 summary={}
 for t,lines in record.items():
  cols=list(zip(*lines))
  m=len(lines)//10
  d=[st.mean(q)for q in cols];d[3]=st.mean(sorted(cols[3])[m:len(lines)-m])
  summary[t]=dict(zip(names,d))
  summary[t]['se']=st.stdev(cols[0])/math.sqrt(len(lines))
  summary[t]['drop']=st.mean(sorted(cols[0])[:-max(1,len(lines)//25)])
  summary[t]['wins']=sum(x>1.e-6 for x in cols[0]);summary[t]['loss']=sum(x< -1.e-6 for x in cols[0])
 return names,summary
def corr(x,y):return st.correlation(x,y) if max(x)>min(x)and max(y)>min(y)else 0.
def splitcheck(groups,output=True):
 names,a=metrics(groups);actual=truth()
 subset=[q for q in a if q in actual]
 high=sorted(subset,key=lambda q:-actual[q])[:round(.75*len(subset))]
 panels=[metrics([t])[1]for t in groups]
 def stability(names0,f):
  x=[a[t][f]for t in names0];y=[actual[t]for t in names0]
  z=[(x[i]-x[j])*(y[i]-y[j])for i,j in combinations(range(len(x)),2)]
  vals=[corr(x[:i]+x[i+1:],y[:i]+y[i+1:])for i in range(len(x))]
  split=corr(*[[u[t][f]for t in names0]for u in panels])if len(panels)==2 else float('nan')
  return [corr(x,y),st.mean((v>0)+.5*(v==0)for v in z),min(vals),max(vals),split]
 print(*groups,'n',len(subset),len(high),'Columns are r, pair hit rate, min/max r omitting one version, panel-to-panel r. Repeat for upper 75%.')
 report=[]
 for f0 in names:
  y=stability(subset,f0)+stability(high,f0)
  print('%7s'%f0,*['%+.2f'%v for v in y])
  report.append([f0,*y])
 if output:
  file=k/('correlation_'+str(len(groups))+'.csv')
  with file.open('w')as fp:
   w=csv.writer(fp);w.writerow(['feature']+[q+'_'+t for q in ('all','top')for t in ['r','pair','min','max','split']]);w.writerows(report)
  file=k/('predictions_'+str(len(groups))+'.csv')
  with file.open('w')as fp:
   w=csv.writer(fp);w.writerow(['version','official_minus_D',*next(iter(a.values())).keys()])
   for t in sorted(a):w.writerow([t,actual.get(t,''),*a[t].values()])
 for t in sorted(a,key=lambda k:-a[k]['scaled']):
  if t not in actual or t in ('pathlk26','pathlk34','pathlk36','pathlk42','pathlk44','pathlk41'):
   q=a[t];print('%10s %+.3f ±%.3f %+.3f %2d/%2d %+.3f %+.3f'%(t,q['mean'],q['se'],q['drop'],q['wins'],q['loss'],q['vote'],q['scaled']))
 return a,report
if __name__=='__main__':splitcheck(sys.argv[1:])
