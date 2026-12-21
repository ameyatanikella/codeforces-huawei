import glob,math,csv,statistics as st,json,collections as co
from pathlib import Path
import sys,os
D=Path(os.environ['D'])
r=co.defaultdict(list);sets={}
for label in sys.argv[1:]:
 for x in csv.DictReader(open(label+'.csv')):
  if not x['file'].startswith('shh_') or not int(x['valid']):continue
  a=x['arm'];y=float(x['points']);name=x['file'];i=int(name.split('_')[1])
  f=D/label/(name+'_'+a+'.out')
  r[i].append((y,a,str(f),x))
g=json.load(open('../research_shadow/picks2.json'))
print('id n edges chain win v27b v36 max Δmax27 Δmax36 ΔG ΔC ΔR overlap lbonds VR')
z=[]
for i,h in sorted(r.items()):
 t=max(h)
 cfg=g[str(i)][0]
 def refs(prefix):
  return [u for u in h if u[1].split(':')[0] in prefix and u[1].find(':')<0]
 x=refs(['v27b'])
 y=refs(['vcurr','v0assembly','v36'])
 def arcs(q):
  p=list(map(int,open(q[2]).read().split()))
  return set(zip(p,p[1:]))
 def parts(q):
  d=t[0]-q[0]
  w=d/math.log1p(d/q[0]) if d else q[0]
  e=w*.002*(float(q[3]['E'])-float(t[3]['E']))
  c=w*(int(q[3]['cost'])-int(t[3]['cost']))/int(t[3]['B'])
  return d-c-e,c,e,len(arcs(t)-arcs(q))
 m=st.mean(o[0]for o in x);b=st.mean(o[0]for o in y)
 u=[st.mean(q)for q in zip(*(parts(a)for a in y))]
 n=len(arcs(t))+1
 l=sorted(h,reverse=True)[:12];ch=set.intersection(*map(arcs,l))
 v=[m,b,t[0],t[0]-m,t[0]-b,*u,n-1-len(ch),st.stdev(o[0]for o in x)]
 z.append(v)
 print(i,n,*[cfg.get(k,0)for k in ['edges','chain','win']],*['%.3f'%a for a in v[:8]],int(u[-1]),int(v[-2]),round(v[-1],3))
print('sum',*[round(sum(d),4)for d in zip(*z)])
