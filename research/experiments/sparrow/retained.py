"""Estimate how long an effect lasts by measuring gain in the current
route as well as in the saved best legal route. Run snapshots are loaded
by the same checks as the first analysis. No outcomes define eligibility.
"""
from switchback_results import *
def calculate(g,start,end,restrict):
  m=len(labels)
  results=[[0.]*9 for _ in labels]
  slots=len0=0
  for j in range(start,end):
   rows=[]
   for w in g:
    p=w[j]
    if restrict and p[3]>p[4]+2.:continue
    cases=(w[j+1],w[j+4],w[j+12])
    log=[p[3]-w[j-4][3],p[4]-w[j-4][4],*[u[3]-p[3]for u in cases],
          *[u[4]-p[4]for u in cases],float(w[j+12][4]>p[4]+1e-8)]
    rows.append((p[0],log))
   n=len(rows)
   if n<2:continue
   slots+=1;len0+=n
   av=[sum(q)/n for q in zip(*(p for mask,p in rows))]
   for mask,line in rows:
    v=[2*(a-b)/(n-1)for a,b in zip(line,av)]
    for k,out in enumerate(results):
     if mask>>k&1:
      for i,x in enumerate(v):out[i]+=x
     else:
      for i,x in enumerate(v):out[i]-=x
  if slots:return [[x/slots for x in o]for o in results],slots,len0
def estimate(tags):
  cases=loadtraces(tags)
  def norm(v):
   return st.mean(v),st.stdev(v)/len(v)**.5 if len(v)>1 else float('nan')
  def show(v,factor):
   e,s=norm(v);return '%+7.2f(%6.2f)'%(e*factor,s*factor)
  with (d/('retention'+str(len(cases))+'.csv')).open('w')as dest:
   out=csv.writer(dest)
   out.writerow('tag case phase eligibility slots samples name preWalk preBest walk1 walk4 walk12 best1 best4 best12 raised'.split())
   for restrict in (False,True):
    for low,high in ((12,44),(44,79),(79,117)):
     h={}
     for key,tr in cases.items():
      v=calculate(tr,low,high,restrict)
      if not v:continue
      data,slots,used=v;h[key]=v
      for name,row in zip(labels,data):out.writerow([*key,low,int(restrict),slots,used,name,*row])
     print('eligible' if restrict else 'all',low,high,'cases',len(h),'slots',sum(q[1]for q in h.values()),'samples',sum(q[2]for q in h.values()))
     if len(h)<10:continue
     print('label           pre4           after1          after4          after12          win12 pp')
     for i,label in enumerate(labels):
      v=list(zip(*(x[0][i] for x in h.values())))
      selected=[1,5,6,7]if restrict else[0,2,3,4]
      print('%-12s'%label,*[show(v[q],1000)for q in selected],show(v[-1],100))
if __name__=='__main__':estimate(sys.argv[1:])
