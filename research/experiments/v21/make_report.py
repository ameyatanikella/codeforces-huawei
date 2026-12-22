import csv,math,statistics as st,collections as co,random,hashlib
from pathlib import Path
def load(f):return list(csv.DictReader(open(f+'.csv')))
def fmt(x):return f'{x:+.3f}'
def summarize(f,title):
 r=load(f);by=co.defaultdict(dict)
 for p in r:
  assert p['valid']=='1'
  by[p['arm']][p['family'],p['file'],p['seed']]=float(p['points'])
 a,b=by['v20'],by['v21']
 assert a.keys()==b.keys()
 d=[b[k]-a[k] for k in a];n=len(a);w=sum(x>1e-8 for x in d);l=sum(x< -1e-8 for x in d)
 return f'| {title} | {n} | {25*st.mean(a.values()):.3f} | {25*st.mean(b.values()):.3f} | {fmt(25*st.mean(d))} | {w} / {l} / {n-w-l} |'
head=Path('reporthead.md').read_text()
off={int(p['test']):float(p['points']) for p in list(csv.DictReader(open('../../results/official_results.csv'))) if p['version']=='v20'}
data=load('blind_paired_v21')
v=co.defaultdict(list);cases=co.defaultdict(list)
for x in data:
 v[int(x['scenario'])].append(float(x['anchored_delta']))
 cases[x['suite']].append(x)
assert len(v)==25 and all(len(g)==4 for g in v.values())
rng=random.Random(15649071)
boot=sorted(sum(sum(rng.choices(d,k=len(d)))/len(d) for d in v.values()) for i in range(10000))
g=sum(st.mean(vals) for vals in v.values());y=sum(off.values())+g
tab=[]
for key,rr in cases.items():
 a,b=[sum(float(t[c]) for t in rr) for c in ('control','candidate')]
 tab.append(f'| {key} | {a:.3f} | {b:.3f} | {fmt(b-a)} |')
terms=[sum(off[int(t['scenario'])]*float(t['dlog_'+k]) for t in data)/4 for k in ('quality','cost','risk')]
print('Forecast',y,'bootstrap',boot[250],boot[9750],terms)
print(*tab,sep='\n')
t=dict(FORECAST=f'{y:.3f}',GAIN=fmt(g),GAP=f'{915-y:.3f}',LO=fmt(boot[250]),HI=fmt(boot[9750]),SUITES='\n'.join(tab),Q=fmt(terms[0]),C=fmt(terms[1]),R=fmt(terms[2]))
t['ROWS']='\n'.join(summarize(f,title) for f,title in [('blind','Fresh proxies, 2 s'),('stress','tests3, hard and fp, 2 s'),('full','Reused proxy suite, default clock')])
t['OBSERVATION']=Path('observation.txt').read_text().strip()
assert '160/160' in Path('oracle.log').read_text()
t['ORACLE']='An independent end-to-end test enumerated all orders on 80 instances with N from 1 to 8. Both solvers matched the optimum to tolerance on all 80. It checked mixed whitespace, zero gains or output, maximum prices, binding budgets, precedence and the single-agent zero-quality case.'
for a,b in t.items():head=head.replace('@'+a+'@',b)
assert '@' not in head
text=head+Path('findings.md').read_text().replace('## Research trail',Path('cost.md').read_text()+'\n## Research trail')+'\n'+Path('reproducibility.md').read_text()
dig=hashlib.sha256(Path('../../../versions/compact/v21.cpp').read_bytes()).hexdigest()
Path('../../results/analyses/v21_analysis.md').write_text(text+'\nSubmission SHA-256 `'+dig+'`\n')
