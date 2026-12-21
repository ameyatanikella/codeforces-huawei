from pathlib import Path
import csv,statistics as st
from collections import defaultdict
d=defaultdict(dict)
for r in csv.DictReader(open('holdout.csv')):
 d[r['suite'],r['file'],r['seed']][r['solver']]=float(r['points'])
for fam in ['hard','fp','ALL']:
 for seed in ['311','379','ALL']:
  a=[row for (s,n,k),row in d.items() if (fam=='ALL' or s==fam) and (seed=='ALL' or seed==k)]
  print(fam,seed,len(a),*[round(100*(sum(r[lab] for r in a)/sum(r['vanilla'] for r in a)-1),4) for lab in ['gap@2','gap@2:CUT=0','replica@3']])
