from pathlib import Path
s=Path("release.cpp").read_text()
s=s.replace('Multi-Agent Collaboration Routing v26.', 'Multi-Agent Collaboration Routing v26b.')
i=s.index('    if(!m.type&&int(rng.s>>38&15)<4){')
j=s.index('    if(!m.type&&int(rng.s>>50&15)<liftR',i)
s=s[:i]+s[j:]
s=s.replace(" // The second rotation must put all offending X vertices to", """ // The production caller in v26b prechecks precedence.
 // Only the internal tests inject an invalid first rotation.
 // The second rotation must put all offending X vertices to""")
Path('release_b.cpp').write_text(s)
from shrink import compact
import re,collections
exec(('# Macro aliases'+Path('pack.py').read_text().split('# Macro aliases',1)[1]).replace("Path('compact.cpp')","Path('compact_b.cpp')"))
