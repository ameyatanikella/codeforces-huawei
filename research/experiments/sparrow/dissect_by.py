from dissect import *
import json
def show():
 manifest={r['id']:r for r in json.load(open(b/'pampas/manifest.json'))['cases']}
 all={}
 for tag in [f'dissectBlock{i}'for i in range(3)]:
  for r in csv.DictReader(open(d/(tag+'.csv'))):
   c=r['case'];v=r['name']
   if v.startswith('dissect:'):all.setdefault(c,{})[int(v.split(':')[1])]=float(r['points'])
 names=sorted(all)
 assert all and min(map(len,all.values()))==max(map(len,all.values()))==32
 def avg(row,mask,x):
  return st.mean(v for k,v in row.items()if bool(k&mask)==x)
 out=[]
 for c in names:
  row=all[c]
  diff=[(avg(row,1<<i,0)-avg(row,1<<i,1))*25 for i in range(len(keys))]
  r=manifest[c]
  out.append([c,r['arcs']/r['n'],r['mean_span']/r['n'],*diff])
 for index,cond in enumerate([lambda a:a[1]<.3,lambda a:.3<=a[1]<2,lambda a:a[1]>=2,lambda a:True]):
  p=[r for r in out if cond(r)]
  print(['sparse','intermediate','dense','all'][index],len(p),*(k+'%+.3f'%st.mean(a[i+3]for a in p)for i,k in enumerate(keys)if i in (2,4,7,14,15)))
 with (d/'dissect_contrasts.csv').open('x')as f:
  w=csv.writer(f);w.writerow(['case','arcs per node','mean relative interval length']+keys);w.writerows(out)
if __name__=='__main__':show()
