"""Local diagnostic builds only. Use equal measured process CPU per search."""
import sys,subprocess,hashlib
from pathlib import Path
root=Path('bin/stride')
for arg in sys.argv[1:]:
 k,_,f=arg.partition(':');p=Path(f)if f else Path('versions/compact')/(k+'.cpp')
 s=p.read_text()
 needle='if(!CPU_BUDGET)return wall;'
 assert s.count(needle)==2 and 'CPU_START=clock()'in s
 # The shipping code and its guard stay intact. ROUTE_TL controls these runs.
 src=root/(k+'-cpu.cpp');exe=src.with_suffix('')
 src.write_text(s.replace(needle,'if(!CPU_BUDGET)return double(clock()-CPU_START)/CLOCKS_PER_SEC;'))
 print(k,hashlib.sha256(p.read_bytes()).hexdigest(),flush=True)
 subprocess.run(['clang++','-O3','-march=native','-std=c++23',src,'-o',exe],check=True)
