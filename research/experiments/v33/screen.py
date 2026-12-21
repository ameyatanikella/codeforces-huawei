import math,statistics as st,collections,csv,sys
def analyze(fn):
 d=collections.defaultdict(dict)
 for z in csv.DictReader(open(fn)):
  assert z['valid']=='1'
  k=z['family'],z['file'],z['seed']
  assert z['arm']not in d[k]
  d[k][z['arm']]=z
 for a in sorted(set.intersection(*(set(q)for q in d.values()))-{'v20','v27b'}):
  vec=[];model=[];parts=[];bb=[]
  for k,p in d.items():
   x=p[a];y=p['v27b']
   u=float(x['points']);v=float(y['points']);diff=u-v
   vec.append(diff)
   if k[0].startswith('proxy') or k[0].startswith('bench'):model.append(diff)
   if 'v20'in p:bb.append(u-float(p['v20']['points']))
   w=diff/math.log1p(diff/v)if diff else v
   c=(int(y['cost'])-int(x['cost']))/float(x['B'])*w;e=.002*(float(y['E'])-float(x['E']))*w
   parts.append([diff-c-e,c,e])
  N=len(vec)
  print(fn[:-4],a.replace('lab:',''),N,*[round(t,3) for t in [st.mean(bb)*25 if bb else 0,st.mean(vec)*25,st.stdev(vec)*25/N**.5,25*st.mean(model)if model else 0]],sum(k>0 for k in vec),sum(k<0 for k in vec),*[round(25*st.mean(q),3)for q in zip(*parts)],flush=True)
if __name__=='__main__':
 for fn in sys.argv[1:]:analyze(fn)
