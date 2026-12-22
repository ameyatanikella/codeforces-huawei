"""Preregistered forward comparison. Analyze every solver on common cases.
The independent unit is the input generator family. Compute aggregate
rankings and a second pair ordering after dropping the least competitive
quarter of official scores. No fitted weights are used for any metric.
"""
from transfer import *
from balanced_clock import test
from itertools import combinations
def asfloat(r):return float(r['points'])
def truth():
 actual=judged()
 rows=list(csv.DictReader(open(root/'research/results/official_results.csv')))
 d=list(csv.DictReader((f/'comparison.csv').open()))
 ref=sum((float(x['dunlin'])+float(x['dunlin00a']))*.5 for x in d)
 kg=[sum(asfloat(r)for r in rows if r['version']==v)for v in ('kagu_g23','kagu_repeat402987961_g23')]
 assert all(910<x<920 for x in kg)
 actual['kaguc']=st.mean(kg)-ref
 return actual
def same(groups):
 d=read(groups);actual=truth()
 methods=sorted(set.intersection(*[set(r)for r in d.values()]))
 methods=[t for t in methods if '~'not in t and t not in ('v38','v36d')]
 channels=defaultdict(list)
 for (_,c),r in d.items():
  scores={t:st.mean([asfloat(r[v])for v in [t,t+'~']if v in r])for t in methods}
  mid=st.mean(scores.values());sd=st.pstdev(scores.values())
  for t,v in scores.items():
   s=[(v>x+1e-6)-(v<x-1e-6)for x in scores.values()]
   bill=st.mean(float(r[z]['cost'])/float(r[z]['budget'])for z in (t,t+'~')if z in r)
   channels[t].append((25*(v-mid),st.mean(s),(v-mid)/(.012+sd),-bill))
 summary={}
 for t in channels:
  p,q,z,w=map(list,zip(*channels[t]))
  k=max(1,len(p)//10)
  summary[t]=[st.mean(p),st.mean(q),st.mean(z),st.mean(sorted(p)[k:-k]),st.mean(w)]
 print('cases',len(d),'model, n/a if not evaluated. CF delta D, mean-centered, vote, standardized, trimmed')
 for t in sorted(summary,key=lambda t:-summary[t][2]):
  print('%18s %+.3f'%(t,actual.get(t,float('nan'))),*['%+.3f'%z for z in summary[t][:-1]])
 for name,items in [('all',[t for t in methods if t in actual]),('upper 75%',sorted([t for t in methods if t in actual],key=lambda t:-actual[t])[:round(len([t for t in methods if t in actual])*.75)])]:
  y=[actual[t]for t in items];x=[summary[t]for t in items]
  def sign(v):return int(v>0)-int(v<0)
  def pw(x,y):
   return st.mean((1+sign(x[i]-x[j])*sign(y[i]-y[j]))*.5 for i,j in combinations(range(len(x)),2))
  print('group',name,len(y),'Pearson correlation and fraction of pairwise comparisons correctly ordered')
  for j,v in enumerate(zip(*x)):
   if st.pstdev(v)>0:print(['mean','vote','scaled','trim','cost'][j],round(st.correlation(v,y),3),round(pw(v,y),3))
def kagu():
 p=root/'versions/compact/kagu.cpp'
 assert digest(p)=='b5b8dd6ebadc881de845b45e4d28f681284ddee76bacaa6d670eee30fd040715'
 write('kaguc',p.read_text());cc('kaguc')
def run(i):
 if not(g/'kaguc').exists():kagu()
 methods=['dunlin04','dunlin05','spoonbill~','kaguc','kaguc~','judge403035776','judge403035776~']
 methods+=['pathlk%02d'%n for n in (1,4,7,12,15,17,20,23,26,27,31,32,33,34,35,36,37,38)]
 methods+=[f'pathlk{m}'for m in range(39,45)if (g/f'pathlk{m}').exists()]
 tag='lkmatched_'+str(i)
 if not(f/(tag+'.csv')).exists():test(tag,'balance'+str(i),0,methods,3.6,359162+101*i)
 return tag
if __name__=='__main__':
 if sys.argv[1:]:same(sys.argv[1:])
 else:
  import subprocess as sp
  if not(j/'invoicecheck.log').exists():
   with (j/'invoicecheck.log').open('x')as out:
    result=sp.run([sys.executable,'-u',k/'incidence.py'],stdout=out,stderr=sp.STDOUT)
    print('invoice verification',result.returncode,flush=True)
  if not(j/'market_size.log').exists():
   with (j/'market_size.log').open('x')as out:
    result=sp.run([sys.executable,'-u',k/'marketrelease.py'],stdout=out,stderr=sp.STDOUT)
    print('market size',result.returncode,flush=True)
  if not(j/'replicacheck.log').exists():
   with (j/'replicacheck.log').open('x')as out:
    result=sp.run([sys.executable,'-u',k/'replica.py','proof'],stdout=out,stderr=sp.STDOUT)
    print('replica verification',result.returncode,flush=True)
  tags=[]
  from balanced_clock import pace
  if not(j/'afterBelief.pace').exists():pace('afterBelief')
  for i in [21,22]:
   tags.append(run(i))
   same(tags)
