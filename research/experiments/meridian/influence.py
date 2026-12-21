from polarbench import *
from compare import fingerprint
def data(tag='polar23'):
 rows=read(tag)
 for p,c in record(tag):
  t=rows[p]
  if not all(q in t for q in ['kagu','dunlin','mr36','mr37']):continue
  controls=[fingerprint(p,t[q])for q in ['kagu','dunlin','mr36','mr37']]
  x={k:st.mean([q[k]for q in controls])for k in controls[0]}
  x['ratio']=x['width']/(1+x['density'])
  expected=.002*(x['q']+x['quality'])*x['n']
  x['rprice']=expected
  x['swing']=st.stdev([q['level']for q in controls])
  yield p,x,c
def simple(d):
 def avg(a):return '%+.3f(%.3f)'%(st.mean(a),st.stdev(a)/len(a)**.5)
 for j,label in enumerate(labels):
  a=[y[j][0]for _,x,y in d];v=[max(-1.2,min(1.2,z))for z in a]
  contrasts={}
  for name in d[0][1].keys():
   xx=[x[name]for _,x,_ in d]
   r=st.correlation(v,xx)
   contrasts[name]=r
  best=sorted(contrasts,key=lambda q:-abs(contrasts[q]))[:3]
  print('%11s'%label,avg(a),avg(v),*('%s%+.2f'%(nm,contrasts[nm])for nm in best))
def detail(d,axis):
 q=len(d)//3
 for name in d[0][1]:
  pts=sorted(d,key=lambda e:e[1][name])
  print('%9s'%name,*('%.2f(%+.3f)'%(st.mean(e[1][name]for e in part),st.mean(e[2][axis][0]for e in part))for part in (pts[:q],pts[q:-q],pts[-q:])))
if __name__=='__main__':
 d=list(data())
 if len(sys.argv)==1:simple(d)
 for label in sys.argv[1:]:detail(d,labels.index(label))
