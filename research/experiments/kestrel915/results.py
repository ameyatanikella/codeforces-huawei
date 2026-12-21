from pathlib import Path
import csv,collections,statistics as st
d=Path(__file__).parent
scores=collections.defaultdict(list)
for v,i,ms,mb,points in list(csv.reader(open('research/results/official_results.csv')))[1:]:
 scores[v].append(float(points))
info={r[0]:r for r in csv.reader((d/'official.tsv').open(),delimiter='\t')}
entries=list(csv.reader((d/'runs.tsv').open(),delimiter='\t'))
print('entry solver official time_ms memory_KB W/L/T vs Kagu')
for i,name,_ in entries:
 if i not in info:
  print(i,name,'queued');continue
 _,n,v,ms,kb,_=info[i]
 assert n==name
 q=scores[n+'_g23']
 assert len(q)==25
 v0=scores['kagu_g23']
 w=sum(a>b+1e-7 for a,b in zip(q,v0));l=sum(a<b-1e-7 for a,b in zip(q,v0))
 print(i,n,v,ms,kb,'%d/%d/%d'%(w,l,25-w-l))
print('best-by-test historical total',round(sum(map(max,zip(*(q for q in scores.values()if len(q)==25)))),5))
