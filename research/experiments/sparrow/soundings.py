"""Compare movement of *controls* across broad sets, before ranking an
experimental program. No case matching, no per-test parameters."""
from pathlib import Path
from collections import defaultdict
import csv,statistics as st,math,sys
d=Path(__file__).parent
def judge():
 refs=['dunlin_g23','kagu_g23','kagu_repeat402987961_g23','v38_original_g23','v38_original_g23_r2','v36d_g23']
 t=defaultdict(dict)
 for v in csv.DictReader(open('research/results/official_results.csv')):
  if v['version']not in refs:continue
  i=int(v['test']);g=t[v['version']]
  assert i not in g
  g[i]=float(v['points'])
 assert all(set(t[k])==set(range(1,26))for k in refs)
 return [tuple(t[k][i]for k in refs)for i in range(1,26)]
def gather(*tags):
 a=defaultdict(dict)
 for tag in tags:
  for row in csv.DictReader(open(d/(tag+'.csv'))):
   k=row['name']
   a[tag,row['case']][k]=float(row['points'])
 keys='dunlin_min kagu_min kagu_min:r v38_original v38_original:r v36d'.split()
 rows=[tuple(x[k]for k in keys) for x in a.values()if all(k in x for k in keys)]
 assert len(rows)==len(a) and min(map(min,rows))>0
 return rows
def feat(xs):
 for d,k,h,a,b,z in xs:
  c=(d+k+h)/3;p=(a+b)/2
  yield [c,25*(c-p),25*(c-z),25*(d-(k+h)*.5),5*abs(k-h),5*abs(a-b),st.stdev([d,k,h])*5]
def describe(name,x):
 f=list(feat(x));n=len(f)
 print(f'{name:16} {n:3d}',*('%+.3f'%st.mean(v) for v in zip(*f)),*('%.3f'%st.stdev(v)for v in list(zip(*f))[:3]),'%d%%'%round(100*sum(z[-1]<.01 for z in f)/n))
def summary():
 print('source             n   mean   v38    v36d   D-K    Kabs  38abs noise  sdPt sd38 sd36 stable')
 describe('Preliminary',judge())
 for name,tags in [
  ('Sunpath','sunpathNew0 sunpathNew1'),('Rose','roseDiverse0 roseDiverse1'),
  ('large pooled','sunpathNew0 sunpathNew1 roseDiverse0 roseDiverse1 compass25Large leewayFlow leewayMore0 cutlinePost polarFlow dissectBlock0 dissectBlock1 dissectBlock2'),
  ('mixed','crossbarFirst'),('short open','firelight0 firelight3'),('short mixed','firelight1 firelight2'),
  ('twice time','roomTwice')]:
  try:describe(name,gather(*tags.split()))
  except AssertionError:print(name,'missing controls')
 for t in sys.argv[1:]:describe(t,gather(t))
if __name__=='__main__':summary()
