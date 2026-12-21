"""Matched 2x2 contrast, including an interaction and a repeatability
estimate. Average over the two independent runs of each solver first."""
from paired import *
from leader import by_panel
import csv
def contrast(tags):
 base=by_panel(tags)
 pooled=defaultdict(lambda:defaultdict(list))
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   if float(r['points'])<=0:continue
   name=r['name'].replace(':r','')
   pooled[t,r['case']][name].append(float(r['points']))
 arms=['ibis_min','ruff_min','vireo_min','auk_min']
 values=defaultdict(list);noise=[]
 for (t,k),r in pooled.items():
  if not all(len(r[a])>=2 for a in arms)or len(r[base])<1:continue
  a,b,c,e=[25*st.mean(r[h]) for h in arms];ctrl=25*st.mean(r[base])
  effects=[a-ctrl,b-ctrl,c-ctrl,e-ctrl,.5*(b+e-a-c),.5*(c+e-a-b),e-c-b+a]
  values[t,k[:3]].append(effects)
  noise+= [(25*(r[label][0]-r[label][1]))**2 for label in arms]
 print(len(values),'groups, comparator',base)
 if len(values)<4:return
 print('effect   change    SE   positive      separate panels')
 for j,n in enumerate(['ibis','ruff','vireo','auk','rank','schedule','joint']):
  points={g:st.mean(x[j]for x in v)for g,v in values.items()}
  q=list(points.values())
  panels=[st.mean(y for (t,h),y in points.items()if t==u)for u in tags]
  print('%-9s %+.4f %.4f    %d/%d'%(n,st.mean(q),st.stdev(q)/len(q)**.5,sum(y>1.e-7 for y in q),len(q)),*['%+.4f'%x for x in panels])
 print('RMS noise in one arm over 25 independent cases %.4f'%(st.mean(noise)/50)**.5)
if __name__=='__main__':contrast(sys.argv[1:])
