from pathlib import Path
from collections import defaultdict
from statistics import mean,stdev
from compare_seeds import rows,seeds
import csv,sys
d=Path(__file__).parent
profiles={r['id']:r for r in csv.DictReader((d/'dev_profiles.csv').open())}
def group(f):
 v=profiles[f];n,m,w,s,r=[float(v[k])for k in ['N','M_per_N','width50','S50','R50']]
 if n<150:return 'small'
 if m>=3:return 'dense'
 if w<.1:return 'narrow'
 if m==0:return 'independent'
 return 'moderate'
def scope(tag):
 x=rows(tag)
 base={(f,i):(v+x['repeat'][f,i])/2 for (f,i),v in x['summit'].items() if (f,i)in x['repeat']}
 g=defaultdict(list)
 for f in profiles:g[group(f)].append(f)
 arms=sorted(set(x)-{'v36d','repeat','summit','v38'})
 print(tag,*arms)
 for k,fs in sorted(g.items()):
  common=[(f,i)for f in fs for i in seeds if (f,i)in base and all((f,i)in x[name]for name in arms)]
  if not common:continue
  def delta(name):
   d=[x[name][a]-base[a]for a in common]
   return '%+.3f(%.3f)'%(mean(d)*len(fs)/2,stdev(d)*len(fs)/2/len(d)**.5 if len(d)>1 else 0)
  print('%-13s'%k,len(fs),*(delta(name)for name in arms))
if __name__=='__main__':
 for tag in sys.argv[1:]:scope(tag)
