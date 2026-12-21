exec(open("interleave.py").read())
code=Path('shortcut.py').read_text()
exec(code[code.index("rep("):])
