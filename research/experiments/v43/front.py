from pathlib import Path
import sys
here=Path(__file__).resolve().parent
root=here.parents[2]
base=(root/'research/sources/former_names/solver_v38_original.cpp').read_text()
def change(s,a,b):
    assert s.count(a)==1,a
    return s.replace(a,b)
