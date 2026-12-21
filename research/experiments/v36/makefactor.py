"""Source definitions for a matched comparison to v36 without changing v36 or v36b."""
from pathlib import Path
for arch in (0,1):
    for gate in (0,1,2):
        for reorder in (0,1):
            p=Path(f"join{arch}{gate}{reorder}.py")
            p.write_text('exec(open("cplus.py").read())\n'+f"assemble({arch},{gate},{reorder})\n")
