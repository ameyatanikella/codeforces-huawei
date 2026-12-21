from cftrial import read_panel,OUT,sha
import csv,sys,collections
tag=sys.argv[1]
d=collections.defaultdict(list)
for q in read_panel(tag)[1]:
 p=OUT/'runs'/tag/(q['file']+'_'+q['arm']+'.err')
 assert sha(p)==q['log_sha']
 for line in p.read_text().splitlines():
  if not line.startswith('CREDIT '):continue
  x=list(map(float,line.split()[1:]))
  assert len(x)==6 and x[4]>=x[1]>=x[2]>=x[3]>=0
  d[q['arm']].append(x)
with open('../v37/'+tag+'_visits.csv','w',newline='')as f:
 w=csv.writer(f)
 w.writerow('arm runs supported chosen other inspected time'.split())
 for a in sorted(d):
  v=[sum(t)for t in zip(*d[a])]
  w.writerow([a,*v]);print(a,round(v[0]),round(v[1]/max(1,v[4]),4),round(v[3]/max(1,v[2]),4),round(v[-1]/len(d[a]),4))
