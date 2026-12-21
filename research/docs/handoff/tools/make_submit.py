#!/usr/bin/env python3
"""Make a Codeforces submission file by removing comments and whitespace.

usage: make_submit.py SRC.cpp OUT.cpp [--dedent] [--compact]
--dedent also strips leading whitespace (refused if any line ends in a backslash continuation).
--compact implies --dedent and trims whitespace around punctuation on code-only lines.
Literal-aware (skips // inside "..." and '...'). Refuses block comments. Prints LF size, line
count and CRLF size against the 65,536-byte limit. Verify with: clang++ -S -O2 on both files and
diff the assembly (it must be identical apart from the file name).
"""
import re
import sys

def strip(src, dedent=False):
    if "/*" in src.replace('"/*"', ""):
        sys.exit("block comment found; extend make_submit.py first")
    out, i, n = [], 0, len(src)
    while i < n:
        c = src[i]
        if c in "\"'":
            j = i + 1
            while src[j] != c:
                j += 2 if src[j] == "\\" else 1
            out.append(src[i:j + 1]); i = j + 1
        elif src.startswith("//", i):
            while i < n and src[i] != "\n":
                i += 1
        else:
            out.append(c); i += 1
    lines = [l.rstrip() for l in "".join(out).split("\n")]
    if dedent:
        if any(l.endswith("\\") for l in lines):
            sys.exit("line continuation found; --dedent is not safe here")
        lines = [l.lstrip() for l in lines]
    return "\n".join(l for l in lines if l.strip()) + "\n"

def compact(src):
    lines = []
    for line in src.splitlines():
        if not line.startswith("#") and '"' not in line and "'" not in line:
            line = line.replace(", ", ",").replace(" = ", "=")
            line = re.sub(r" *([()\[\]{};,]) *", r"\1", line)
            # Keep spaces between adjacent operators to avoid forming a new token.
            line = re.sub(r"(?<=[\w\]\)]) +(?=[=!<>+\-*/%&|^?:])", "", line)
            line = re.sub(r"(?<=[=!<>+\-*/%&|^?:]) +(?=[\w(])", "", line)
        lines.append(line)
    return "\n".join(lines) + "\n"


if __name__ == "__main__":
    use_compact = "--compact" in sys.argv[3:]
    s = strip(open(sys.argv[1]).read(), use_compact or "--dedent" in sys.argv[3:])
    if use_compact:
        s = compact(s)
    open(sys.argv[2], "w", newline="\n").write(s)
    lf, ln = len(s.encode()), s.count("\n")
    print(f"{sys.argv[2]}: {lf} B LF, {ln} lines, {lf + ln} B CRLF, headroom {65536 - lf - ln} B (CRLF)")
