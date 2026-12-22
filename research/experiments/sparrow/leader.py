"""The highest verified displayed total is the primary control.
Only compare solvers on runs where the named control participated."""
import os,csv
from decimal import Decimal
from pathlib import Path
d=Path(__file__).parent

def results():
 return sorted([(Decimal(z[2]),z[1],z[0])for z in (line.split()for line in (d/'runs.tsv').read_text().splitlines())],reverse=True)
def control(arms=None):
 if os.getenv('BASE'):return os.getenv('BASE')
 if arms is not None:
  arms=set(arms)
  for score,name,sid in results():
   if name+'_min' in arms:return name+'_min'
  if 'spinnaker' in arms:return 'spinnaker'
  return sorted(arms)[0]
 return results()[0][1]+'_min'
def by_panel(tags):
 if os.getenv('BASE'):return os.getenv('BASE')
 common=None
 for tag in tags:
  for f in tag.split(','):
   with (d/(f+'.csv')).open()as file:arms={r['name'] for r in csv.DictReader(file)}
   common=arms if common is None else common&arms
 return control(common) if common else 'spinnaker'
def values(sid):
 with (d/(sid+'.csv')).open()as f:
  rows=list(csv.DictReader(f))
 assert len(rows)==25 and {int(x['test']) for x in rows}==set(range(1,26))
 return [Decimal(x['points'])for x in sorted(rows,key=lambda x:int(x['test']))]
def triplet(sid,ref):
 dz=[a-b for a,b in zip(values(sid),values(ref))]
 return sum(x>0 for x in dz),sum(x<0 for x in dz),sum(x==0 for x in dz)
def recent():
 top,name,sid=results()[0]
 index=(d/'runs.tsv').read_text().splitlines()[-1].split()
 if index[0]==sid:top,name,sid=results()[1]
 diff=Decimal(index[2])-top
 w,l,t=triplet(index[0],sid)
 print(f'{index[1]} {index[2]} vs {name} {top:.3f} {diff:+.3f} win/loss/tie {w}/{l}/{t}')
if __name__=='__main__':recent()
