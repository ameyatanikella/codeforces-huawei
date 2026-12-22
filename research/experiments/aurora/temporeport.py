from pathlib import Path
import csv,statistics as st
d=Path(__file__).parent
def get(tag):return list(csv.DictReader((d/(tag+'.csv')).open()))
def make():
 base=Path('research/sources/former_names/solver_cove.cpp').read_text()
 t=Path('research/sources/former_names/solver_tempo.cpp').read_text()
 assert base[base.index('struct RNG'):]==t[t.index('struct RNG'):]
 res=[]
 for name,ratio in [('corethird',1.5),('corehalf',2.)]:
  records=get(name)
  for arm in ['tempo','cove']:
   arr=[]
   for r in records:
    if r['arm']!=arm:continue
    assert 0<=int(r['cost'])<=int(r['budget'])
    fn=Path('bin/stride')/name/('_'.join(r[k]for k in ('case','seed','arm'))+'.log')
    cpu,tm=map(float,fn.read_text().split())
    arr.append(cpu)
   assert len(arr)==200
   res.append([name,arm,ratio,len(arr),st.mean(arr),max(arr),ratio*st.mean(arr),ratio*max(arr)])
 with (d/'tempo_cpu.csv').open('w',newline='')as f:
  w=csv.writer(f);w.writerow('panel arm wall_over_cpu runs mean_cpu peak_cpu mean_sim_wall peak_sim_wall'.split());w.writerows(res)
def report():
 proof=get('temposlow_details')
 guards=get('tempoguard')
 valid=lambda row:0<=int(row['cost'])<=int(row['budget'])
 assert len(proof)==56 and len(guards)==56 and all(map(valid,guards))and all(map(valid,get('temposlow')))
 reach=sum(min(int(r[k])for k in ['mirror','trellis','windows','band','polish'])>0 for r in proof)
 rows=get('tempo_evidence')
 data=get('tempo_cpu')
 text=[]
 for r in rows:
  v={a['arm']:float(a['mean_cpu'])for a in data if a['panel']==r['expt']}
  n=sum(float(r[str(i)])>0 for i in [12345,87643,236639,731509])
  label='2/3' if r['expt']=='corethird'else '1/2'
  a,b,c,h=[float(r[k])for k in ['delta25','delta_worst25','lo95','hi95']]
  text.append(f"{label}        {v['cove']:.3f}     {v['tempo']:.3f}    {a:+.3f}  {b:+.3f}   {c:+.3f} to {h:+.3f}   {n}/4")
 return f"""Performance when the processor is shared
----------------------------------------
Cove gained 0.014 displayed points over the supplied program. It won
11 cases, lost 11 and tied three. It used 2.921 and 2.640 CPU seconds
on its two shortest tests. Scheduling delay is a possible explanation.
Codeforces does not report actual elapsed wall times for these runs.

Tempo keeps Cove's search byte for byte starting at struct RNG. Only
the Windows wall fallback changes. The target stays at 4.75 seconds
of process CPU. Reliable process timing now permits up to 9.5 wall
seconds under contention, up from 5.8. Explicit ROUTE_TL is unchanged.
The wall guard is a solver choice. No separate judge wall cutoff was
verified. Under normal CPU availability the two clocks agree.

A virtual clock tested two CPU shares. Each row covers 50 cases with
four seeds. The first uses levelfresh50 and the second uses tidal50.
This experiment isolates the time recovered under each condition.
These gains do not estimate average improvement on Codeforces.

CPU share  Cove CPU  Tempo CPU  Mean    Worst    Approx. 95%          Seeds
{chr(10).join(text)}

All {len(guards)} strict four-second budget runs were valid. Peak wall time was
{max(float(r['time'])for r in guards):.3f} s. A full-budget test simulated 50% CPU availability and
CPU readings rounded down to 1/64 s. All {len(proof)} were valid. The verification
hook requires a legal incumbent and CPU time below five seconds. In
{reach} runs it observed reversal, Trellis, Band and polish with time left
after annealing. Maximum observed solver time was {max(float(r['solver'])for r in proof):.3f} s.

"""
if __name__=='__main__':make()
