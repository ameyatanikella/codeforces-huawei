"""Record compact and readable derivatives without changing any earlier release."""
import argparse,difflib,json,hashlib,re
from candidatec import ROOT,immutable
from candidate37 import E
from verified37 import sources
from cftrial import sha,read_panel

def publish(arm,version,tags,verify):
    if not re.fullmatch('v37[b-z]',version):raise ValueError(version)
    info,human,binary=sources(arm)
    assert info['packer']=='micro37'
    assert (E/(arm+'_proof.log')).read_text().rstrip().endswith('Panel candidate passed')
    assert (E/(arm+'_release.log')).read_text().rstrip().endswith('Release validation passed')
    assert tags and len(set(tags))==len(tags)
    default=False
    for t in tags:
        p,rows=read_panel(t)
        ids={a['name']:a['source_sha']for a in p['arms']}
        assert ids[arm]==info['sha256']
        assert p['baseline']=='v36d' and ids['v36d']==info['parent_sha256']
        assert all(ids[k]==sha(ROOT/'versions/compact'/(k+'.cpp'))for k in ['v20','v27b'])
        checks=[r for r in rows if r['arm']==arm]
        assert len(checks)==len(p['sources']) and all(r['status']=='OK'for r in checks)
        default |= p['mode']=='release' and len(checks)>=25
    assert default
    text=human.read_text().replace('Routing v37.','Routing '+version+'.')
    record=dict(info,version=version,panels=tags,published_source=hashlib.sha256(text.encode()).hexdigest())
    diff=''.join(difflib.unified_diff((ROOT/'research/sources/former_names/solver_v36d.cpp').read_text().splitlines(True),
                     text.splitlines(True),fromfile='solver_v36d.cpp',tofile='solver_'+version+'.cpp'))
    for path,val in [
        (E/(version+'.lock.json'),json.dumps(record,indent=2,sort_keys=True)+'\n'),
        (E/(version+'_vs_v36d.diff'),diff),
        (ROOT/'research/sources/former_names'/('solver_'+version+'.cpp'),text),
        (E/'release'/(version+'.cpp'),binary.read_bytes()),
        (ROOT/'versions/compact'/(version+'.cpp'),binary.read_bytes())]:
        immutable(path,val,verify)
    print('Verified',version,record['sha256'])
if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('name');ap.add_argument('version')
    ap.add_argument('tags',nargs='+');ap.add_argument('--verify',action='store_true')
    args=ap.parse_args()
    publish(args.name,args.version,args.tags,args.verify)
