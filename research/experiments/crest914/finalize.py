from pathlib import Path
import sys,subprocess as sp
b=Path('bin/crest914')
name=sys.argv[1]
if name=='echo914':
 s=(b/'echo.cpp').read_text()
 s=s.replace('// Retain a population of high scoring legal paths and track incumbent arcs.', '''// Track the incumbent successor and a weighted vote over recent successors.
// These hints affect proposals only. A repair still needs its unmodified score.''')
 s=s.replace('support[505],scheme0;', 'support[505];').replace(' scheme0=atoi(envs("MODE","1"));','').replace('scheme0!=1&&depth','depth').replace('(scheme0==2?.065:scheme0==3?-.052:.16)', '.065')
elif name.startswith('credit'):
 s=(b/'learn.cpp').read_text()
 s=s.replace(' int arm=atoi(envs("MODE","1"));','').replace('arm==1?.07:arm==2?.22:.38',['','.07','.22','.38'][int(name[-1])])
else:raise ValueError
(b/(name+'.cpp')).write_text(s)
sp.run(['python3','research/experiments/crest914/release.py',name],check=True)
