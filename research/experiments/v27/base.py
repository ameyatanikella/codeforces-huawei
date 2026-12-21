from pathlib import Path
s=Path('../v26/release_b.cpp').read_text()
def rep(a,b):
 global s
 assert s.count(a)==1,(s.count(a),a)
 s=s.replace(a,b)
def cut(a,b,t=''):
 global s
 i=s.index(a);j=s.index(b,i)
 s=s[:i]+t+s[j:]
def pre(a,b):rep(a,b+'\n'+a)
def put(f):Path(f).write_text(s)
