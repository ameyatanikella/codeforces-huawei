from pathlib import Path
import os,sys,re,hashlib
base=Path(os.environ['D'])
src=Path('../../sources/former_names/solver_v27b.cpp').read_text()
assert hashlib.sha256(src.encode()).hexdigest()=='d3a1a7fb0d2d1ee248dc8d60d9c9c318a68ca76b0af3cf3f747b463a5e8cb948'
assert hashlib.sha256(Path('../../../versions/compact/v27b.cpp').read_bytes()).hexdigest()=='66c74df49b1ba1849849edf0d4072f4781de6dc8e3dec2275925a958c9940a1d'
s=src
def rep(a,b):
 global s
 assert s.count(a)==1,(a,s.count(a))
 s=s.replace(a,b)
def cut(a,b,t=''):
 global s
 i=s.index(a);s=s[:i]+t+s[s.index(b,i):]
def add(a,b):rep(a,b+'\n'+a)
def inc(name):return Path(name+'.inc').read_text()
def frozen(keys):
 global s
 s=re.sub(r'at(?:oi|of)\(envs\("([A-Z0-9_]+)","([0-9e.\-]+)"\)\)',lambda m:m[0] if m[1].startswith('ROUTE_') else str(keys.get(m[1],m[2])),s)
def simplify():
 # Remove only post-search operators. Budget repair uses frontierSearch and mergeChains.
 cut('static void assignFragments','static void frontierSearch')
 cut('static void reinsertK','static void exactBudget')
 cut('   const double maomStop','  State s=BEST.p.empty()', '  }\n')
def make(name):
 global s
 s=src
 exec(Path(name+'.py').read_text(),globals())
 (base/(name+'.cpp')).write_text(s)
if __name__=='__main__':
 for opt in sys.argv[1:]:make(opt)
