#!/usr/bin/env python3
"""Pack a macro-minified solver under a CRLF byte target without changing its expanded token stream.
usage: pack.py IN OUT [TARGET_CRLF]
1. drops '#define LX ...' (defined, never used)
2. whitespace-only minify (minify.py rules)
3. greedily adds object-like macros for repeated token sequences in the code after the last #define."""
import re, sys, collections, itertools
sys.path.insert(0, __import__('os').path.dirname(__import__('os').path.abspath(__file__)))
from minify import tokens, join, directive

src = open(sys.argv[1]).read().replace('\r\n', '\n')
target = int(sys.argv[3]) if len(sys.argv) > 3 else 65400
lines = [l for l in src.split('\n') if not re.match(r'\s*#\s*define\s+LX\b', l)]

# split into segments: directive lines and code chunks
segs = []
buf = []
for l in lines:
    if l.lstrip().startswith('#'):
        if buf: segs.append(('code', tokens('\n'.join(buf)))); buf = []
        segs.append(('dir', directive(l)))
    else:
        buf.append(l)
if buf: segs.append(('code', tokens('\n'.join(buf))))
last_def = max(i for i, (k, v) in enumerate(segs) if k == 'dir' and v.startswith('#define'))
body_i = [i for i in range(last_def + 1, len(segs)) if segs[i][0] == 'code']
assert len(body_i) == 1, body_i
body = segs[body_i[0]][1]

used = set(t for k, s in segs if k == 'code' for (kk, t) in s if kk == 'id')
used |= set(re.findall(r'[A-Za-z_]\w*', '\n'.join(v for k, v in segs if k == 'dir')))
names = [a + b for a in 'ABCDEFGHIJKLMNOPQRSTUVWXYZ' for b in 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789']
names = [n for n in names if n not in used]
single = [c for c in 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz' if c not in used]
pool = single + names

def typed(seq):
    return [(('id' if re.match(r'[A-Za-z_]', t) else 'num' if re.match(r'\.?\d', t) else 'p'), t) for t in seq]

def render(defs, body):
    out = []
    for i, (k, v) in enumerate(segs):
        if k == 'dir': out.append(v)
        elif i == body_i[0]: out.append(join(body))
        else: out.append(join(v))
        if i == last_def:
            out.extend(f'#define {n} {join(typed(seq))}' for n, seq in defs)
    s = '\n'.join(o for o in out if o) + '\n'
    return s, len(s.encode()) + s.count('\n')

def replace(body, seq, name):
    n = len(seq); out = []; i = 0; cnt = 0
    while i < len(body):
        if tuple(t for _, t in body[i:i + n]) == seq:
            out.append(('id', name)); i += n; cnt += 1
        else:
            out.append(body[i]); i += 1
    return out, cnt

defs = []
txt, size = render(defs, body)
print(f'start (whitespace only, LX dropped): CRLF {size}')
while size > target and pool:
    toks = [t for _, t in body]
    cnt = collections.Counter()
    for n in range(2, 16):
        for i in range(len(toks) - n + 1):
            seq = tuple(toks[i:i + n])
            if any(t.startswith('"') or t.startswith("'") for t in seq): continue
            cnt[seq] += 1
    name = pool[0]
    cand = []
    for seq, c in cnt.items():
        if c < 3: continue
        L = len(join(typed(seq)))
        est = c * (L - len(name)) - (len('#define ') + len(name) + 1 + L + 2)
        if est > 0: cand.append((est, seq))
    cand.sort(reverse=True)
    best = None
    for est, seq in cand[:25]:
        nb, c = replace(body, seq, name)
        _, sz = render(defs + [(name, seq)], nb)
        if best is None or sz < best[0]: best = (sz, seq, nb, c)
    if not best or best[0] >= size: break
    sz, seq, nb, c = best
    defs.append((name, seq)); body = nb; pool.pop(0)
    print(f'#define {name} {" ".join(seq)!r:50}  x{c}  -> CRLF {sz} (-{size - sz})')
    size = sz
txt, size = render(defs, body)
open(sys.argv[2], 'w', newline='\n').write(txt)
print(f'{sys.argv[2]}: LF {len(txt.encode())}, lines {txt.count(chr(10))}, CRLF {size}')
