from pathlib import Path
first=Path('research/experiments/v70/build.py').read_text()
second=Path('research/experiments/v65/build.py').read_text()
exec(first[:first.index("Path('research/sources/former_names/solver_v70.cpp')")].replace('period','reversePeriod'))
exec(second[second.index("s=s.replace"):second.index("Path('research/sources/former_names/solver_v65.cpp')")])
Path('research/sources/former_names/solver_v71.cpp').write_text(s)
