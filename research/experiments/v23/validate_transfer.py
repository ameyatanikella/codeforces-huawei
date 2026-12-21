import collections as co, math, statistics as st,csv,sys
from pathlib import Path
def tab():return co.defaultdict(lambda:co.defaultdict(list))
g=tab()
for r in csv.DictReader(open('../../results/official_results.csv')):
 a=r['version'];g['dg' if a=='v17_densegate' else a][int(r['test'])].append(float(r['points']))
def read(path,tag):
 d=tab()
 for r in csv.DictReader(open(path)):
  if r['family'].startswith(tag):
   assert r['valid']=='1'
   d[r['arm']][int(r['file'].split('_')[1])].append(float(r['points']))
 return d
def delta(a,v,u):
 return [st.mean(a[u][i])-st.mean(a[v][i])for i in range(1,26)]
print('Actual vs broader holdout, raw per-test change |e|, tie count')
b=read(sys.argv[1] if len(sys.argv)>1 else 'broad.csv','broad')
v=['v15','v16','v17','dg','v20','v21','v22']
def loss(x,y):return st.mean(abs(i-j)for i,j in zip(x,y))
xx=[];yy=[];rows=[]
for u,w in zip(v,v[1:]):
 x=delta(b,u,w);y=delta(g,u,w);xx+=x;yy+=y
 z=[u,w,sum(y),sum(x),loss(x,y),st.mean(map(abs,y)),st.correlation(x,y)]
 rows.append(z);print(u,w,*[round(x,4)for x in z[2:]])
print('MAE of increments, zero-change MAE, correlation:',round(loss(xx,yy),5),round(st.mean(map(abs,yy)),5),round(st.correlation(xx,yy),5))
print('reference v20, official, local normalized to 25, local delta, W/L/ties on individual instances vs v20')
for k in v+['v18','v23']+[k for k in sorted(b) if k.startswith('lab')]:
 d=delta(b,'v20',k);q=[i-j for t in range(1,26)for i,j in zip(b[k][t],b['v20'][t])]
 print(k,round(sum(map(st.mean,g[k].values())),4)if k in g else '-',round(sum(map(st.mean,b[k].values())),4),round(sum(d),4),sum(x>1e-8 for x in q),sum(x< -1e-8 for x in q),sum(abs(x)<=1e-8 for x in q))
with open('new_forecast.csv','w')as f:
 w=csv.writer(f);w.writerow('reference target actual broad MAE_broad MAE_flat corr'.split());w.writerows(rows)
