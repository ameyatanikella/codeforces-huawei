"""Independently enumerate legal proposals and check state and acceptance."""
from pathlib import Path
import subprocess
import sys

d = Path(__file__).resolve().parent
b = d.parents[2] / "bin/v42_study"
b.mkdir(exist_ok=True)
s = (Path(sys.argv[1]) if len(sys.argv)>1 else d/"chain.cpp").read_text()
assert s.count("struct Shuttle{")==s.count("if(path==s.p)return false;")==1
s = s.replace("struct Shuttle{","static vector<int> captured;\nstruct Shuttle{")
s = s.replace("if(path==s.p)return false;","captured=path;\n  if(path==s.p)return false;")
probe = b/"chain_probe.cpp"
probe.write_text(s)
subprocess.run(["g++","-std=c++23","-O1","-DPACKED_FIELDS","-DTESTING36",
                f'-DSOLVER="{probe}"',"-fsanitize=address,undefined","-fno-sanitize-recover=all",
                d/"chain_test.cpp","-o",b/"chain_test"],check=True)
subprocess.run([b/"chain_test"],check=True)
