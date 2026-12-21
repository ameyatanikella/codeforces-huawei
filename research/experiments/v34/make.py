from pathlib import Path
def load(k):return Path(k+'.inc').read_text()
def edit(x,y):
 global s
 assert s.count(x)==1,x
 s=s.replace(x,y)
def pre(x,y):edit(x,y+'\n'+x)
s=Path('base.cpp').read_text()
