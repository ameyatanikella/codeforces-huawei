"""Relative progress and timing sanity for a single shell batch."""
import sys,re,csv
from pathlib import Path
from health import check
d=Path(__file__).parent
for n in sys.argv[1:]:
 lines=(d/('b'+n+'.sh')).read_text().splitlines()
 for cmd in lines:
  if 'bench.py ' not in cmd:continue
  part=cmd.split('bench.py ')[1].split()
  tag=part[0]
  if not (d/(tag+'.csv')).exists():continue
  check(tag)
