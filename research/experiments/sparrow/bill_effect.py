"""Decompose the paired treatment effects exactly on the point scale.
Report lower cost, lower risk and quality changes separately.
This program uses no Codeforces test observations."""
from lat_effect import *
from gradient import names
from release_pairs import compare_pair
def gather(tags):
 rows=[]
 for tag in tags:
  by=defaultdict(dict)
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   a=r['name'];c=r['case']
   if not a.startswith('gradient:'):continue
   f=(b/tag/(c+'_'+a+'.log')).read_text()
   m=int(next(l.split()[1]for l in f.splitlines()if l.startswith('mask ')))
   p=float(r['points']);bill=-int(r['cost'])/int(r['budget']);risk=-.002*float(r['risk'])
   by[c][int(a.split(':')[1])]=m,(p,bill,risk,math.log(p)-bill-risk)
  for c,v in by.items():
   assert len(v)==32
   for j in range(0,32,2):
    m,x=v[j];k,y=v[j+1];assert m^k==0xffffffff
    r=compare_pair([x],[y])
    rows.append(((tag,c[:3]),[1 if m>>q&1 else -1 for q in range(32)],*r))
 return rows
def check(tags):
 rows=gather(tags)
 fit0=[fit(rows,j)for j in range(2,6)]
 print(len(rows),'pairs',len(set(q[0]for q in rows)),'groups')
 print('variable         bill    SE  risk   SE  quality  SE   score   SE')
 for j in sorted(range(32),key=lambda j:-abs(fit0[1][j][0]/fit0[1][j][1])):
  print('%-15s'%names[j],*['%+.3f %.3f'%fit0[i][j]for i in [1,2,3,0]])
if __name__=='__main__':check(sys.argv[1:]or ['gradient'+x for x in 'CLBXIH'])
