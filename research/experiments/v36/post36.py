from decimal import Decimal as D
from pathlib import Path
import statistics as st,collections as co,csv,json,hashlib
fn=Path('../../results/official_results.csv')
results=co.defaultdict(dict)
def ingest(r):
 v,k,t,m,p=r
 record=D(p),int(t),int(m)
 assert int(k) not in results[v] or results[v][int(k)]==record
 results[v][int(k)]=record
for row in list(csv.reader(fn.open()))[1:]:ingest(row)
tentative=[]
ids=list(range(1,26))
labels=['v36_g23','v36_g20']
for v in labels:
 rr=[[v]+l.split() for l in Path('posted'+v[1:].replace('_','')+'.txt').read_text().splitlines()]
 assert [int(r[1])for r in rr]==ids
 if v not in results:tentative+=rr
 else:assert len(results[v])==25
 for r in rr:ingest(r)
if tentative:
 with fn.open('a',newline='') as f:csv.writer(f).writerows(tentative)
def score(v,i):return results[v][i][0]
def total(v):return sum(score(v,k)for k in ids)
for v in labels:
 print(v,total(v),'to 914',914-total(v),'avg and max ms',st.mean(z[1]for z in results[v].values()),max(z[1]for z in results[v].values()),'max MB',max(z[2]for z in results[v].values()))
 for b in ['v27b','v35b']+([labels[0]] if v==labels[1]else []):
  g=[score(v,k)-score(b,k)for k in ids]
  print(b,sum(g),'SE',round(5*st.stdev(g),5),'WLT',*[sum((v>0)-(v<0)==s for v in g)for s in [1,-1,0]],'median',st.median(g),'worst',sorted(enumerate(g,1),key=lambda p:p[1])[:4])
print('better of both by case',sum(max(score(v,i)for v in labels)for i in ids))
print('all recorded by case',sum(max(score(v,i)for v in results if i in results[v])for i in ids))
q=json.load(open('../research_shadow/targets.json'))
def local(name,arm):
 d=co.defaultdict(dict)
 for r in csv.DictReader(open(name+'.csv')):d[r['file']][r['arm']]=D(r['points'])
 return {i:st.mean(r[arm]-r['v27b']for a,r in d.items() if int(a.split('_')[1])==i)for i in ids}
h=local('stagecheck1','v0assembly')
k=local('coast1','vcurr')
past=['v25_g20','v25_g23','v26b','v28','v28b','v28c','v28d','v29','v30','v33b','v33c','v34','v35b']
A,B=labels
def spread(v):return [float(v[i])for i in ids]
r0={i:st.median(score(v,i)for v in past)for i in ids}
av={i:(score(A,i)+score(B,i))/2 for i in ids}
d={i:av[i]-score('v27b',i)for i in ids}
y={i:av[i]-r0[i]for i in ids}
print('Average',sum(av.values()),sum(d.values()),'vs other 13 medians',sum(y.values()))
p=Path('../../results/scorecards/v36_official.csv')
with p.open('w')as f:
 o=csv.writer(f);o.writerow('test v27b v35b v36_g23 delta23 ms23 MB23 v36_g20 delta20 ms20 MB20 paired_mean_delta other_13_median mean_minus_median modeled_N shh_delta coast_mean_delta'.split())
 for i in ids:o.writerow([i,score('v27b',i),score('v35b',i),*[x for v in labels for x in [score(v,i),score(v,i)-score('v27b',i),*results[v][i][1:]]],d[i],r0[i],y[i],q[str(i)]['N'],h[i],k[i]])
for keys in [[4,10,23],[3,4,5,10,23],[1,6,12,17,25],[i for i in ids if q[str(i)]['N']==497],ids]:
 print(keys,'avg vs v27b, v35b, median. v27b vs median. Local default, coast.')
 print(*[round(float(sum(r[i]for i in keys)),6)for r in [d,{i:av[i]-score('v35b',i)for i in ids},y,{i:score('v27b',i)-r0[i]for i in ids},h,k]])
for i in ids:
 print(i,*[round(float(j),5)for j in [score(A,i)-score('v27b',i),score(B,i)-score('v27b',i),score('v27b',i)-r0[i],y[i],h[i],k[i]]])
for z in [h,k,{i:D(0)for i in ids}]:
 for v in [d,y]:
  a,b=spread(z),spread(v)
  print('MAE corr',round(st.mean(abs(t-g)for t,g in zip(a,b)),5),round(st.correlation(a,b),4)if any(a)else '-')
print('correlation of differences to v27b',(st.correlation(*[[float(score(v,i)-score('v27b',i))for i in ids]for v in labels])))
print('correlation of differences to 13 medians',(st.correlation(*[[float(score(v,i)-r0[i])for i in ids]for v in labels])))
