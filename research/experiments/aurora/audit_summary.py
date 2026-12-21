"""Cross-check run identities and collect validity and worst-seed statistics."""
from pathlib import Path
from collections import defaultdict
from statistics import mean
import csv,sys,hashlib,json
p=Path(__file__).parent;d=Path('bin/stride')
seeds={12345,87643,236639,731509}
def rows(tag):
 out=defaultdict(list)
 raw=list(csv.DictReader((p/(tag+'.csv')).open()))
 command=(d/tag/'cmd.txt').read_text().splitlines()
 spec={k:h for k,h in (row.split()for row in command[1:])}
 suite,tl=command[0].split()[2:4]
 expected={x.stem for x in (d/suite).glob('*.in')}
 for v in raw:
  out[v['arm']].append(v)
 assert set(spec)==set(out)
 for arm,vals in out.items():
  cases=defaultdict(dict)
  for v in vals:
   assert int(v['seed'])not in cases[v['case']]
   cases[v['case']][int(v['seed'])]=float(v['points'])
  assert set(cases)==expected
  assert all(set(v)==seeds for v in cases.values())
  failed=sum(not(0<=int(v['cost'])<=int(v['budget']))for v in vals)
  clock='process CPU'if '-cpu'in command[0]else'wall'
  if tag in ('timedelay','clocktest','baseclock','corehalf','corethird','temposlow'):clock='simulated Windows clock'
  if tag in ('samework','fixedcpu'):clock='deterministic replay'
  if tag=='halfclock':clock='double-speed wall clock'
  yield [tag,suite,arm,clock,tl,len(cases),len(vals),failed,max(float(v['time'])for v in vals),round(max(int(v['cost'])/int(v['budget'])for v in vals),9),round(mean(mean(v.values())for v in cases.values()),8),round(mean(min(v.values())for v in cases.values()),8),spec[arm]]
if __name__=='__main__':
 manifest=[json.loads((p/f).read_text())for f in ['development.json','heldout.json','fresh.json','reserve.json','check.json','prospect.json','forkset.json','levelset.json','verifyset.json','tidalset.json','harborset.json','finals_draw.json']]
 for k in ('seed','sha'):assert len({r[k]for m in manifest for r in m['cases']})==650
 with (p/'audit.csv').open('w',newline='')as f:
  w=csv.writer(f)
  w.writerow('tag suite solver clock cutoff instances runs invalid max_wall_seconds max_cost_ratio mean_points mean_worst_seed_points binary_sha256'.split())
  a=[]
  for tag in sys.argv[1:]:a.extend(rows(tag))
  w.writerows(a)
  print('Total',sum(q[6]for q in a),'failed',sum(q[7]for q in a),'distinct inputs',sum(len(list((d/k).glob('*.in')))for k in set(q[1]for q in a)))
