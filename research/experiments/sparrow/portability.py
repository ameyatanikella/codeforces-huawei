"""Test broad, predeclared weighting choices on complete method matrices.
This analysis uses aggregate judge totals for comparison. No parameters
are read by a solver and there are no individual judge-case predictions.
"""
from collections import defaultdict
from pathlib import Path
import csv,math,statistics as st,sys
from panel import feature
root=Path(__file__).parent
b=Path('bin/sparrow')
actual={'spinnaker':913.059}
for line in (root/'runs.tsv').read_text().splitlines():
 _,nm,sc,*_=line.split('\t');actual[nm]=float(sc)
def panel(which):
 folder,tag=which.split(':')
 z=defaultdict(lambda:defaultdict(list))
 for r in csv.DictReader((root/(tag+'.csv')).open()):
  k=r['name'].replace(':r','').removesuffix('_min')
  if k in actual and float(r['points'])>0:z[r['case']][k].append(float(r['points']))
 for c,row in z.items():
  if 'spinnaker'not in row:continue
  n,d,w,locked=feature(b/folder/(c+'.in'))
  v={k:st.mean(a)for k,a in row.items()}
  yield (folder,c[:3]),v,n,d,w,locked
def assess(data,arms,title):
 sub=[v for v in data if all(k in v[1]for k in arms)]
 labels=['equally','normalized','bounded','rank','mobile','restricted','light DAG','heavy DAG','large','smaller','high score','mid score','low score']
 out=defaultdict(lambda:defaultdict(lambda:defaultdict(list)))
 for group,row,n,d,w,l in sub:
  all0=[row[k]for k in arms]
  mid=st.median(all0)
  if max(all0)-min(all0)<1.e-5:continue
  sd=max(.009,st.stdev(all0))
  for name in arms:
   y=row[name]-mid
   h=y/sd
   place=st.mean([float(row[name]>x)+.5*(row[name]==x)for x in all0])
   scores=[y,h,max(-.65,min(.65,h)),place,y if w>=.55 else None,y if w<.55 else None,y if d<1 else None,y if d>=1 else None,y if n>=400 else None,y if n<400 else None,y if mid>=41 else None,y if 30<=mid<41 else None,y if mid<30 else None]
   for kind,score in zip(labels,scores):
    if score is not None:out[kind][group][name].append(score)
 print(title,len(arms),len(sub),*arms)
 print('comparison   profiles  corr   agreement %   early   later')
 def concordance(a,p):
  v=[(actual[i]-actual[j])*(p[i]-p[j])>0 for k,i in enumerate(a)for j in a[:k]]
  return 100*st.mean(v) if v else -1
 for kind in labels:
  t=out[kind]
  if len(t)<4:continue
  score={i:st.mean(st.mean(r[i])for r in t.values())for i in arms}
  half=len(arms)//2
  print('%-13s %2d %+.3f       %4.1f     %4.1f    %4.1f'%(kind,len(t),st.correlation([actual[i]for i in arms],[score[i]for i in arms]),concordance(arms,score),concordance(arms[:half],score),concordance(arms[half:],score)))
if __name__=='__main__':
 args=sys.argv[1:]or['alpine:studyAlpine','indigo:studyIndigo']
 samples=[list(panel(q))for q in args]
 data=sum(samples,[])
 arms=[nm for nm in actual if all(nm in row for k,row,*_ in data)]
 assess(data,arms,'all')
 for name,r in zip(args,samples):assess(r,arms,name)
