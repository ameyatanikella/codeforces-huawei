from aggregate import *
import math
def calc(tags):
 # Compare each arm against the same population, one observation per
 # group of related seeds. Robust scale keeps volatile cases in balance.
 panels=defaultdict(list);pcts=defaultdict(list)
 both=None;total={}
 for t in tags:
  tag=t.split(',')
  data=read(tag,os.getenv('BASE','spinnaker'))
  arms=set().union(*(x.keys()for x in data.values()))
  both=arms if both is None else both&arms
  total[t]=data
 if not both:return
 for tag,data in total.items():
  for k,row in data.items():
   if not both<=set(row):continue
   y=[row[i]for i in both]
   if len(y)<3 or max(y)-min(y)<1.e-5:continue
   med=st.median(y)
   scale=max(.004,st.median(abs(v-med) for v in y)*1.48)
   q=(tag,k[:3]);n=len(y)
   for arm in both:
    raw=row[arm]
    z=max(-2.5,min(2.5,(raw-med)/scale))
    r=sum(1 if raw>u+1.e-7 else 0 if raw<u-1.e-7 else .5 for u in y)/n
    panels[arm,q].append(z);pcts[arm].append(r)
 rows=[]
 for arm in both:
  t=[(h,st.mean(v)) for (name,h),v in panels.items() if name==arm]
  if len(t)<4:continue
  y=[v for _,v in t]
  v0=st.mean(y);se=st.stdev(y)/len(y)**.5
  per=[round(st.mean(v for (k,h),v in t if k==tag),2) for tag in tags if any(k==tag for (k,h),v in t)]
  rows.append((v0-.35*se,arm,v0,se,sum(w>0 for w in y),len(y),st.mean(pcts[arm]),len(pcts[arm]),per))
 print('solver             z   SEM groups+ rank  cases   panel z')
 for _,arm,v,e,w,n,p,N,t in sorted(rows,reverse=True):print('%-16s %+5.2f %.2f %2d/%2d %4.1f%% %3d'%(arm,v,e,w,n,p*100,N),*t)
if __name__=='__main__':calc(sys.argv[1:])
