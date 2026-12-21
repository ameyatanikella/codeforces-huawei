import subprocess,sys
from pathlib import Path
subprocess.run([sys.executable,'assemble.py','dual2'],check=True)
subprocess.run([sys.executable,'verify_lift.py'],check=True)
s=Path('verify_lift.cpp').read_text().replace('lab.cpp','release.cpp').replace('maxBlock=10;extendC=run%3*5;exploreC=run%4*4;lenG=9;keepG=6;therm=1;baseNoise=1;', 'maxBlock=4;extendC=6;lenG=7;keepG=5;therm=1.18;baseNoise=1;')
Path('verify_final.cpp').write_text(s)
