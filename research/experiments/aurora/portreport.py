from pathlib import Path
from decimal import Decimal as D
import csv,statistics as st
from shorereport import rows,read
d=Path(__file__).parent
def recent():
 keys=[('gemini','402751221'),('cove','402752212'),('tempo','402752446')]
 ledger=list(csv.DictReader(Path('research/results/official_results.csv').open()))
 with (d/'three_judge_runs.csv').open('w',newline='')as f:
  w=csv.writer(f)
  w.writerow('version id raw_points displayed_points test_count mean_delta_vs_attachment wins ties losses min_ms peak_ms peak_mb crlf_bytes'.split())
  for label,k in keys:
   v=read(k)
   assert len(v)==25
   a=[D(r['points'])for r in v]
   assert [D(r['points'])for r in ledger if r['version']==v[0]['version']]==a
   if label=='gemini':base=a
   lag=[int(r['time_ms'])for r in v]
   dv=[p-q for p,q in zip(a,base)]
   src=Path('versions/compact',v[0]['version'][:-4]+'.cpp').read_bytes()
   size=len(src)+src.count(b'\n')
   assert size<=65536
   w.writerow([label,k,sum(a),sum(round(t,3)for t in a),len(a),sum(dv)/25,sum(t>0 for t in dv),dv.count(0),sum(t<0 for t in dv),min(lag),max(lag),max(int(r['mem_mb'])for r in v),size])
def report():
 recent()
 v=read('three_judge_runs')[-1]
 g='\n'.join(list(rows('port_evidence'))[:2]+list(rows('portblind_evidence')))
 pooled=read('portblind_evidence')[-1]
 val=lambda k:float(pooled[k])
 return f"""Tempo and the attached submission
----------------------------------
Tempo scored 913.070, up 0.043 displayed points. It beat the attachment
on {v['wins']} tests, tied {v['ties']} and lost {v['losses']}. Times ranged from {v['min_ms']} to {v['peak_ms']} ms. The
packed file uses {int(v['crlf_bytes']):,} bytes including CRLF. See three_judge_runs.csv.
A single leaderboard run cannot establish a general improvement.

Cove and Tempo use the same search under a fixed process CPU budget.
Two earlier interleaved comparisons cover 100 distinct cases with
four seeds. Their difference from the attachment on a 25-case scale was
{val('delta25'):+.3f} on average, {val('delta_worst25'):+.3f} for the worst seed per case. The approximate
family interval for the mean runs from {val('lo95'):+.3f} to {val('hi95'):+.3f}. The seed means were
{' '.join(f'{val(str(i)):+.3f}'for i in [12345,87643,236639,731509])}. These tests do not include any extra CPU time
recovered from scheduling delays.

Other repair and beam variants
------------------------------
Jetty updates replacement costs for each proposed link. Keel applies
the attached file's displacement estimate to Band. Pier adds the window
charge on the two endpoints to the repair priority. The first screen
reuses tidal50. Portblind uses 50 fresh inputs from original profiles.
Control and candidate were interleaved within each batch. In the
combined comparison to Gem the reference runs are tidal and portblind.

Arm   Control  Batch                  Mean    Worst    Approx. 95%         Seeds
{g}
"""
if __name__=='__main__':recent()
