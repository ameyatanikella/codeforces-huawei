"""Display calculation validated against the stored submission receipts.
Preserve every original ten-place score when storing or comparing tests.
"""
import struct
from decimal import Decimal as R, ROUND_HALF_UP
def shown(x):
 y=struct.unpack('<f',struct.pack('<f',float(x)))[0]
 return R.from_float(y).quantize(R('.001'),rounding=ROUND_HALF_UP)
if __name__=='__main__':
 from officialcomp import cases
 from panel import D
 import csv
 for file in (D.parent/'sparrow'/'runs.tsv', D/'official.tsv'):
  old=0;n=0
  for row in csv.reader(file.open(),delimiter='\t'):
   q=cases.get(row[1],{})
   if len(q)!=25:continue
   n+=1
   assert sum(shown(x)for x in q.values())==R(row[2]),row[1]
   old+=sum(x.quantize(R('.001'),rounding=ROUND_HALF_UP)for x in q.values())!=R(row[2])
  print(file, n,'checked. Differences with direct decimal',old)
