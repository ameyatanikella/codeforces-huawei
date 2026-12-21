from pathlib import Path
s=Path('base.cpp').read_text()
def rep(a,b):
 global s
 assert s.count(a)==1,a
 s=s.replace(a,b)
def pre(a,b):rep(a,b+'\n'+a)
def cut(a,b,t=''):
 global s
 i=s.index(a);j=s.index(b,i)
 s=s[:i]+t+s[j:]
def put(n='lab.cpp'):Path(n).write_text(s)
