from pathlib import Path
import csv,sys
p=Path(__file__).parent
scores={}
for r in csv.DictReader(Path('research/results/official_results.csv').open()):
 scores.setdefault(r['version'],{})[int(r['test'])]=float(r['points'])
keys=['tempo_g23','gemini402751221_g23','cove_g23']
for q in sorted(p.glob('[0-9]*.csv')):
 keys.append(next(csv.DictReader(q.open()))['version'])
with (p/'official_comparison.csv').open('w',newline='')as f:
 w=csv.writer(f)
 w.writerow(['test','tempo']+[v+'_minus_tempo' for v in keys[1:]])
 for i in range(1,26):
  ref=scores['tempo_g23'][i]
  w.writerow([i,ref,*[round(scores[v][i]-ref,10)for v in keys[1:]]])
print('Selected case deltas')
for z in csv.reader((p/'official_comparison.csv').open()):
 if z[0]in ('test','22','25','18','23','24','14'):print(*z)
