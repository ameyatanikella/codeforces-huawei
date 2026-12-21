from pathlib import Path
exec(Path('build15.py').read_text().split("Path('lab.cpp')")[0])
s=s.replace(' const int chance=4, liftR=', ' const int chance=4;\n const int liftR=')
exec(Path('build16.py').read_text().split("s=Path('candidate.cpp').read_text()")[1])
