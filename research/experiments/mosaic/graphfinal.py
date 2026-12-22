from pathlib import Path
import re
for name,target in [('conflict','arcmarket'),('construct','chainmarket')]:
 s=Path('bin/mosaic/'+name+'.cpp').read_text().replace('atof(envs("TAX",".18"))','.70').replace('atof(envs("FACTOR","1"))','2.5').replace('atof(envs("TAKE",".10"))','.09')
 s=s.replace('clamp(atoi(envs("WIDTH","12")),4,24)','12').replace('atof(envs("REST",".65"))','.65')
 s=re.sub('  fprintf\\(stderr,"passes .*','',s)
 s=s.replace('Multi-Agent Collaboration Routing v38.',target+' trial.')
 d=Path('research/sources/former_names/solver_'+target+'.cpp')
 assert not d.exists() or s==d.read_text()
 d.write_text(s)
