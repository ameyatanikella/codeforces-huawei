from pathlib import Path
from decimal import Decimal as D
import csv,statistics as st
r=list(csv.DictReader(open('standard_b.csv')))
assert len(r)==100
d={}
s=['### Second default-time comparison','','All four solvers ran on the same 25 local default-time inputs. The first comparison is reported separately below. Use the controls from this run for comparisons with v26b.','','| Build | Raw local points | Valid | Under 5 s | Max wall s | Peak MiB |','|---|---:|---:|---:|---:|---:|']
for name in ['v20','v25','v26','v26b']:
 t=[x for x in r if x['arm']==name]
 d[name]={x['file']:D(x['points']) for x in t}
 assert len(d[name])==25
 s.append(f"| {name} | {sum(d[name].values()):.10f} | {sum(int(x['valid'])for x in t)} | {sum(int(x['under_5s'])for x in t)} | {max(float(x['time'])for x in t):.4f} | {max(float(x['peak_mib'])for x in t):.2f} |")
s.append('')
for a in ['v25','v26']:
 dif=[float(d['v26b'][k]-d[a][k]) for k in d[a]]
 s.append(f"Against {a} the v26b result was {sum(dif):+.4f} points with {sum(x>0 for x in dif)} wins, {sum(x<0 for x in dif)} losses and {sum(x==0 for x in dif)} ties. The paired standard error was {st.stdev(dif)*5:.4f}.")
p='\n'.join(s)+'\n'
print(p)
Path('second_time.md').write_text(p)
