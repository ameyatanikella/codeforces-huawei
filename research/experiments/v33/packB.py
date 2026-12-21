from pathlib import Path
import re
exec(open('b8.py').read().rsplit('put()',1)[0])
params={'MIX':'.45','SPAN':'.04','DEC':'.5','SHIFT':'1'}
s=re.sub(r'at(?:of|oi)\(envs\("([A-Z0-9]+)","([0-9.]+)"\)\)',lambda m:params.get(m[1],m[2]),s)
rep('Routing v27b.', 'Routing v33b.')
pre(' int oldpos[505];double emaM=-1,anchor=0.;',''' // Estimate typical displacement per changed link during warmup.
 // Capping displacement stops one long jump dominating the estimate.''')
pre('    double distance=double(movement)/max(1.,cap*goal);','''    // Compare position movement with the target for changed links.
    // This feedback only adjusts search temperature, never the score.''')
put('releaseB.cpp')
exec(Path('fit.py').read_text().replace('compact.cpp','compactB.cpp'))
