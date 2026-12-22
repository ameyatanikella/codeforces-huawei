from pathlib import Path
d=Path('research/experiments/arcflow')
s=Path('research/sources/former_names/solver_timeflow.cpp').read_text().replace('struct LinkHistory{',(d/'fragment.inc').read_text()+'\nstruct LinkHistory{')
a=s.index('    if(useMap&1){');b=s.index('   anneal(cur,rng,TL*',a)
s=s[:a]+'''    fragments(cur);
    if(getenv("SEEDCHECK"))return 0;
   }
'''+s[b:]
Path('research/sources/former_names/solver_fragment.cpp').write_text(s)
