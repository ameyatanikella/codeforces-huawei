"""Separate two old experiments. Do not use equivalent release names
to merge the truncated proposal and differently timed full runs."""
from pathlib import Path
from collections import defaultdict
import csv,sys,math,statistics as st
d=Path(__file__).parent
def ranks(v):return [(sum(x>h for h in v)+.5*sum(x==h for h in v))/len(v) for x in v]
def measures(p,t):
 n=len(p)
 pairs=[(u-v)*(x-y) for i,(u,x)in enumerate(zip(p,t))for v,y in zip(p[:i],t[:i])if x!=y]
 rho=lambda a,b:st.correlation(a,b)if max(a)>min(a)and max(b)>min(b) else 0.
 return (st.mean(abs(a-b)for a,b in zip(p,t)),st.mean(a-b for a,b in zip(p,t)),st.mean((a-b)**2 for a,b in zip(p,t))**.5,rho(p,t),rho(ranks(p),ranks(t)),st.mean(.5 if v==0 else float(v>0)for v in pairs))
def refwin(v):
 return [sum(1 if x>y else .5 if x==y else 0 for y in v[:41])/41 for x in v]
def refscale(v):
 a=st.mean(v[:41]);s=.005+st.stdev(v[:41])
 return [(x-a)/s for x in v]
def old(mode):
 full=[l.split()for l in (d/'runs.tsv').read_text().splitlines()[:90]]
 data=defaultdict(dict);names=[]
 for j,(sid,k,*_)in enumerate(full,1):
  if j>22:names.append(k)
 for which in 'LM':
  for tag in [('equal' if mode=='equal_'else'observe')+which,'equalNext'+which]:
   for r in csv.DictReader(open(d/(tag+'.csv'))):
    n=r['name']
    if not n.startswith(mode):continue
    name=n[len(mode):];case=r['case']
    if name in names:
     assert name not in data[which,case]
     data[which,case][name]=float(r['points'])
 print(mode,len(data),min(map(len,data.values())),max(map(len,data.values())))
 if len(data)!=50 or any(set(a)!=set(names)for a in data.values()):return
 label=[float(r[2])for r in full][22:]
 def seq(fn):return [25*st.mean(v) for v in zip(*(fn([r[n]for n in names])for r in data.values()))]
 for key,fn in zip(['mean','win rank','std score'],[lambda v:v,refwin,refscale]):
  x=seq(fn)
  tr=x[:41];y=label[:41]
  cut=st.mean(tr);mu=st.mean(y)
  slope,intercept=st.linear_regression(tr,y)
  p=[intercept+slope*z for z in x[41:]]
  print(key,'r_train %.3f'%st.correlation(tr,y),'validation MAE bias RMSE pearson rank pairs',*('%.3f'%q for q in measures(p,label[41:])))
  if key=='mean':print('earlier mean',*('%.3f'%q for q in measures([mu]*27,label[41:])))
if __name__=='__main__':
 for m in ('equal_','observe_'):old(m)
