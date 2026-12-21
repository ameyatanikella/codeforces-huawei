"""Build and run the soft-trellis oracle on a readable v42 candidate."""
from pathlib import Path
import re
import subprocess
import sys

d=Path(__file__).resolve().parent
b=d.parents[2]/'bin/v42_study'
b.mkdir(exist_ok=True)
source=Path(sys.argv[1]) if len(sys.argv)>1 else b/'soft.cpp'
s=source.read_text()
# Observe only the reconstructed order, before either acceptance gate.
s,n=re.subn(r'\bstruct Trellis\s*\{',r'static vector<int> proposal42;\n\g<0>',s)
assert n==1
s,n=re.subn(r'ans\[k\]\s*=\s*a\.v;\s*\}',r'\g<0>\n  proposal42=ans;',s)
assert n==1
probe=b/'soft_probe.cpp'
probe.write_text(s)
subprocess.run(['g++','-std=c++23','-O1','-DPACKED_FIELDS','-DTESTING36',
                f'-DSOLVER="{probe}"','-fsanitize=address,undefined','-fno-sanitize-recover=all',
                d/'soft_test.cpp','-o',b/'soft_test'],check=True)
subprocess.run([b/'soft_test'],check=True)
