#!/usr/bin/env python3
"""Make a compact Codeforces submission from a readable C++ source.

usage: minify.py SRC.cpp OUT.cpp

Removes // and /* */ comments, indentation and blank lines; drops whitespace between two
tokens unless both sides are word characters (quotes count as word characters) or both sides
are operator characters (so no two tokens can merge, e.g. "a - -b" keeps its space); keeps
the source's line breaks. String and character literals are copied verbatim.
Always verify: compile SRC and OUT with clang++ -S -O2 and diff the assembly (only the file
name may differ), and syntax-check the _WIN32 block, which that build does not compile.
"""
import sys

WORD = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")
OPS = set("+-*/%<>=!&|^~?:.")


def strip_comments(src):
    out, i, n = [], 0, len(src)
    while i < n:
        c = src[i]
        if c in "\"'":
            j = i + 1
            while src[j] != c:
                j += 2 if src[j] == "\\" else 1
            out.append(src[i:j + 1])
            i = j + 1
        elif src.startswith("//", i):
            while i < n and src[i] != "\n":
                i += 1
        elif src.startswith("/*", i):
            j = src.index("*/", i + 2)
            out.append(" ")
            i = j + 2
        else:
            out.append(c)
            i += 1
    return "".join(out)


def squeeze(line):
    """Collapse whitespace outside literals where it cannot change tokenization."""
    out, i, n = [], 0, len(line)
    while i < n:
        c = line[i]
        if c in "\"'":
            j = i + 1
            while line[j] != c:
                j += 2 if line[j] == "\\" else 1
            out.append(line[i:j + 1])
            i = j + 1
        elif c in " \t":
            j = i
            while j < n and line[j] in " \t":
                j += 1
            prev = out[-1][-1] if out else ""
            nxt = line[j] if j < n else ""
            # A quote counts as a word character: "C"__declspec would lex as a user-defined
            # literal, and R "x" or u8 "x" would turn into a literal prefix.
            wp, wn = prev in WORD or prev in "\"'", nxt in WORD or nxt in "\"'"
            if prev and nxt and ((wp and wn) or (prev in OPS and nxt in OPS)):
                out.append(" ")
            i = j
        else:
            out.append(c)
            i += 1
    return "".join(out)


def main():
    src = strip_comments(open(sys.argv[1]).read())
    if any(l.rstrip().endswith("\\") for l in src.splitlines()):
        sys.exit("line continuation found; not supported")
    parts = []
    for raw in src.splitlines():
        l = raw.strip()
        if l:
            parts.append(" ".join(l.split()) if l.startswith("#") else squeeze(l))
    s = "\n".join(parts) + "\n"
    open(sys.argv[2], "w", newline="\n").write(s)
    lf, ln = len(s.encode()), s.count("\n")
    print(f"{sys.argv[2]}: {lf} B LF, {ln} lines, {lf + ln} B CRLF, headroom {65536 - lf - ln} B (CRLF)")


if __name__ == "__main__":
    main()
