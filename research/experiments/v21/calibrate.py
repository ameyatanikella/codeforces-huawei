import csv,math,statistics as st,collections as co,sys
V=['v15','v16','v17','v18','dg','v20']; T=range(1,26)
ref=co.defaultdict(dict)
for r in csv.DictReader(open('../../results/official_results.csv')):
 ref[{'v17_densegate':'dg'}.get(r['version'],r['version'])][int(r['test'])]=float(r['points'])
raw=co.defaultdict(list)
for r in csv.DictReader(open('replay.csv')):
 assert int(r['valid'])
 raw[r['arm'],int(r['file'].split('_')[1])].append(float(r['points']))
assert all(len(raw[v,t])==3 for v in V for t in T)
def m(v,t):return st.mean(raw[v,t])
def pred(v,t,train):return m(v,t)*st.mean(ref[w][t]/m(w,t) for w in train)
def report(v,train,write=False):
 y=[ref[v][t] for t in T]; a=[m(v,t) for t in T];b=[pred(v,t,train) for t in T]
 def err(x):return st.mean(abs(i-j) for i,j in zip(x,y))
 print(f'| {v} | {sum(a):.3f} | {sum(y):.3f} | {err(a):.3f} | {sum(b):.3f} | {err(b):.3f} | {sum(b)-sum(y):+.3f} |')
 if write:
  for t,x,o,p in zip(T,a,y,b):out.writerow([v,t,*raw[v,t],x,o,x-o,p,p-o])
with open('calibration.csv','w') as f:
 out=csv.writer(f);out.writerow('version test local1 local2 local3 raw official raw_error predicted error'.split())
 print('| version | raw | judge | MAE | LOOV | MAE | bias |')
 for v in V:
  if v in ref:report(v,[w for w in V if w in ref and w!=v],True)
  else:print(v,sum(m(v,t) for t in T))
print('v20 forward')
report('v20',['v15','v16','v17','dg'])
print('test | N | M/N | width | v20 raw | official | delta | d20 vs 15-17 local | official | c/B | avg G | avg E |')
from pathlib import Path
if not Path('../research_v20/bench_shadow').exists():sys.exit(0)
for t in T:
 path=next(Path('../research_v20/bench_shadow').glob(f'sh_{t:02}_*.in'));f=open(path);n=int(f.readline().split()[0])
 for _ in range(n*3):next(f)
 a=int(next(f))
 for _ in range(a):next(f)
 width=st.mean(int(h)-int(l) for l,h in map(str.split,f))/n
 r=next(r for r in csv.DictReader(open('replay.csv')) if r['arm']=='v20' and r['file']==path.name)
 print('%2d|%3d|%.1f|%.2f|%5.2f|%5.2f|%+5.2f|%+.2f|%+.2f|%.3f|%.1f|%.3f'%(t,n,a/n,width,m('v20',t),ref['v20'][t],pred('v20',t,['v15','v16','v17','dg'])-ref['v20'][t],m('v20',t)-st.mean(m(v,t) for v in V[:3]),ref['v20'][t]-st.mean(ref[v][t] for v in V[:3]),int(r['cost'])/int(r['B']),float(r['G'])/n,float(r['E'])/n))
