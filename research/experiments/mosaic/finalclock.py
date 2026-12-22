from pathlib import Path
import re,sys
src,target,*settings=sys.argv[1:]
s=Path('bin/mosaic/'+src+'.cpp').read_text()
vals=dict(p.split('=') for p in settings)
s=re.sub(r'(?:atoi|atof)\(envs\("([A-Z]+)","([^"]+)"\)\)',lambda m:vals.get(m[1],m[2])if m[1]!='ROUTE_TL' else m[0],s)
s=re.sub('  fprintf\\(stderr,"timed .*','',s)
s=s.replace('Multi-Agent Collaboration Routing v38.',target+' experimental solver.')
dest=Path('research/sources/former_names/solver_'+target+'.cpp')
assert not dest.exists() or s==dest.read_text()
dest.write_text(s)
