"""Wait until preceding panel has its complete durable scorecard before another timed test."""
import time,sys,json,csv
from pathlib import Path
tag=sys.argv[1]
base=Path('bin/v44_study')/tag
raw=Path('research/results/v44')/(tag+'.csv')
while not raw.exists():time.sleep(5)
meta=json.loads((base/'manifest.json').read_text())
total=len(meta['arms'])*len(meta['inputs'])
print('Waiting for',tag,total,'observations',flush=True)
while True:
 a=[r for r in csv.DictReader(raw.open()) if r.get('digest') and len(r['digest'])==64]
 if len(a)>=total:break
 time.sleep(4)
print('Preceding panel has',len(a),'records',flush=True)
