from compare import *
import itertools as it
from collections import defaultdict
def pressure(tag='time2ok'):
 a=read(tag);rows=[]
 for c,d in a.items():
  cols=['mr01','kagu','mr01:r','kagu:r','dunlin','pricing:0']
  if not all(k in d for k in cols+['mr01@6','kagu@6']):continue
  x=[float(d[t]['points']) for t in cols];y=st.mean(float(d[t+'@6']['points'])for t in cols[:2])
  ref=st.mean(x)
  b=[st.mean(max(t)for t in it.combinations(x,n))for n in [2,3,4,6]]
  m=fingerprint(c,d['kagu'])
  rows.append((m,c.split('/')[0],[25*(q-y)for q in [ref]+b],25*(max(x)-ref)))
 def show(name,rs):
  print('%-14s'%name,len(rs),*(f'{st.mean(q):+.3f}'for q in zip(*(r[2]for r in rs))),f'se {st.stdev(r[2][2]for r in rs)/len(rs)**.5:.3f}',sum(r[2][2]>0 for r in rs))
 print('Paired expected best-of 1 2 3 4 6 short trials minus one long. SE, wins at matched runtime (3 vs 1).')
 show('all',rows)
 for goal in dict.fromkeys(t[1]for t in rows):show(goal,[t for t in rows if t[1]==goal])
 for key in ['width','density','quality','bill','level','n']:
  a=sorted(rows,key=lambda t:t[0][key])
  for j in (0,1):show(key+str(j),a[j*50:(j+1)*50])
if __name__=='__main__':pressure()
