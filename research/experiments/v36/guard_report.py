from pathlib import Path
import csv,math,statistics as st,collections as co,re,hashlib
raw=Path('guardtext.md').read_text()
stem='guardpacked'
table=['| Suite | N | v36b | v27b | v36 | Change vs v27b and 95% interval | Wins / losses / ties vs v27b | Change vs v36 | Max seconds | Peak MiB |','|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|']
parts=[]
for f,label in [('graphredo','Default panel'),('guardfresh','Fresh modeled'),('coraledge','Altered families')]:
 m=co.defaultdict(dict)
 for r in csv.DictReader(open(f+'.csv')):
  assert int(r['valid'])
  m[r['file']][r['arm']]=r
 arms=['guardpacked','v27b','v36']
 values={a:[float(r[a]['points'])for r in m.values()]for a in arms}
 y=[25*st.mean(values[a])for a in arms]
 d=[a-b for a,b in zip(values[stem],values['v27b'])]
 wlt='/'.join(str(sum((q>1.e-8)-(q< -1.e-8)==k for q in d))for k in (1,-1,0))
 log=Path('graphrepeat.log' if f=='graphredo' else 'coral.log').read_text().split(f+' guardpacked v27b rows,groups ')[1]
 a,b=map(float,log.split('95% group bootstrap ')[1].splitlines()[0].split())
 t,q,c,r=map(float,log.split('Δ/G/C/E/treatment/base ')[1].split()[:4])
 assert abs(y[0]-y[1]-t)<1e-5
 wall=max(float(j[stem]['time'])for j in m.values())
 rss=max(float(j[stem]['rss'])for j in m.values())
 table.append(f'| {label} | {len(d)} | {y[0]:.3f} | {y[1]:.3f} | {y[2]:.3f} | {t:+.3f} [{a:+.3f}, {b:+.3f}] | {wlt} | {y[0]-y[2]:+.3f} | {wall:.3f} | {rss:.2f} |')
 parts.append(f'| {label} | {q:+.4f} | {c:+.4f} | {r:+.4f} | {t:+.4f} |')
table+=['','In the fresh modeled test, v36b beat v27b on all eight 25-case panels by .414 to 1.103 points. It beat v36 on seven of eight. The gain over v36 was .186 [95% interval .044, .347]. By profile, 21 mean differences were positive and four tied against v27b. The matched improvements are repeatable locally, but 914 has not been established.','', '| Contributions vs v27b | Quality | Token cost | Risk | Total |','|---|---:|---:|---:|---:|',*parts]
p=Path('peak_guardpacked.log').read_text()
rss=int(re.search(r'(\d+)\s+maximum resident set size',p)[1])
wall=float(re.search(r'([.0-9]+)\s+real',p)[1])
assert 'valid: yes' in p and rss<256*1048576 and wall<5
report=f'A separate default-time run of the exact compact binary on the 497-agent third standard case used {rss:,} bytes peak RSS in {wall:.2f} seconds by `/usr/bin/time -l`. Its output passed the scorer. The SHA-256 of the submission is `{hashlib.sha256(Path("../../../versions/compact/v36b.cpp").read_bytes()).hexdigest()}`.'
doc=raw.replace('TABLE','\n'.join(table)).replace('PEAK',report).replace('Seventy larger sanitizer','Seventy end-to-end sanitizer')
Path('../../results/analyses/v36b_analysis.md').write_text(doc)
print(*table,sep='\n')

# Include user-reported results when rebuilding notes in the working tree.
if Path("post36b.log").exists() and Path("../cf_local/postreport.py").exists():
 import subprocess
 subprocess.run(["python3","postreport.py"],cwd="../cf_local",check=True)
