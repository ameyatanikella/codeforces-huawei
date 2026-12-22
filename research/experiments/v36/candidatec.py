"""Create self-contained test builds and safely publish a frozen v36c.

These files use only the v27b generation path. Archived v36 and v36b are
separate immutable controls, never included in the submission.
"""
import argparse
import json
import hashlib
import re
from pathlib import Path
from cftrial import variant,sha,clock_variant,write_json
from squeeze import build
from builder import base
from pairedc import read_panel

ROOT=Path('../../..').resolve()
DEST=base/'candidatec'
ART=Path('cfstat/releases')

def immutable(out,raw,check=False):
    data=raw.encode()if isinstance(raw,str) else raw
    if out.exists():
        if out.read_bytes()!=data:raise ValueError('Unexpected source change '+str(out))
        return
    if check:raise FileNotFoundError(out)
    out.parent.mkdir(exist_ok=True,parents=True)
    with out.open('xb')as f:f.write(data)

def make(arm,check=False):
    if not re.fullmatch('[a-zA-Z0-9_]+',arm):raise ValueError(arm)
    code=variant(arm,{})
    assert 'v36c' in code and 'ROUTE_TL' in code and 'ROUTE_RNG' in code
    assert 'fprintf(stderr' not in code and 'fprintf (stderr' not in code
    extra=set(re.findall(r'(?:envs|getenv)\("([^"]+)"',code))-{'ROUTE_TL','ROUTE_RNG'}
    if extra:raise ValueError(extra)
    packed,tokens=build(code)
    clock_variant(packed)
    assert len(packed.encode())+packed.count('\n')<=65536
    readable=DEST/('readable_'+arm+'.cpp')
    small=DEST/(arm+'.cpp')
    immutable(readable,code,check);immutable(small,packed,check)
    immutable(DEST/(arm+'.map.json'),json.dumps(tokens,sort_keys=True,indent=1)+'\n',check)
    report=dict(name=arm,sha256=sha(small),readable_sha256=sha(readable),bytes=len(packed.encode()),
                lines=packed.count('\n'),crlf=len(packed.encode())+packed.count('\n'),
                base_sha256=sha(ROOT/'versions/compact/v27b.cpp'),base_source=sha(ROOT/'research/sources/former_names/solver_v27b.cpp'))
    immutable(ART/(arm+'.json'),json.dumps(report,indent=2,sort_keys=True)+'\n',check)
    print(arm,report['crlf'],report['sha256'])
    return report,readable,small

def publish(arm,tags,check=False):
    meta,readable,small=make(arm,check)
    if tags:
        for tag in tags:
            p,rows=read_panel(tag)
            field={d['name']:d['source_sha']for d in p['arms']}
            assert field[arm]==meta['sha256']
            for ctrl in ['v20','v27b','v36','v36b']:
                assert field[ctrl]==sha(ROOT/'versions/compact'/(ctrl+'.cpp'))
            matched=[r for r in rows if r['arm']==arm]
            assert len(matched)==len(p['sources']) and all(r['status']=='OK'for r in matched)
    if check:
        from identity36c import REFERENCE,verify_release
        immutable(REFERENCE,small.read_bytes(),check)
        print('Verified launch source, extra spaces in working copy:',verify_release())
    else:
        immutable(ROOT/'versions/compact/v36c.cpp',small.read_bytes(),check)
    immutable(ROOT/'research/sources/former_names/solver_v36c.cpp',readable.read_bytes(),check)
    immutable(Path('v36c.lock.json'),json.dumps(dict(meta,comparisons=tags),sort_keys=True,indent=2)+'\n',check)
    print('v36c compact and readable match the recorded candidate.')

if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('arms',nargs='*')
    ap.add_argument('--publish')
    ap.add_argument('--verify',action='store_true')
    ap.add_argument('--runs',nargs='+')
    a=ap.parse_args()
    if a.publish:publish(a.publish,a.runs or [],a.verify)
    elif a.arms:
        for arm in a.arms:make(arm,a.verify)
    elif a.verify:
        meta=json.loads(Path('v36c.lock.json').read_text())
        publish(meta['name'],meta['comparisons'],True)
    else:ap.error('Specify build names or --verify')
