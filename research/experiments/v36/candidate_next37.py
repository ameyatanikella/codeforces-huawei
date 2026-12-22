"""Verify new v36d-based candidates using a more concise token layout."""
from pathlib import Path
import json,hashlib,sys,re,argparse,difflib
from cftrial import variant,clock_variant,sha
from candidatec import ROOT,immutable,base
from micro37 import compile_source
from candidate37 import D,E
def make(arm,check=False):
    if not re.fullmatch('[a-z][a-z0-9_]*37[a-z0-9_]*',arm):raise ValueError('invalid code')
    raw=variant(arm,{})
    assert 'Routing v37.'in raw and 'struct Pivot{'in raw
    assert 'fprintf(stderr' not in raw and 'ROUTE_TEST' not in raw
    assert set(re.findall(r'(?:envs|getenv)\("([A-Z0-9_]+)"',raw))=={'ROUTE_TL','ROUTE_RNG'}
    assert raw.count('4.75/4.80')==2
    packed,index=compile_source(raw)
    assert packed.isascii()
    clock_variant(packed)
    assert len(packed)+packed.count('\n')<=65536
    readable=D/('readable_'+arm+'.cpp')
    compact=D/(arm+'.cpp')
    immutable(readable,raw,check)
    immutable(compact,packed,check)
    immutable(D/(arm+'.map.json'),json.dumps(index,sort_keys=True,indent=1)+'\n',check)
    h=dict(arm=arm,sha256=sha(compact),readable_sha256=sha(readable),bytes=len(packed),lines=packed.count('\n'),
        crlf=len(packed)+packed.count('\n'),parent='v36d',parent_sha256=sha(ROOT/'versions/compact/v36d.cpp'),
        parent_source=sha(ROOT/'research/sources/former_names/solver_v36d.cpp'),packer='micro37')
    immutable(E/'records'/(arm+'.json'),json.dumps(h,indent=2,sort_keys=True)+'\n',check)
    print('Verified' if check else 'Created',arm,h['crlf'],h['sha256'])
    return h,readable,compact
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('names',nargs='+');p.add_argument('--verify',action='store_true')
    a=p.parse_args()
    for n in a.names:make(n,a.verify)
