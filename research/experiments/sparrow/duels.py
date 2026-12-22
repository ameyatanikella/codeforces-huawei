"""Direct matchups and case-clustered score differences.
Never count a win against an averaged order. Keep repeat identities."""
import csv,math,statistics as st,sys,json,hashlib
from pathlib import Path
from collections import defaultdict
d=Path(__file__).parent
b=Path('bin/sparrow')
def read(keys):
 batches={}
 for tag in keys:
  a=defaultdict(dict);bud={};runs=defaultdict(set)
  for r in csv.DictReader(open(d/(tag+'.csv'))):
   p,n=r['case'],r['name'].split('@')[0]
   assert n not in a[p]and float(r['points'])>0 and int(r['cost'])<=int(r['budget'])
   a[p][n]=r;bud.setdefault(p,r['budget'])
   assert r['budget']==bud[p]
   runs[n].add(p)
  assert a and all(len(q)==len(a)for q in runs.values()),(tag,'unpaired')
  for p in a:batches[tag,p]=a[p]
 return batches
def tally(x):
 return sum(t>1.e-9 for t in x),sum(t< -1.e-9 for t in x),sum(abs(t)<=1.e-9 for t in x)
def matchup(rows,n,ref,clusters=None):
 assert n.startswith('equal_')==ref.startswith('equal_'),(n,ref,'different work definitions')
 diff=[];v=[[],[]];pieces=[[],[],[]]
 for (tag,p),row in rows.items():
  x=row[n]
  comp=[row[ref],row[ref+':r']]
  a=float(x['points'])
  s=0.
  for i,q in enumerate(comp):
   c=float(q['points'])
   v[i].append(a-c);s+=.5*(a-c)
   # A log-mean scales each of the true additive log terms into a
   # contribution to the score difference, with no first-order error.
   factor=(a-c)/math.log1p((a-c)/c) if a!=c else c
   g=(int(q['cost'])-int(x['cost']))/int(x['budget'])*factor
   h=.002*(float(q['risk'])-float(x['risk']))*factor
   for r,j in zip(pieces,[g,h,a-c-g-h]):r.append(j)
  diff.append(s)
 points=25*st.mean(diff)
 groups=defaultdict(float)
 for k,t in zip(rows,diff):groups[clusters[k]if clusters else k]+=t-st.mean(diff)
 G=len(groups);N=len(diff)
 se=25/N*math.sqrt(G/(G-1)*sum(t*t for t in groups.values()))
 assert abs(points-sum(st.mean(x)*25 for x in pieces))<1.e-7
 a,b0=map(tally,v)
 return dict(N=N,sources=G,score=points,se=se,run1=a,run2=b0,vs1=25*st.mean(v[0]),vs2=25*st.mean(v[1]),
  swept=sum(min(x,y)>1.e-9 for x,y in zip(*v)),lost=sum(max(x,y)<-1.e-9 for x,y in zip(*v)),
  ties=sum(abs(x)<=1.e-9 and abs(y)<=1.e-9 for x,y in zip(*v)),legacy=tally(diff),
  bill=25*st.mean(pieces[0]),risk=25*st.mean(pieces[1]),quality=25*st.mean(pieces[2]),
  leaveout=min(25*(sum(diff)-t)/(len(diff)-1)for t in diff),median=25*st.median(diff))
def compact(t):
 show=lambda q:'/'.join(map(str,q))
 return ('%d %+6.3f %.3f | %8s %+6.3f | %8s %+6.3f | %3d %3d %3d | %+.3f %+.3f %+.3f | %+.3f'%
  (t['N'],t['score'],t['se'],show(t['run1']),t['vs1'],show(t['run2']),t['vs2'],t['swept'],t['lost'],t['ties'],t['bill'],t['risk'],t['quality'],t['leaveout']))
def report(keys,which=None):
 samples=read(keys);full=sorted(set.intersection(*(set(a)for a in samples.values())))
 names=which or [q for q in full if q not in ('dunlin_min','kagu_min','v36d','v38_original') and not q.endswith(':r')and not q.startswith('equal_')]
 if any(q.startswith('equal_')for q in full):
  print('Fixed-attempt arms are reported separately by step_map.py or bench.py report.')
 print(' '.join(keys))
 print('candidate     reference  N  pts   SE | W/L/T  pts 1 | W/L/T pts 2 | win2 lose2 tie2 | bill risk quality | drop-best')
 for n in names:
  for ref in ('dunlin_min','kagu_min'):
   print('%-15s %-7s'%(n,ref[:-4]),compact(matchup(samples,n,ref)))
def initial():
 report(['sunpathNew0','sunpathNew1'],['koel_min','bluejay_min'])
 report(['roseDiverse0','roseDiverse1'],['longspur_min'])
 report(['yokeCoast'],['koel_min','bluejay_min','longspur_min','yoke:3','yoke:129'])
if __name__=='__main__':
 if not sys.argv[1:]:initial()
 else:report(sys.argv[1:])
