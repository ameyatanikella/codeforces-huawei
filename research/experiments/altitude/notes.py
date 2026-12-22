from pathlib import Path
import re,csv,statistics as st
from collections import defaultdict
d=Path(__file__).parent
def include(name):
 return re.sub(r'\]\((?!https|\.\./)(.*?)\)',r'](../experiments/altitude/\1)',(d/name).read_text())
def table():
 s='''## Timed comparisons

Each number is a difference in points scaled to 25 cases, followed by the paired standard error. The v38 reference is the mean of two runs on each input. The right column compares each candidate directly with the source from the 912.951 run. All outputs were kept, including those from slower time periods.

| Panel | Code | Change vs original v38 | Change vs v39b |
|---|---|---:|---:|
'''
 for key,fn in [('Development','screen'),('Independent','contrast'),('First two','both'),('Third','last'),('All three','three')]:
  exp=(d/(fn+'.log')).read_text().splitlines()
  for arm in ['v36d','v39b','sundial','altitude','updraft','glide']:
   compare={}
   for x in exp:
    a=x.split()
    if a[0]==arm:compare[a[2]]=f'{float(a[6]):+.4f} ± {float(a[8]):.4f}'
   if not compare:continue
   s+=f'| [{key}](../experiments/altitude/{fn}.log) | {arm} | {compare["v38mean"]} | {compare.get("v39b","—")} |\n'
 return s
head='# Testing new starting orders after the 912.384 run\n\n'
obj=Path('research/results/analyses/altitude.md')
obj.write_text(head+include('decision.md')+'\n'+include('official.md')+'\n'+table()+'\n'+include('validation.md')+'\n'+include('screen.md')+include('reproduction.md'))
