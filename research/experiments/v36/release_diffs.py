"""Small textual deltas between readable submissions with portable, reproducible headers."""
from pathlib import Path
from difflib import unified_diff
import hashlib,json,sys

def store(p,b):
    if p.exists():
        assert p.read_bytes()==b, p
    else:p.write_bytes(b)

def make(current,refs):
    lock=json.loads(Path(current+'.lock.json').read_text())
    z=Path('release',current+'.cpp').read_bytes()
    assert len(z)+z.count(b'\n')==lock['crlf']<=65536 and hashlib.sha256(z).hexdigest()==lock['sha256']
    def read(a):
        name='research/sources/former_names/solver_'+a+'.cpp'
        return name,(Path('../../..')/name).read_bytes()
    name,s=read(current)
    assert hashlib.sha256(s).hexdigest()==lock.get('published_source',lock['readable_sha256'])
    for ref in refs:
        old,p=read(ref)
        delta=unified_diff(p.decode().splitlines(keepends=True),s.decode().splitlines(keepends=True),'a/'+old,'b/'+name)
        body=(''.join(delta)).encode()
        filename=Path('release',current+'_vs_'+ref+'.diff')
        store(filename,body)
        print(filename,len(body),hashlib.sha256(body).hexdigest())

if __name__=='__main__':
    if len(sys.argv)>1:make(sys.argv[1],sys.argv[2:])
    else:
        make('v36c',['v27b','v36b'])
        make('v36d',['v27b','v36c'])
