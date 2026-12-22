"""Leave-one-out agreement. Scores never select witness routes."""
from common import *
from collections import Counter
def paired(x,y):
 if len(set(x))<2 or len(set(y))<2:return 0.
 return st.correlation(x,y)
def analyze(tag):
 rows=[]
 for (_,c),r in read([tag]).items():
  keep=[t for t,a in r.items()if not t.startswith(('v38','v36'))]
  if len(keep)<5:continue
  vals=[float(r[t]['points'])for t in keep]
  if max(vals)-min(vals)<1e-5:continue
  points=[25*(x-st.mean(vals))for x in vals]
  paths=[list(map(int,(g/tag/(c+'_'+t+'.out')).read_text().split()))for t in keep]
  n=len(paths[0]);m=len(paths)
  def all_edges(v):return list(zip([0]+v,v+[0]))
  arcs=Counter(y for p in paths for y in all_edges(p))
  pos=[0]*(n+1);order=[]
  for p in paths:
   w=[0]*(n+1)
   for a,u in enumerate(p):
    pos[u]+=a;w[u]=a
   order.append(w)
  agree=[sum(arcs[y]-1 for y in all_edges(v))/(m-1)/(n+1) for v in paths]
  close=[-sum(abs(pos[u]-i*m)for i,u in enumerate(v))/(m-1)/n for v in paths]
  strong=[sum(arcs[y]-1>.7*(m-1)for y in all_edges(v))for v in paths]
  novel=[-sum(arcs[y]==1 for y in all_edges(v))for v in paths]
  val=[]
  for metric in (agree,close,novel,strong):
   top=sorted(range(m),key=lambda i:-metric[i])
   val.extend([paired(points,metric),st.mean(points[i]for i in top[:max(2,m//4)])])
  rows.append([st.mean(agree),-st.mean(close),max(points),*val])
 return rows
if __name__=='__main__':
 print('set N agreement distance best. Then correlation and avg score of top quartile selected by edge agreement, position agreement, fewest novel edges and strongest consensus')
 total=[]
 for tag in sys.argv[1:]:
  row=analyze(tag);total+=row
  print(tag,len(row),*[round(st.mean(x),3)for x in zip(*row)])
 print('overall',len(total),*[round(st.mean(x),3)for x in zip(*total)])
