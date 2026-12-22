"""Refresh the human-readable index after strict ledger and file checks."""
from pathlib import Path
import contextlib,io
from leader import triplet,values,recent
with contextlib.redirect_stdout(io.StringIO()):from receipts import *
leader,name,sid,size=scores[0]
def references():
 original=sorted((r for r in ledger if r['version']=='spinnaker_g23'),key=lambda r:int(r['test']))
 old=[D(r['points'])for r in original]
 with (d/'history.csv').open()as stream:control=sorted(csv.DictReader(stream),key=lambda r:int(r['test']))
 assert all([int(r['test'])for r in rows]==list(range(1,26))for rows in (original,control))
 data=[('spinnaker','402766482',old)]
 for ref in ('402866368','402875153'):
  data.append(('spinnaker_repeat_'+ref,ref,[D(r['aggressive_'+ref])for r in control]))
 top=values(sid)
 for label,ref,original in data:
  assert len(original)==len(top)==25
  q=sum(a.quantize(D('.001'),rounding=ROUND_HALF_UP)for a in original)
  diff=[x-y for x,y in zip(original,top)]
  yield label,ref,q,[sum(u>0 for u in diff),sum(u<0 for u in diff),sum(u==0 for u in diff)],diff

def lines():
 yield 'ICPC 2026 Challenge 2, problem A — tested GNU G++23 sources'
 yield ''
 yield f'Best observed score in this series    {leader:.3f}   {name}'
 yield f'Change from the 913.059 baseline      {leader-D("913.059"):+.3f}'
 yield f'Remaining to 915.000                  {max(D(0),D("915")-leader):.3f}'
 yield f'Codeforces receipt                    https://codeforces.com/contest/2291/submission/{sid}'
 yield f'Single-file entry                     versions/compact/{name}.cpp'
 yield f'Readable source                       research/sources/former_names/solver_{name}.cpp'
 yield f'Size including CRLF                   {size} bytes'
 yield ''
 yield 'Scores use the displayed totals for 25 preliminary cases. Rounding before'
 yield 'addition can differ from a sum of the numbers printed in the protocol.'
 yield 'See method.txt for paired tests, data sources, and limits on interpretation.'
 yield ''
 yield 'Deltas use the displayed totals. Wins, losses and ties use unrounded scores.'
 yield f'Version              Points  vs {name:<10}  W  L  T  vs Spinnaker   CRLF   Receipt       Max ms  Max MB'
 records={r[0]:r for r in [line.split()for line in (d/'runs.tsv').read_text().splitlines()]}
 for q,v,i,z in scores:
  _,_,_,t,m,_=records[i]
  w,l,t0=triplet(i,sid)
  yield f'{v:19s} {q:7.3f} {q-leader:+10.3f}    {w:2d} {l:2d} {t0:2d} {q-D("913.059"):+12.3f}  {z:5d}   {i:11s} {int(t):7d} {int(m):6d}'
 yield ''
 yield 'Original solver and repeat runs'
 yield f'Version              Points  vs {name:<10}  W  L  T  Receipt'
 for ix,(label,ref,q,counts,_) in enumerate(references()):
  label='spinnaker'+(' repeat '+str(ix) if ix else '')
  yield f'{label:19s} {q:7.3f} {q-leader:+10.3f}    {counts[0]:2d} {counts[1]:2d} {counts[2]:2d}  {ref}'
 from compiler import checklist
 other=list(checklist())
 if other:
  yield ''
  yield 'Additional compiler and repeat runs, compared with the same source on G++23'
  yield 'Version              Points   Delta   W  L  T   Receipt     Reference    Max ms   Max MB'
  for value,key,sid0,ms,mb,ref,delta,(w,l,t) in other:
   yield f'{key:19s} {value:7.3f} {delta:+7.3f}  {w:2d} {l:2d} {t:2d}   {sid0}   {ref}   {ms:>7s}   {mb:>6s}'
 with (d/'unscored.tsv').open()as src:others=list(csv.DictReader(src,delimiter='\t'))
 pending=[r for r in others if r['submission'] not in records]
 if pending:
  yield ''
  yield 'Submissions without a test score'
  for r in pending:
   fn=Path('versions/compact')/(r['version']+'.cpp')
   assert hashlib.sha256(fn.read_bytes()).hexdigest()==r['sha256']
   yield '   '.join([r['version'],r['submission'],r['diagnostic']])
(d/'scores.txt').write_text('\n'.join(lines())+'\n')
print('Checked',len(scores),'submissions.',name,leader,size)

with (d/'vs_best.csv').open('w')as f:
 w=csv.writer(f);w.writerow(['version','score','best','best_score','display_delta','wins','losses','ties']+[f'case_{j+1}_delta'for j in range(25)])
 for q,v,i,z in scores:
  w.writerow([v,q,name,leader,q-leader,*triplet(i,sid),*[x-y for x,y in zip(values(i),values(sid))]])
 for label,ref,q,counts,diff in references():
  w.writerow([label,q,name,leader,q-leader,*counts,*diff])
recent()
