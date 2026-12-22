"""Contract tests for v36d comparisons, including historical panels that lack v36d."""
import sys,os,contextlib,io
from pathlib import Path
from cftrial import read_panel,sha
from cfbench.reference import with_reference,common_reference
from cfbench.effects import measure
from cfbench.runner import stats
root=Path('../../..')
ref=sha(root/'versions/compact/v36d.cpp')
assert ref=='34be5b0d98f0be161b0d23dfd6b985b94bd02af52e39f978e5930240fbd3a372'
assert with_reference(['v37'])==(['v36d','v37'],'v36d')
assert with_reference(['v36d','v37'])==(['v36d','v37'],'v36d')
assert with_reference(['release/v36d.cpp','v37'])==(['release/v36d.cpp','v37'],'v36d')
assert with_reference(['v37'],'v27b')==(['v37'],'v27b')
assert common_reference([{'v27b','v36d','v37'},{'v36d','v27b'}])=='v36d'
assert common_reference([{'v36d','v27b'},{'v20','v27b'}])=='v27b'
try:common_reference([{'v27b'}],'v36d')
except ValueError:pass
else:raise AssertionError('Missing requested release')
z=[]
for tag in ('confirm371','confirm372'):
    p,r=read_panel(tag)
    assert {x['name']:x['source_sha']for x in p['arms']}['v36d']==ref
    z.append((tag,p,r))
    out=io.StringIO()
    with contextlib.redirect_stdout(out):stats(r,'v36d')
    baseline=[x for x in out.getvalue().splitlines()if x.startswith('v36d ')][0]
    assert '+0.00000' in baseline and '0/0/100'in baseline
s,_=measure(z,'v37','v36d')
assert round(s['per25']['delta'],4)==-.0459 and s['WLT']==[81,74,45]
print('Confirmed exact v36d source, automatic reference, duplicate suppression, fallback, override, matching and 200 paired cases')
