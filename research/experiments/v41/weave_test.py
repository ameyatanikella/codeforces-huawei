from pathlib import Path
import sys,subprocess
d=Path(__file__).resolve().parent
b=Path('bin/v41_study').resolve()
s=Path(sys.argv[1]).read_text()
assert s.count('struct Weave {')==1 and s.count('if(s.p==p)return false;')==1
s=s.replace('struct Weave {','static vector<int> captured;\nstruct Weave {').replace('if(s.p==p)return false;','captured=p;\n  if(s.p==p)return false;')
if 'double reward=request' in s:
    s='#define CHECK_REQUEST\n'+s
if 'struct Run{double val;' in s:
    s='#define CHECK_QUEUES\n'+s
(b/'probe.cpp').write_text(s)
subprocess.run(['g++','-std=c++23','-O1','-DPACKED_FIELDS','-DTESTING36','-DSOLVER="'+str(b/'probe.cpp')+'"','-fsanitize=address,undefined','-fno-sanitize-recover=all',d/'weave_test.cpp','-o',b/'weave_test'],check=True)
subprocess.run([b/'weave_test'],check=True)
