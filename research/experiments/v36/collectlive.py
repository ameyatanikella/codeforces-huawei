from pathlib import Path
import os
s=Path('bench.py').read_text().replace("arms=['v20','v27b']+other","arms=['v20','v27b','v36','counter','cabinet']+other")
s=s.replace("binary=str(base/b)","binary=str(base/b)\n if b=='cabinet':cfg.append('CABINET='+str(directory/x.stem))")
exec(s)
