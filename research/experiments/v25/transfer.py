from collections import defaultdict
import statistics as st,math,csv
def table():return defaultdict(lambda:defaultdict(list))
s,q=table(),table()
for r in csv.DictReader(open('../../results/official_results.csv')):s[r['version']][int(r['test'])]=float(r['points'])
Y=range(1,26)
def estimates(paths):
 a=table()
 for fn in paths:
  for r in csv.DictReader(open(fn)):
   if r['family'].startswith(('proxy','bench_shadow')):
    t=int(r['file'].split('_')[1]);v=r['arm'];v='v17_densegate' if v=='dg' else v
    a[v][t].append(float(r['points']))
 return a
old=estimates(['../v21/replay.csv']);new=estimates(['../v22/final.csv','../v22/second.csv'])
recent=estimates(['../v23/confirm.csv'])
current=estimates(['../v24/confirm.csv'])
steps=['v15','v16','v17','v17_densegate','v20','v21','v22','v23','v24']
past=[]
with open('forecast.csv','w')as f:
 w=csv.writer(f);w.writerow('reference target proxy actual slope_earlier shrunk sum_abs_raw sum_abs_shrunk sum_abs_zero'.split())
 for v,u in zip(steps,steps[1:]):
  a=current if u=='v24' else recent if u=='v23' else old if u in old else new
  x=[st.mean(a[u][i])-st.mean(a[v][i]) for i in Y];y=[s[u][i]-s[v][i]for i in Y]
  h=sum(b*t for b,t in past)/(1e-12+sum(b*b for b,t in past))
  h=max(0.,min(1.,h));err=lambda c:sum(abs(b-c*k)for b,k in zip(y,x))
  out=[v,u,sum(x),sum(y),h,h*sum(x),err(1),err(h),err(0)]
  w.writerow(out);print(*[round(a,3)if isinstance(a,float)else a for a in out])
  past+=list(zip(x,y))
print('Current shrinkage',sum(b*t for b,t in past)/sum(b*b for b,t in past))
