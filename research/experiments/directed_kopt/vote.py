from common import *
from collections import defaultdict
names=['dunlin','dunlin~','spoonbill','judge403035776']
def calc(r,key):
 ref=[float(r[m]['points'])for m in names if m in r and m!=key]
 avg=st.mean(ref)
 x=float(r[key]['points'])
 a=[x-y for y in ref]
 d=x-avg
 den=st.pstdev(ref)
 return [25*d,st.mean((z>1e-6)-(z< -1e-6)for z in a),25*max(-.028,min(.028,d)),d/(den+.015),25*(x-float(r['dunlin']['points'])),25*(x-float(r['dunlin~']['points']))]
def rank(tags,prefix,arms=()):
 by=defaultdict(lambda:defaultdict(list))
 for (tag,c),r in read(tags).items():
  for key in r:
   if key.startswith(prefix+':') or key in arms:by[key][r[key]['family']].append(calc(r,key))
 rows=[]
 for key,obs in by.items():
  groups=[list(map(st.mean,zip(*a)))for a in obs.values()]
  cols=list(zip(*groups))
  mu=[st.mean(v)for v in cols]
  md=mu[0];se=st.stdev(cols[0])/len(groups)**.5
  score=.45*md+.35*mu[1]+.2*mu[2]-.5*se
  rows.append((score,key,len(groups),md,se,st.mean(sorted(cols[0])[:-2]),*mu[1:]))
 print('score arm n paired se drop2 vote clipped scaled D D~')
 for top in sorted(rows,reverse=True):
  print('%+.3f %15s %d '%top[:3],*['%+.3f'%x for x in top[3:]])
if __name__=='__main__':rank(sys.argv[2:],sys.argv[1],['pathlk15','pathlk23','pathlk26','pathlk27','pathlk29','pathlk30','pathlk31','pathlk32','pathlk33','pathlk34','pathlk35','pathlk36','pathlk37','pathlk38'])
