"""Build the independent v37 candidate from the exact v36d readable file."""
from pathlib import Path
import json,hashlib,sys,re,argparse,difflib
from cftrial import variant,clock_variant,sha
from candidatec import ROOT,immutable,base
from squeeze import build
from pairedc import read_panel
E=Path('../v37')
D=base/'v37'
def assemble(name,verify=False):
    if not re.fullmatch(r'[a-z][a-z0-9_]+',name):raise ValueError(name)
    raw=variant(name,{})
    assert 'Routing v37.' in raw and 'struct Pivot{'in raw
    assert 'fprintf(stderr'not in raw and 'ROUTE_TEST'not in raw
    assert set(re.findall(r'(?:envs|getenv)\("([A-Z0-9_]+)"',raw))=={'ROUTE_TL','ROUTE_RNG'}
    assert raw.count('4.75/4.80')==2
    packed,index=build(raw)
    clock_variant(packed)
    assert packed.isascii()
    readable=D/('readable_'+name+'.cpp')
    submit=D/(name+'.cpp')
    immutable(readable,raw,verify)
    immutable(submit,packed,verify)
    immutable(D/(name+'.map.json'),json.dumps(index,indent=1,sort_keys=True)+'\n',verify)
    record=dict(arm=name,bytes=len(packed.encode()),lines=packed.count('\n'),
        crlf=len(packed.encode())+packed.count('\n'),sha256=sha(submit),
        readable_sha256=sha(readable),parent='v36d',
        parent_sha256=sha(ROOT/'versions/compact/v36d.cpp'),parent_source=sha(ROOT/'research/sources/former_names/solver_v36d.cpp'))
    assert record['crlf']<=65536
    immutable(E/'records'/(name+'.json'),json.dumps(record,indent=2,sort_keys=True)+'\n',verify)
    print(name,record['crlf'],record['sha256'])
    return record,readable,submit

def publish(name,version,tags,verify):
    info,src,packed=assemble(name,True)
    if not re.fullmatch('v37[a-z]?',version):raise ValueError(version)
    assert 'ContactList'in src.read_text() and 'bool meet('in src.read_text()
    assert 'Validated 5880 meetings' in (E/(name+'_proof.log')).read_text()
    assert 'Release validation passed' in (E/(name+'_release.log')).read_text()
    for tag in tags:
        plan,results=read_panel(tag)
        hm={a['name']:a['source_sha']for a in plan['arms']}
        assert hm[name]==info['sha256'] and hm['v36d']==info['parent_sha256']
        assert all(hm[k]==sha(ROOT/'versions/compact'/(k+'.cpp'))for k in ['v20','v27b'])
        track=[r for r in results if r['arm']==name]
        assert len(track)==len(plan['sources']) and all(r['status']=='OK'for r in track)
    raw=src.read_text().replace('Routing v37.','Routing '+version+'.')
    record=dict(info,version=version,panels=tags,published_source=hashlib.sha256(raw.encode()).hexdigest())
    diff=''.join(difflib.unified_diff((ROOT/'research/sources/former_names/solver_v36d.cpp').read_text().splitlines(True),
                     raw.splitlines(True),fromfile='solver_v36d.cpp',tofile='solver_'+version+'.cpp'))
    assert len(tags)>0
    for path,val in [
        (E/(version+'.lock.json'),json.dumps(record,indent=2,sort_keys=True)+'\n'),
        (E/(version+'_vs_v36d.diff'),diff),
        (ROOT/'research/sources/former_names'/('solver_'+version+'.cpp'),raw),
        (E/'release'/(version+'.cpp'),packed.read_bytes()),
        (ROOT/'versions/compact'/(version+'.cpp'),packed.read_bytes())]:
        immutable(path,val,verify)
    print('Verified',version,info['sha256'])
if __name__=='__main__':
    ap=argparse.ArgumentParser();ap.add_argument('names',nargs='+');ap.add_argument('--publish')
    ap.add_argument('--tags',nargs='+');ap.add_argument('--verify',action='store_true');args=ap.parse_args()
    if args.publish:
        assert len(args.names)==1
        publish(args.names[0],args.publish,args.tags,args.verify)
    else:
        for name in args.names:assemble(name,args.verify)
