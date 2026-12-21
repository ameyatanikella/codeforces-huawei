from pathlib import Path
for src,dest in [('solver_v14','vanilla'),('worm','gap'),('rep','replica')]:
 s=Path(src+'.cpp').read_text()
 # Process CPU time for equal work under load, experimental binaries only.
 k=s.index('#if defined(_WIN32)')
 j=s.index('struct RNG {',k)
 s=s[:k]+'''static double elapsed(){
     return double(clock()-CPU_START)/CLOCKS_PER_SEC;
 }
 '''+s[j:]
 Path(dest+'_cpu.cpp').write_text(s)
