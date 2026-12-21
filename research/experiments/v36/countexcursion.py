from cftrial import read_panel,OUT,sha
import csv,sys,collections
tag=sys.argv[1]
d=collections.defaultdict(list)
for q in read_panel(tag)[1]:
 p=OUT/'runs'/tag/(q['file']+'_'+q['arm']+'.err')
 assert sha(p)==q['log_sha']
 for line in p.read_text().splitlines():
  if not line.startswith('PATH '):continue
  x=list(map(float,line.split()[1:]))
  assert len(x)==8 and x[0]>=x[1]>=x[5] and x[0]>=x[2] and x[3]>=x[4]
  d[q['arm']].append(x)
with open('../v37/'+tag+'_paths.csv','w',newline='')as f:
 w=csv.writer(f)
 w.writerow('arm total kept up all_changes kept_changes large total_gain kept_gain'.split())
 for a in sorted(d):
  v=[sum(t)for t in zip(*d[a])]
  w.writerow([a]+v)
  n,r,z,c,m,h,b,y=v
  if n and r:print(a,int(n),*['%.3f'%k for k in [r/n,z/n,c/n,m/r,h/r,b/n,y/r]])
