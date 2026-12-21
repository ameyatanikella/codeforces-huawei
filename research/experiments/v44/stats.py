"""Paired effects, sampling whole modeled profiles with replacement."""
from panel import *
import math
def summarize(tag):
 r=collections.defaultdict(dict)
 for row in csv.DictReader((d/(tag+'.csv')).open()):r[row['name']][row['arm']]=row
 cfg=json.loads((b/tag/'manifest.json').read_text())
 arms=cfg['arms'];pairs=[v for v in r.values() if len(v)==len(arms)]
 print(tag,len(pairs),'input pairs. Per 25 estimates with 95% profile intervals')
 if not pairs:return
 info={}
 for i,a in enumerate(arms):
  if a in ('v38_original','repeat'):continue
  v=[];t=collections.defaultdict(list);work=[];cpu=[]
  for pair in pairs:
   q=pair[a];score=float(q['score']);base=sum(float(pair[k]['score']) for k in ('v38_original','repeat'))/2
   v.append(score-base);t[q['profile']].append(score-base)
   if int(q.get('chains')or 0)>0 and int(pair.get('counter',{}).get('chains')or 0)>0:work.append(int(q['chains'])/int(pair['counter']['chains']))
   cpu.append(float(q['cpu'])/max(.0005,float(pair['v38_original']['cpu'])))
  samples=[st.mean(w)for w in t.values()];rng=random.Random(441750)
  draws=sorted(25*sum(rng.choices(samples,k=len(samples)))/len(samples) for _ in range(3999))
  m=25*st.mean(v)
  print(i,a.split(':')[0],f'{m:+.4f} [{draws[99]:+.4f},{draws[-100]:+.4f}]',sum(x>1.e-8 for x in v),sum(x< -1.e-8 for x in v),'median CPU ratio',round(st.median(cpu),3),'chain ratio',round(st.mean(work),3) if work else '-')
if __name__=='__main__':
 for tag in sys.argv[1:]:summarize(tag)
