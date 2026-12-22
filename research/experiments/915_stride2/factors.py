import csv,json,math,statistics as st,subprocess as sp,sys
from pathlib import Path
from collections import defaultdict
d=Path(__file__).parent
groups=defaultdict(list)
for key in sys.argv[1:]:
 panel='2' if key in ('screen','learn','confirm') else '3' if key in ('paired','reprice','check') else '4' if key in ('history','phase','final') else '5'
 root=Path('bin/cf_local/cases/stride'+panel+'915')
 meta={r['id']:r for r in json.loads((root/'manifest.json').read_text())['cases']}
 cases=defaultdict(dict)
 for r in csv.DictReader(open(d/(key+'.csv'))):
  name,arm=r['case'],r['arm']
  if arm not in ('memo','repeat','rank','deep','lean','miss','fast','unseen','recent','known'):continue
  lines=sp.check_output(['bin/scorer',root/(name+'.in'),d/(key+name+arm+'.out')],text=True).splitlines()
  _,c,g,e,p=lines[:5]
  cases[name][arm]=[math.log(meta[name]['qsum']+float(g.split()[1])),-float(c.split()[1])/float(c.split()[3]),-.002*float(e.split()[1]),float(p.split()[1])]
 for r in cases.values():
  for a in r.keys()-{'memo','repeat'}:
   parts=[0.]*3
   for b in ('memo','repeat'):
    x,y=r[a],r[b]
    if x[3]==y[3]:continue
    mid=(x[3]-y[3])/math.log(x[3]/y[3])
    for i in range(3):parts[i]+=.5*mid*(x[i]-y[i])
   groups[a].append(parts)
for arm,ls in groups.items():
 print(arm,len(ls),*[round(st.mean(x)*25,4) for x in zip(*ls)])
