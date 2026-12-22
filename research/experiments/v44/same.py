"""Match expanded reference tokens, and verify a token-rename dictionary is injective."""
from pack import *
from deterministic import control
def check(code,path):
 s=Path(path).read_text()
 i=s.index('#define ');j=s.index('\n',s.rindex('#define '))+1
 mp=readrules([line.split(maxsplit=2)[1:]for line in s[i:j].splitlines()])
 q=tuple(w for t in tokens(s[j:])for w in mp.get(t,[t]))
 p=plain(code)
 assert len(q)==len(p)
 remap=dict(zip(q,p))
 assert len(set(remap.values()))==len(remap)
 assert tuple(remap[k]for k in q)==p
 assert all(x==y or (x.isidentifier()and y.isidentifier())for x,y in remap.items())
 assert tokens(s[:i])==tokens(code[:code.index('struct RNG')])
 print(path,len(q),'tokens',sum(x!=y for x,y in remap.items()),'renames')
if __name__=='__main__':
 check(base(),'versions/compact/v38_original.cpp')
 check(control(),'versions/compact/v36d.cpp')
 for path in sys.argv[1:]:
  check(Path(path.replace('.cpp','_readable.cpp')).read_text(),path)
