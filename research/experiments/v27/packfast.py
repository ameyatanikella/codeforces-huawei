from pathlib import Path
import re,collections
from shrink import compact
exec(open('base.py').read())
s=Path("release.cpp").read_text()
exec(open("accel.py").read())
accelerate()
rep('Multi-Agent Collaboration Routing v27.', 'Multi-Agent Collaboration Routing v27b.')
put('release_b.cpp')
exec(('# Macro aliases'+Path('pack.py').read_text().split('# Macro aliases',1)[1]).replace("Path('compact.cpp')","Path('compact_b.cpp')"))
