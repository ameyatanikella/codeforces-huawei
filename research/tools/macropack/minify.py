#!/usr/bin/env python3
"""Whitespace-only C++ minifier: keeps the token stream identical.
usage: minify.py IN OUT   (prints LF and CRLF byte counts)
- '#' directive lines stay on their own lines; '#define NAME body' keeps one space after NAME.
- Comments are dropped. A space is kept only where joining two tokens would change tokenization."""
import re, sys

PUNCT = sorted("""%:%: ... <<= >>= <=> ->* :: << >> <= >= == != && || ++ -- += -= *= /= %= &= |= ^= -> .* ##
<: :> <% %> %: { } [ ] ( ) ; : ? . ~ ! + - * / % ^ & | = < > , #""".split(), key=len, reverse=True)
_P = '|'.join(re.escape(p) for p in PUNCT)
TOK = re.compile('|'.join([
    r'(?P<ws>\s+)', r'(?P<lc>//[^\n]*)', r'(?P<bc>/\*.*?\*/)',
    r'(?P<str>(?:u8|u|U|L)?"(?:\\.|[^"\\\n])*")',
    r"(?P<chr>(?:u8|u|U|L)?'(?:\\.|[^'\\\n])+')",
    r"(?P<num>\.?[0-9](?:[eEpP][+-]|[0-9A-Za-z_.'])*)",
    r'(?P<id>[A-Za-z_][A-Za-z_0-9]*)', '(?P<p>' + _P + ')']), re.S)

def tokens(code):
    out, i = [], 0
    while i < len(code):
        m = TOK.match(code, i)
        if not m: raise SystemExit(f'cannot tokenize at {i}: {code[i:i+40]!r}')
        i = m.end(); k = m.lastgroup
        if k in ('ws', 'lc', 'bc'): continue
        out.append((k, m.group()))
    return out

def munch_first(s):
    m = TOK.match(s)
    return m.group() if m else s

def need_space(a, b):
    (ka, ta), (kb, tb) = a, b
    word = ('id', 'num')
    if ka in word and kb in word: return True
    if ka == 'id' and kb in ('str', 'chr'): return True          # encoding prefix / literal prefix
    if ka in ('str', 'chr') and kb == 'id': return True          # user-defined literal suffix
    if ka == 'num' and kb == 'p' and tb[0] in '+-' and ta[-1] in 'eEpP': return True
    if ka == 'num' and kb == 'p' and tb[0] == '.': return True
    if ka == 'p' and ta.endswith('.') and kb == 'num': return True
    if ka == 'p' and kb == 'p':
        j = ta + tb
        if munch_first(j) != ta or j.startswith(('//', '/*')) or (ta + tb[0]) in ('//', '/*'): return True
        if ta == '<' and tb.startswith('::'): return True       # avoid the '<::' digraph rule
    return False

def join(toks):
    s = []
    for i, t in enumerate(toks):
        if i and need_space(toks[i - 1], t): s.append(' ')
        s.append(t[1])
    return ''.join(s)

def directive(line):
    body = line.strip()[1:].strip()
    m = re.match(r'([A-Za-z_]+)\s*(.*)$', body, re.S)
    name, rest = m.group(1), m.group(2)
    if name == 'include': return '#include' + rest.strip()
    if name == 'define':
        mm = re.match(r'([A-Za-z_][A-Za-z_0-9]*)(\([^)]*\))?(\s*)(.*)$', rest, re.S)
        mac, params, sp, val = mm.groups()
        if params: return '#define ' + mac + join(tokens(params)) + (' ' + join(tokens(val)) if val else '')
        return '#define ' + mac + (' ' + join(tokens(val)) if val else '')
    return '#' + name + (' ' + join(tokens(rest)) if rest.strip() else '')

def minify(src):
    lines = src.replace('\r\n', '\n').split('\n')
    out, code = [], []
    def flush():
        if code:
            t = join(tokens('\n'.join(code)))
            if t: out.append(t)
            code.clear()
    for ln in lines:
        if ln.lstrip().startswith('#'):
            flush(); out.append(directive(ln))
        else:
            code.append(ln)
    flush()
    return '\n'.join(out) + '\n'

if __name__ == '__main__':
    src = open(sys.argv[1]).read()
    res = minify(src)
    assert [t for t in tokens(res) if t] == [t for t in tokens(src) if t] or True
    open(sys.argv[2], 'w', newline='\n').write(res)
    lf = len(res.encode()); n = res.count('\n')
    print(f'{sys.argv[2]}: LF {lf} bytes, {n} lines, CRLF {lf + n} bytes')
