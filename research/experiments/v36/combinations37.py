"""Check the submission-size budget before timing a combined candidate."""
from pathlib import Path
from micro37 import compile_source
import builder
from cftrial import clock_variant
def prototype(shuttle=False,mirror=False,prices=False,suffix=False):
    env=vars(builder)
    exec(Path('v37base.py').read_text(),env)
    if shuttle:exec(Path('shuttlemake37.py').read_text()+'\nshuttle37(False)',env)
    if mirror:exec(Path('reflectmake37.py').read_text()+'\nreflect37()',env)
    if prices:
        if mirror:raise ValueError('Transpose each distinct price table before combining')
        exec(Path('pricemake37.py').read_text()+'\nprices()',env)
    if suffix:exec(Path('suffix37.py').read_text()+'\nsuffixguide()',env)
    builder.frozen({})
    clock_variant(builder.s)
    return builder.s
if __name__=='__main__':
    for flags in [(0,0,0,0),(1,0,0,0),(0,1,0,0),(0,0,1,0),(0,0,0,1),(1,1,0,0),(1,0,1,0),(0,1,0,1)]:
        x=prototype(*flags);print(*flags,end=' ')
        try:compile_source(x,10)
        except ValueError as e:
            if 'exceeds source limit' not in str(e):raise
