"""Complementary immediate neighborhoods in a shared implementation.
Observations are always paired on case. Controls use the original Kagu
rather than an instrumented copy."""
from release_pairs import *
b=Path('bin/sparrow')
def summarize(tags):
 table=defaultdict(dict);tested=0
 for tag in tags:
  for row in csv.DictReader((d/(tag+'.csv')).open()):
   c=row['case'];k=row['name'];s=float(row['points'])
   assert s>0,(tag,c,k)
   if not k.startswith('census:'):continue
   line=next(l for l in (b/tag/(c+'_'+k+'.log')).read_text().splitlines()if l.startswith('census '))
   n,saved,extra,fallback,audits=map(int,line.split()[1:])
   mode=int(k.split(':')[1])
   assert 0<=saved<=n*24 and 0<=extra<=n*16 and 0<=fallback<=saved+extra
   if mode&32768:assert audits==saved+extra
   else:assert audits==0
   if not mode&1:assert extra==0
   if not mode&4:assert fallback==0
   tested+=audits
   table[tag,c][mode&32767]=[25*s,n,saved,extra,fallback]
 ranks=sorted(set.intersection(*(set(row)for row in table.values())))
 assert all(len(row)==len(ranks)for row in table.values())
 print(len(table),'cases',len(ranks),'arms',tested,'audited move options')
 if 'censusCheck'in tags:assert tested>0
 def render(x,y):
  if x not in ranks or y not in ranks:return
  active=[v for v in table.values()if v[x][1]>0 or v[y][1]>0]
  values=[v[x][0]-v[y][0]for v in table.values()]
  a=[v[x][0]-v[y][0]for v in active]
  print('%4d / %4d %+.4f %.4f %3d/%3d %3d %+.4f'%(x,y,st.mean(values),st.stdev(values)/len(values)**.5,
       sum(v>1.e-7 for v in values),sum(v< -1.e-7 for v in values),len(a),st.mean(a) if a else 0))
 print('contrast     mean    SE    wins/losses  n active diff')
 for x,y in [(1,0),(5,4),(4,0),(37,5),(293,37),(1029,5),(3,1),(7,5),(513,512),(1024,0),(1028,4),(65,1),(69,5),(261,5),(129,1),(13,5),(8,0),(9,1),(21,5),(39,37),(1061,37)]:render(x,y)
 print('mode  queries   saved    cross new fraction outside')
 for m in (0,1,4,5,37,293,1029):
  if m not in ranks:continue
  t=list(map(sum,zip(*(v[m]for v in table.values()))))
  _,n,saved,extra,fall=t
  print('%4d %8d %8d %8d %.4f %.4f'%(m,n,saved,extra,extra/max(saved+extra,1),fall/max(saved+extra,1)))
 assess(tags,['kagu_min','dunlin_min','spinnaker','v38_original','v36d','waxwing_min','tinamou_min','auklet_min','census:0'])
if __name__=='__main__':summarize(sys.argv[1:])
