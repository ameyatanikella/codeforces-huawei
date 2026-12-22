"""Decompose a route margin into gain, invoice, and risk by broad input family."""
from common import *
from collections import defaultdict
controls=('dunlin','dunlin~','spoonbill','judge403035776')
def avg(a):return [st.mean(x)for x in zip(*a)]
def priced(r):
 p=float(r['points'])
 bill=float(r['cost'])/float(r['budget'])
 risk=.002*float(r['risk'])
 return p,math.log(p)+bill+risk,-bill,-risk

def effects(tags,candidates):
 rows=read(tags);m=defaultdict(lambda:defaultdict(list))
 meta={}
 for tag in tags:
  x=json.load((g/tag/'info.json').open())
  meta[tag]={r['id']:r for r in json.load((g/x['group']/'manifest.json').open())['cases']}
 for (tag,c),s in rows.items():
  ctl=[priced(s[t]) for t in controls]
  x=meta[tag][c]
  for arm in candidates:
   if arm not in s:continue
   p=priced(s[arm])
   d=[]
   for y in ctl:
    delta=25*(p[0]-y[0])
    mult=25*y[0] if abs(delta)<1.e-8 else delta/math.log(p[0]/y[0])
    terms=[mult*(a-b)for a,b in zip(p[1:],y[1:])]
    assert abs(sum(terms)-delta)<1.e-7
    d.append([delta,*terms,(delta>1.e-6)-(delta< -1.e-6)])
   n=x['n']
   group='small'if n<270 else 'large' if n>415 else 'middle'
   a=x['arcs']/n
   mobility='sparse' if a<1 else 'mid'if a<3 else 'dense'
   for u in ['all',group,mobility]:m[(arm,u)][x['family']].append(avg(d))
 print('solver cohort families mean se gain invoice risk W-L')
 for (arm,u),v in sorted(m.items()):
  q=[avg(a)for a in v.values()]
  md=avg(q)
  se=st.stdev(a[0]for a in q)/len(q)**.5 if len(q)>1 else 0
  print('%11s %7s %3d %+.3f %.3f %+.3f %+.3f %+.3f %+.3f'%(arm,u,len(q),md[0],se,*md[1:]))
if __name__=='__main__':effects(sys.argv[2:],sys.argv[1].split(','))
