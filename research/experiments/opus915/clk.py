from pathlib import Path
import sys
# clk.py SRC OUT : replace the portable clock by process CPU time for local timing
s=Path(sys.argv[1]).read_text()
i=s.index('#if defined(_WIN32) || defined(MOCK_WIN)')
s=s[:i]+'static double elapsed(){return (clock()-CPU_START)*1./CLOCKS_PER_SEC;}\n'+s[s.index('struct RNG{'):]
Path(sys.argv[2]).write_text(s)
