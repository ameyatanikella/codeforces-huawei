"""Descriptive ceiling for selecting among saved official outcomes.
No data or generated headers from this script enter any solver."""
from decimal import Decimal as D,ROUND_HALF_UP
from collections import defaultdict
import csv
def report():
 rows=defaultdict(dict)
 for x in csv.DictReader(open('research/results/official_results.csv')):
  i=int(x['test']);a=rows[x['version']]
  if i in a:raise ValueError(x['version'])
  a[i]=D(x['points'])
 for minimum in [D('912.68'),D('912'),D(0)]:
  cases=set(range(1,26))
  archive=[q for q in rows.values()if set(q)==cases and sum(q.values())>minimum]
  top=[max(v[j]for v in archive)for j in sorted(cases)]
  total=sum(t.quantize(D('.001'),rounding=ROUND_HALF_UP)for t in top)
  print('above',minimum,len(archive),'complete rows, hypothetical total',total,'gap',D(915)-total)
if __name__=='__main__':report()
