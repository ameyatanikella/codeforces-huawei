"""Diagnostic only. A transition is always scored before being added to the fit."""
from collections import defaultdict
import csv,math,statistics as st
order='v15 v16 v17 dg v20 v21 v22 v23 v24'.split()
def pairs(paths,tags):
 a=defaultdict(dict)
 for f in paths:
  for r in csv.DictReader(open(f+'.csv')):
   if r['family'].startswith(tags):
    assert r['valid']=='1'
    a[f,r['family'],r['file']][r['arm']]=r
 return a
def components(A,u,v):
 d=defaultdict(list)
 for (f,g,n),r in A.items():
  x=r[u];y=r[v];assert x['B']==y['B']
  i=int(n.split('_')[1]);p=float(x['points']);t=float(y['points'])-p
  w=t/math.log1p(t/p) if t else p
  e=.002*(float(x['E'])-float(y['E']))*w;c=(int(x['cost'])-int(y['cost']))/float(x['B'])*w
  d[i].append([t-c-e,c,e])
 return [list(map(st.mean,zip(*d[i])))for i in range(1,26)]
def solve(points):
 # Ridge fit. A unit slope costs the squared error of 25 errors of 0.1 points each.
 A=[[sum(x[i]*x[j]for x,y in points)+.25*(i==j) for j in range(3)]+[sum(y*x[i]for x,y in points)]for i in range(3)]
 for i in range(3):
  a=A[i];a[:]=[v/a[i]for v in a]
  for j,b in enumerate(A):
   if j!=i:b[:]=[v-b[i]*t for v,t in zip(b,a)]
 return [a[-1]for a in A]
def evaluate(history):
 rows=[];res=[]
 for u,v,a in zip(order,order[1:],history):
  x=components(a,u,v);w=solve(rows);y=[obs[v][i]-obs[u][i]for i in range(1,26)]
  p=[sum(wi*xi for wi,xi in zip(w,t))for t in x];res+=list(zip(y,p,[sum(q) for q in x]));rows+=list(zip(x,y))
  print(u,v,'observed, raw, component fit',*(round(sum(k),4) for k in [y,list(map(sum,x)),p]),'QG/C/E',*[round(sum(k),4)for k in zip(*x)])
 print('MAE flat, raw, component fit',*(round(st.mean(abs(x[0]-(0 if j==0 else x[j]))for x in res),5)for j in [0,2,1]))
 print('Final slopes',*[round(x,4)for x in solve(rows)])
obs=defaultdict(dict)
for r in csv.DictReader(open('../../results/official_results.csv')):
 obs['dg' if r['version']=='v17_densegate' else r['version']][int(r['test'])]=float(r['points'])
earlier=pairs(['../v21/replay'],'bench_shadow');newer=pairs(['../v22/final','../v22/second'],'proxy')
evaluate([earlier]*4+[newer]*2+[pairs(['../v23/confirm'],'proxy'),pairs(['../v24/confirm'],'proxy')])
