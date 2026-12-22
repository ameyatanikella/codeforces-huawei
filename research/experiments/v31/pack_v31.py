import sys, re, collections
from pathlib import Path
sys.path.insert(0, 'research/experiments/v27')
from shrink import compact

src = Path('research/sources/former_names/solver_v31.cpp').read_text()
s = compact(src)
n = s.index('struct RNG')
head, body = s[:n], s[n:]
before = body
counts = collections.Counter(re.findall(r'\b[a-zA-Z_]\w*', body))
alias = {}
alphabet = 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789'
for name in sorted(counts, key=lambda k: -((len(k)-2)*counts[k] - len(k) - 12)):
    if len((head+body).encode()) + (head+body).count('\n') <= 64900:
        break
    if len(name) <= 3 or name.startswith('_'):
        continue
    if len(alias) >= len(alphabet):
        break
    short = 'Z' + alphabet[len(alias)]
    assert short not in counts
    head += f'#define {short} {name}\n'
    body = re.sub(r'\b' + name + r'\b', short, body)
    alias[short] = name

assert re.sub(r'\bZ\w\b', lambda m: alias.get(m[0], m[0]), body) == before
c = head + body
nb = len(c.encode())
nl = c.count('\n')
assert nb <= 65536 and nb + nl <= 65536, f'Too large: {nb} + {nl} = {nb+nl}'
Path('versions/compact/v31.cpp').write_text(c)
print(f'versions/compact/v31.cpp: bytes={nb}, lines={nl}, CRLF={nb+nl}, aliases={len(alias)}')
