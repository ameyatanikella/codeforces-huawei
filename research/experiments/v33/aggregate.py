"""Paired full-score differences grouped by generator profile."""
import csv, math,statistics as st,random,collections,sys
from pathlib import Path
def read(fn):
 out=collections.defaultdict(dict)
 for row in csv.DictReader(open(fn)):
  assert row['valid']=='1' and not row['log']
  assert row['arm']not in out[row['file']]
  out[row['file']][row['arm']]=row
 return out
def diff(u,v):
 p,t=float(u['points']),float(v['points'])-float(u['points'])
 assert u['B']==v['B']
 w=t/math.log1p(t/p)if t else p
 r=.002*(float(u['E'])-float(v['E']))*w
 c=w*(int(u['cost'])-int(v['cost']))/int(u['B'])
 return t-c-r,c,r,t
def estimate(rows):
 groups=collections.defaultdict(list)
 for k,v in rows:groups[k].append(v)
 samples=[st.mean(x[-1]for x in g)for g in groups.values()]
 n=len(samples);rnd=random.Random(330188)
 bs=sorted(st.mean(rnd.choices(samples,k=n))*25 for i in range(10000))
 return [len(rows),n,*[round(st.mean(x)*25,6)for x in zip(*(v for k,v in rows))],round(st.stdev(samples)*25/n**.5,6),round(bs[249],5),round(bs[9749],5),sum(v[-1]>0 for k,v in rows),sum(v[-1]<0 for k,v in rows),sum(v[-1]==0 for k,v in rows)]
def run(suffix):
 y='v33'+suffix.lower()
 tab=[]
 def add(n,d):tab.append([y,n,*estimate(d)])
 def frame(src,filt):
  return [(int(f.split('_')[1]) if f.startswith(('shh','proxy'))else f,diff(q['v27b'],q[y]))for f,q in src.items()if filt(f)]
 T=read('standard'+suffix+'.csv');U=read('confirm'+('B'if suffix else '')+'.csv')
 d=frame(T,lambda k:True)
 pa=frame(U,lambda f:f.startswith('proxy'))
 pb=frame(U,lambda f:f.startswith('g'))
 add('standard',d);add('modeled',pa);add('unplanted',pb)
 if suffix:
  live=read('external.csv')
  both=frame(live,lambda f:True)
  for g in ['proxy4','proxy5']:add(g,frame(live,lambda f:f.startswith(g)))
  add('external',both);add('full',d+both);add('all_profiles',d+both+pa)
 return tab
if __name__=='__main__':
 tab=sum((run(x)for x in ['','B','C']),[])
 with open('paired_summary.csv','w')as f:
  w=csv.writer(f);w.writerow('arm panel n profiles quality cost risk delta se lo95 hi95 wins losses ties'.split());w.writerows(tab)
 for r in tab:print(*r)
