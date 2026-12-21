"""A separate downside check, alongside the unchanged mean-score test."""
from qualify import run
from newfour import seeds
from pathlib import Path
import csv
d=Path(__file__).parent
a=list(csv.DictReader((d/'heldout.csv').open()))
panel=[r for r in a if r['arm']=='ketch']
assert {r['control']for r in panel}=={'eddy','tempo','spinnaker'}
assert all(float(r['worst_delta25'])>0 for r in panel)
assert sum(float(r[str(k)])>0 for k in seeds for r in panel if r['control']=='eddy')>=3
run('ketch')
