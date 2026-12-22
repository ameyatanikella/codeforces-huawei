"""Retain every forecast. Report a separate sensitivity estimate without the two fixed-work outliers."""
from prospective import *
def screen():
 excluded={'lkmix_a','lkcarrier_a'}
 for file in (k/'forecasts').glob('*.json'):
  raw=json.load(file.open());arm=raw['arm']
  if not excluded.intersection(raw['panels']):continue
  p=k/(arm+'_clock_check.json')
  a=observe(arm,[t for t in raw['panels'] if t not in excluded])
  if not p.exists():
   assert arm not in dataset()
   with p.open('x')as fp:json.dump(dict(arm=arm,created=datetime.now(timezone.utc).isoformat(),original=digest(file),**a),fp,indent=1)
  b=json.load(p.open())
  assert b['original']==digest(file) and b['estimate']==a['estimate'] and b['source']==raw['source']
  print(arm,a['estimate'])
if __name__=='__main__':screen()
