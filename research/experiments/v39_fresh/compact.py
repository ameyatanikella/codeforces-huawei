#!/usr/bin/env python3
"""Safe C++ compactor to fit solver_v39.cpp under 65,536 CRLF bytes while preserving semantics."""
import re, sys

def strip_comments_and_compact(src: str) -> str:
    # Tokenize strings, chars, preprocessor lines, comments, and normal code safely.
    out = []
    i = 0
    n = len(src)
    # Process line-by-line for preprocessor directives, while handling block comments
    # First remove // and /* */ outside strings/chars
    clean = []
    while i < n:
        c = src[i]
        if c == '"' or c == "'":
            q = c
            clean.append(c); i += 1
            while i < n:
                ch = src[i]
                clean.append(ch); i += 1
                if ch == '\\' and i < n:
                    clean.append(src[i]); i += 1
                elif ch == q:
                    break
        elif c == '/' and i + 1 < n and src[i+1] == '/':
            i += 2
            while i < n and src[i] != '\n':
                i += 1
        elif c == '/' and i + 1 < n and src[i+1] == '*':
            i += 2
            while i + 1 < n and not (src[i] == '*' and src[i+1] == '/'):
                i += 1
            i += 2
            clean.append(' ')
        else:
            clean.append(c); i += 1
    text = ''.join(clean)

    # Separate preprocessor lines from code blocks
    lines = text.splitlines()
    blocks = []
    cur_code = []
    for line in lines:
        s = line.strip()
        if not s:
            continue
        if s.startswith('#'):
            if cur_code:
                blocks.append(('code', ' '.join(cur_code)))
                cur_code = []
            blocks.append(('pp', s))
        else:
            cur_code.append(s)
    if cur_code:
        blocks.append(('code', ' '.join(cur_code)))

    def compact_code(s: str) -> str:
        # Preserve string/char literals while removing unnecessary spaces around punctuation
        parts = []
        i = 0
        n = len(s)
        while i < n:
            c = s[i]
            if c == '"' or c == "'":
                q = c
                j = i + 1
                while j < n:
                    if s[j] == '\\' and j + 1 < n:
                        j += 2
                    elif s[j] == q:
                        j += 1; break
                    else:
                        j += 1
                parts.append(('lit', s[i:j]))
                i = j
            else:
                j = i
                while j < n and s[j] not in ('"', "'"):
                    j += 1
                chunk = re.sub(r'[ \t]+', ' ', s[i:j])
                # Remove spaces around safe punctuation (avoiding >> / << / ++ / -- / <= / :: / etc. issues)
                # Specifically: space next to ; , ( ) { } [ ] ? : ~ ! ^ | & = < > * / % + -
                # Be careful with `+ +` -> `++`, `- -` -> `--`, `> >` -> `>>` (fine in C++11+ except `>>` in templates? No, C++11+ handles `>>` in templates!), `< :` -> `<:` (digraph!)
                # Safe approach: remove spaces around `;,(){}[]` and around binary ops when not creating `++`, `--`, `<:`, `:>`, `<%`, `%>`, `/*`, `//`.
                chunk = re.sub(r' *([;,(){}\[\]]) *', r'\1', chunk)
                chunk = re.sub(r' *(=|==|!=|<=|>=|\+=|-=|\*=|/=|%=|&=|\|=|\^=|&&|\|\|) *', r'\1', chunk)
                # Also around single <, >, +, -, *, /, %, &, |, ^, ?, : where safe
                chunk = re.sub(r'([A-Za-z0-9_)\]]) ([<>*/%&|^?:])', r'\1\2', chunk)
                chunk = re.sub(r'([<>*/%&|^?:]) ([A-Za-z0-9_(\[])', r'\1\2', chunk)
                chunk = re.sub(r'([A-Za-z0-9_)\]]) (\+) ([A-Za-z0-9_(\[])', r'\1+\3', chunk)
                chunk = re.sub(r'([A-Za-z0-9_)\]]) (-) ([A-Za-z0-9_(\[])', r'\1-\3', chunk)
                parts.append(('code', chunk))
                i = j
        res = ''.join(p[1] for p in parts).strip()
        return res

    final_lines = []
    for kind, body in blocks:
        if kind == 'pp':
            final_lines.append(body)
        else:
            c = compact_code(body)
            if c:
                # Wrap at ~1500 chars at semicolons/braces so lines are manageable (keeps CRLF overhead ~50 bytes!)
                cur = []
                cur_len = 0
                i = 0
                while i < len(c):
                    ch = c[i]
                    cur.append(ch); cur_len += 1
                    if cur_len >= 1500 and ch in ';{}':
                        # Don't split inside string literal (rarely needed; check quote parity)
                        s_cur = ''.join(cur)
                        if s_cur.count('"') % 2 == 0 and s_cur.count("'") % 2 == 0:
                            final_lines.append(s_cur)
                            cur = []; cur_len = 0
                    i += 1
                if cur:
                    final_lines.append(''.join(cur))
    return '\n'.join(final_lines) + '\n'

if __name__ == '__main__':
    inp, outp = sys.argv[1], sys.argv[2]
    src = open(inp).read()
    comp = strip_comments_and_compact(src)
    open(outp, 'w').write(comp)
    lf_bytes = len(comp.encode('utf-8'))
    lines = comp.count('\n')
    crlf_bytes = lf_bytes + lines
    print(f"Compacted {inp} -> {outp}: {lines} lines, {lf_bytes} LF bytes, {crlf_bytes} CRLF bytes (limit 65536)")
