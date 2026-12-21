from pathlib import Path
import csv,sys,collections as co,statistics as st,math
def paired(path,ref='v27b'):
 cases=co.defaultdict(dict)
 for r in csv.DictReader(open(path+'.csv')):cases[r['file']][r['arm']]=r
 q=max(map(len,cases.values()))
 arm=next(iter(v for v in cases.values()if len(v)==q))
 columns=[k for k,v in cases.items()if len(v)==q]
 print(path,ref,len(columns),'delta SE Q C E WLT min panel, max panel')
 for a in sorted(arm):
  group=co.defaultdict(list);panel=co.defaultdict(list);rows=[]
  for k in columns:
   f=cases[k];b=f[ref];y=f[a]
   p=float(b['points']);z=float(y['points']);d=z-p
   cash=d/math.log1p(d/p) if d and p*z>0 else p
   cost=cash*(int(b['cost'])-int(y['cost']))/float(b['B'])
   risk=cash*.002*(float(b['E'])-float(y['E']))
   rows.append([d,d-cost-risk,cost,risk])
   panel[k.split('_')[0]].append(d)
   group[k.split('_')[1] if '_N' in k else k].append(d)
  v=[st.mean(z)*25 for z in panel.values()]
  g=[st.mean(z)*25 for z in group.values()]
  s=[25*st.mean(z)for z in zip(*rows)]
  print(a,*[round(z,4)for z in [s[0],st.stdev(g)/len(g)**.5,*s[1:]]],'/'.join(str(sum((d[0]>0)-(d[0]<0)==r for d in rows)) for r in (1,-1,0)),*[round(f(v),4) for f in (min,max)])
if __name__=='__main__':paired(*sys.argv[1:])
