"""Compare each version and the original controls under matched budgets.
Use log changes to allocate the difference to bill, risk and quality,
then recover points via the logarithmic mean of the two scores."""
from leader import by_panel
from paired import *
def load(tags):
 obj=defaultdict(lambda:defaultdict(list))
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   if float(r['points'])<=0 or '@'in r['name']:continue
   cost=int(r['cost'])/int(r['budget']);risk=.002*float(r['risk']);v=float(r['points'])
   obj[t,r['case']][r['name'].removesuffix(':r')].append((v,-cost,-risk,math.log(v)+cost+risk))
 return obj
def compare_pair(u,v):
 total=[]
 for x in u:
  for y in v:
   df=x[0]-y[0];m=df/math.log1p(df/y[0]) if df else x[0]
   d=[25*df]+[25*m*(a-b)for a,b in zip(x[1:],y[1:])]
   assert abs(d[0]-sum(d[1:]))<1e-6
   total.append(d)
 return list(map(st.mean,zip(*total)))
def assess(tags,names,ref=None):
 table=load(tags);ref=ref or by_panel(tags)
 print('relative to',ref,'/ 25 cases')
 print('solver             n  mean     SE   +cases     bill    risk quality')
 for label in names:
  vals=defaultdict(list)
  for (t,c),g in table.items():
   if not label in g or ref not in g:continue
   vals[t,c[:3]].append(compare_pair(g[label],g[ref]))
  a=[list(map(st.mean,zip(*v)))for v in vals.values()]
  if len(a)<2:continue
  x,y,z,w=map(st.mean,zip(*a));u=[q[0]for q in a]
  print('%-16s %3d %+.4f %.4f  %3d/%3d %+.4f %+.4f %+.4f'%(label,len(a),x,st.stdev(u)/len(a)**.5,sum(v>1.e-7 for v in u),sum(v< -1.e-7 for v in u),y,z,w))
if __name__=='__main__':
 names=sys.argv[1].split(',')
 if names==['-']:names=['loon_min','dunlin_min','scoter_min','murre_min','redpoll_min','skua_min','plume_min','kite_min','ruff_min','falcon_min','spinnaker','v38_original','v36d']
 assess(sys.argv[2:],names)
