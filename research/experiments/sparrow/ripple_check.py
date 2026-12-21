from pathlib import Path
from sys import argv
import csv
d=Path(__file__).parent
b=Path('bin/sparrow')
def audit(tag):
 rows=list(csv.DictReader((d/(tag+'.csv')).open()))
 assert all(float(r['points'])>0 for r in rows)
 checks=trials=live=skipped=0
 files=list((b/tag).glob('*_ripple.samples'))
 assert len(files)==25 and len(rows)==250,(len(files),len(rows))
 for f in files:
  ln=next(v for v in f.with_suffix('.log').read_text().splitlines()if v.startswith('ripple '))
  steps,count,compared,actual,hyp=map(int,ln.split()[1:])
  assert count*296==f.stat().st_size and steps>count>=compared>=actual>=0 and count-compared>=hyp
  checks+=compared;trials+=count;live+=actual;skipped+=hyp
 print(tag, len(rows),'legal,',trials,'sampled,',checks,'live matches,',live,'real and',skipped,'alternative closes')
if __name__=='__main__':
 for t in argv[1:]:audit(t)
