from pathlib import Path
import sys,subprocess as sp,os
d=Path(__file__).parent
arm=sys.argv[1]
p=d/(arm+'_cpu.cpp')
s=p.read_text().replace('    if(fork&&b.F()', '''    if(fork){
     int diff=0;
     for(int i=1;i<N;i++)diff+=BEST.at(BEST.pos[b.p[i-1]]+1)!=b.p[i];
     cerr<<"fork "<<diff<<" "<<BEST_F-b.F()<<" "<<s.F()-b.F()<<"\\n";
    }
    if(fork&&b.F()''')
src=d/(arm+'_probe.cpp');src.write_text('#include <iostream>'+chr(10)+s)
exe=d/(arm+'_probe')
sp.run(['g++-16','-std=c++23','-O3','-march=native',src,'-o',exe],check=True)
for f in sorted(Path('bin/cf_local/cases/diversity6915').glob('*_s01_*.in')):
 v=sp.run([exe],input=f.read_bytes(),capture_output=True,check=True,env=dict(os.environ,ROUTE_TL='1.6'))
 print(f.stem,[x for x in v.stderr.decode().splitlines() if 'fork' in x],flush=True)
