from workshop import *
from both import csv
def check(t):
 a=[]
 for row in csv.DictReader(open(d/(t+'.csv'))):
  if row['name']!='tangent':continue
  assert float(row['points'])>0
  h=b/t/(row['case']+'_tangent')
  it,ac,n,won=map(int,next(y for y in h.with_suffix('.log').read_text().splitlines()if y.startswith('tangent ')).split()[1:])
  assert h.with_suffix('.samples').stat().st_size==896*won
  assert it>=n>=won>0
  a.append([it,ac,n,won])
 assert len(a)==25
 print(t,len(a),'all legal, it/ac/sampled/recorded',list(map(sum,zip(*a))),flush=True)
if __name__=='__main__':
 for tag,folder,j,k in [('tangentWest','gully',0,530427),('tangentEast','ascent',2,964488)]:
  trial(tag,folder,j,['tangent'],2.71,k)
  check(tag)
