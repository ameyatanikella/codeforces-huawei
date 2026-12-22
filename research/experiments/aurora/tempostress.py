"""Test half CPU availability and sampling at 1/64 second intervals.
Both changes are diagnostic only. Keep the production watchdog.
"""
from pathlib import Path
s=Path('research/sources/former_names/solver_tempo.cpp').read_text()
def change(a,b):
 global s
 assert s.count(a)==1,a
 s=s.replace(a,b)
def inject(a,b):change(a,b+'\n'+a)
s=s.replace('if(!CPU_BUDGET)return wall;','wall=2.*processCPU();',1)
change('double c=processCPU();','double c=floor(64.*processCPU())/64.;')
probes=(Path(__file__).parent/'proofs.py').read_text()
exec('\n'.join(line for line in probes.splitlines() if not line.startswith("change(' if(n<2||elapsed()>=stop")))
inject('    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));','    if(net.n&&tm<TL*.945)++windowCalls;')
inject(' const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;', ''' if(BEST.p.empty()||!validOrder(BEST.p)||fullCost(BEST.p)>B||!ntrellis||!nband||!npolish||!windowCalls||processCPU()>=5.)abort();''')
Path('bin/stride/tempostress-cpu.cpp').write_text(s)
