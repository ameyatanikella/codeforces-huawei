from pathlib import Path
import hashlib
path=Path('versions/compact/gemini402751221.cpp')
src=path.read_text()
assert hashlib.sha256(src.encode()).hexdigest()=='9396edeb2ce7a476ec477e5cfe34f79292a0d6733e178b3a40592439c1c4b90e'
base=Path('versions/compact/summit.cpp').read_text()
assert src[src.index('#define Za'):src.index('Yr RNG{')]==base[base.index('#define Za'):base.index('Yr RNG{')]
# Identical standard headers to Summit for macOS. Use only Summit's
# explicit ROUTE_TL path for the CPU diagnostic.
out=Path('bin/stride')
(out/'gemtest.cpp').write_text(base[:base.index('#define Za')]+src[src.index('#define Za'):])
(out/'gemwall.cpp').write_text(base[:base.index('using namespace std;')]+src[src.index('using namespace std;'):])
