"""Exercise the Windows timing path with 20% simulated descheduling.
Keep the exact search and time checks. Use virtual wall=CPU/0.8 so
external machine load cannot favor one algorithm over the other."""
import subprocess,sys
from pathlib import Path
root=Path('bin/stride')
for arg in sys.argv[1:]:
 k,_,f=arg.partition(':')
 s=Path(f).read_text()
 needle='if(!CPU_BUDGET)return wall;'
 assert s.count(needle)==2
 s=s.replace(needle,'wall=1.25*processCPU();',1)
 s=s.replace(' fputs(buf.c_str(),stdout);',r''' fprintf(stderr,"%.9f %.9f\n",processCPU(),elapsed());
 fputs(buf.c_str(),stdout);''')
 out=root/(k+'-cpu.cpp');out.write_text(s)
 subprocess.run(['clang++','-std=c++23','-O3','-march=native','-DMOCK_WIN',out,'-o',out.with_suffix('')],check=True)
