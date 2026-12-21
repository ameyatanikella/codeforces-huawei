import csv,math,statistics as st,sys
from collections import defaultdict
def run(fn):
 r=list(csv.DictReader(open(fn)));a=defaultdict(dict)
 for x in r:
  assert int(x['valid'])==1 and not x['log']
  k=(x['family'],x['file'],x['seed']);assert x['arm'] not in a[k]
  a[k][x['arm']]=x
 arms=list(sorted(set(x['arm'] for x in r)))
 print(fn,len(r),arms,'max times',*[max(float(x['time'])for x in r if x['arm']==v)for v in arms])
 assert all(len(x)==len(arms)for x in a.values())
 def show(keys,label):
  if not keys:return
  t=[25*st.mean(float(a[k][v]['points'])for k in keys)for v in arms]
  print(label,len(keys),' '.join(f'{q:.4f}' for q in t))
  for rival in arms[:-1]:
   d=[];terms=[];z=defaultdict(list)
   for k in keys:
    x=a[k][arms[-1]];y=a[k][rival]
    h=float(x['points'])-float(y['points']);d.append(h)
    z[k[1].split('_')[1] if k[0].startswith('proxy') else k].append(h)
    assert x['B']==y['B']
    f=100*math.log(float(x['points'])/float(y['points']))
    c=100*(int(y['cost'])-int(x['cost']))/int(x['B']);e=.2*(float(y['E'])-float(x['E']))
    terms.append([f-c-e,c,e,f])
   w=sum(x>1e-8 for x in d);l=sum(x< -1e-8 for x in d);D=25*st.mean(d)
   g=len(z);S=(g/(g-1)*sum((sum(v)-len(v)*D/25)**2 for v in z.values()))**.5*25/len(d)
   print(f'   vs {rival}: {D:+.4f} SE {S:.4f} WLT {w} {l} {len(d)-w-l}  QG C R L',*(round(st.mean(t),4)for t in zip(*terms)))
 if any(k[0].startswith('proxy')for k in a):
  show([k for k in a if k[0].startswith('proxy')],'profile')
  show([k for k in a if k[0] in ['block','mix','risk','tight','ind']],'unplanted')
  show([k for k in a if k[0] in ['gain','hazard','budget','ties','roles']],'controlled')
  show([k for k in a if k[0].startswith('proxy') or k[0] in ['block','mix','risk','tight','ind']],'profile+unplanted')
 show(list(a),'all')
 for tag in sorted(set(k[0] for k in a if not k[0].startswith('proxy'))):
  b=[a[k]for k in a if k[0]==tag]
  print(tag,len(b),*[round(25*st.mean(float(z[arms[-1]]['points'])-float(z[v]['points'])for z in b),4)for v in arms[:-1]])
for f in sys.argv[1:]:run(f)
