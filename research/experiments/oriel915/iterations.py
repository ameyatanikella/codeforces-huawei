import sys,csv,statistics as st,collections
from bench import B,D
rows=collections.defaultdict(list)
for tag in sys.argv[1].split(','):
 for r in csv.DictReader((D/(tag+'.csv')).open()):
  p=B/tag/(r['case'].replace('/','-')+'_'+r['arm']+'.out.log')
  if not p.exists():continue
  words=p.read_text().strip().split()
  if len(words)!=7 or words[0]!='a':continue
  a,t,k,prior=map(float,words[1:5])
  gain=25*float(r['score'])*(1.-__import__('math').exp(prior-float(words[6])))
  rows[r['arm']].append([t*1e-6,k*1e-3,gain])
print('arm             runs  million  kAcc  endgame')
for arm,rr in sorted(rows.items()):
 print('%-24s %3d'% (arm,len(rr)),*['%.3f'%st.mean(x)for x in zip(*rr)])
