from cftrial import read_panel,OUT,sha
import csv,sys,collections
tag=sys.argv[1]
d=collections.defaultdict(list)
for q in read_panel(tag)[1]:
 p=OUT/'runs'/tag/(q['file']+'_'+q['arm']+'.err')
 assert sha(p)==q['log_sha']
 for line in p.read_text().splitlines():
  if not line.startswith('PATCH '):continue
  x=list(map(int,line.split()[1:]))
  assert len(x)==9 and x[0]>=x[1]>=x[2]>=x[4] and x[3]>=x[4]>=max(x[5],x[6],x[8])
  d[q['arm']].append(x)
with open('../v37/'+tag+'_changes.csv','w',newline='')as f:
 w=csv.writer(f)
 w.writerow('arm attempts separated viable searched chosen far rotated changes large'.split())
 for a in sorted(d):
  v=[sum(t)for t in zip(*d[a])]
  w.writerow([a]+v)
  print(a,*v)
