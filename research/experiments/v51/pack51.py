#!/usr/bin/env python3
"""Pack solver_v51.cpp for submission: drop v38's unused search (WindowPenalty
through Band), strip comments and indentation, join lines. Preprocessor lines and
the extern "C" declaration stay on their own lines.  usage: pack51.py SRC OUT"""
import re, sys
src = open(sys.argv[1]).read().split('\n')
a = next(i for i, l in enumerate(src) if l.startswith('struct WindowPenalty{'))
b = next(i for i, l in enumerate(src) if l.startswith('static void polish(State&s,double deadline){'))
lines = src[:a] + src[b:]
out, buf = [], []
def strip_comment(l):
    # drop // comments outside string and char literals
    r, q = [], None
    i = 0
    while i < len(l):
        c = l[i]
        if q:
            r.append(c)
            if c == '\\': r.append(l[i + 1]); i += 2; continue
            if c == q: q = None
        elif c in '"\'':
            q = c; r.append(c)
        elif l.startswith('//', i):
            break
        else:
            r.append(c)
        i += 1
    return ''.join(r).strip()
for l in lines:
    s = strip_comment(l)
    if not s: continue
    if s.startswith('#') or 'extern "C"' in s:
        if buf: out.append(''.join(buf)); buf = []
        out.append(s)
    else:
        # keep a space only where two word characters would otherwise merge
        if buf and re.match(r'\w', s) and re.search(r'\w$', buf[-1]): buf.append(' ')
        buf.append(s)
if buf: out.append(''.join(buf))
text = '\n'.join(out) + '\n'
open(sys.argv[2], 'w').write(text)
n = len(text.encode()); print(f'{sys.argv[2]}: {n} bytes LF, {n + text.count(chr(10))} CRLF')
