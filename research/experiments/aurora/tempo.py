"""Keep Cove's optimization identical. Protect against a single CPU
core shared equally by two processes. Always charge kernel and user time.
Retain a wall watchdog and the same hard wall path for ROUTE_TL."""
from pathlib import Path
import sys,subprocess
d=Path('bin/stride')
c=Path('research/sources/former_names/solver_cove.cpp').read_text()
s=c.replace('return max(used,wall*(4.75/5.8));','''// The hard CPU target stays at 4.75 s. Under time sharing, still
 // make progress at half the wall rate even if a CPU sample stalls.
 return max(used,.5*wall);''')
assert s!=c and s[s.index('struct RNG'):]==c[c.index('struct RNG'):]
t=Path('research/sources/former_names/solver_tempo.cpp')
if t.exists():assert t.read_text()==s
else:t.write_text(s)
for name,source in [('cove',c),('tempo',s)]:
 for rate,tag in [(1.5,'shared'),(2.,'half')]:
  e=source.replace('if(!CPU_BUDGET)return wall;',f'wall={rate}*processCPU();',1)
  assert e!=source
  e=e.replace(' fputs(buf.c_str(),stdout);',r''' fprintf(stderr,"%.9f %.9f\n",processCPU(),elapsed());
 fputs(buf.c_str(),stdout);''')
  out=d/(name+tag+'-cpu.cpp');out.write_text(e)
  subprocess.run(['clang++','-std=c++23','-O3','-march=native','-DMOCK_WIN',out,'-o',out.with_suffix('')],check=True)
