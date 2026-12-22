from pathlib import Path
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace('static bool retried;', '''static int retries,scheme;
static double jitterR;
static RNG twist(235893);
static bool retried;''').replace('if(depth==prevDepth)retried=false;', 'if(depth==prevDepth)retries=scheme==2?3:1;')
s=s.replace('const bool branch=depth&&!retried;', 'const bool branch=depth&&retries;').replace('if(backup.b&&!retried){\n    retried=true;', 'if(backup.b&&retries){\n    --retries;')
s=s.replace('    gain+=min(ceiling,weightR*opt);','''    gain+=min(ceiling,weightR*opt);
    // Break deterministic ties between reconnections, including narrow near-ties.
    if(depth&&jitterR)gain-=jitterR*(twist.next()>>48);''')
s=s.replace(' scan=2;term=.6;', ' scheme=atoi(envs("MODE","1"));scan=2;term=.6;')
s=s.replace('  extension=recovery/invT;', '''  extension=recovery/invT;
  if(fraction>=origin){
   bool late=fraction>.57;
   layers=late?16:8;
   extension*=late?(scheme==3?2.4:1.6):1.12;
   jitterR=(scheme==3?.26:.14)*scal/65536;
   if(scheme==4)jitterR=0;
  }''')
s=s.replace('    double grant=coin*(lose+fraction*fraction*ramp);','''    double grant=coin*(lose+fraction*fraction*ramp);
    if(scheme==3&&fraction>.55)grant+=.26*scal;''')
Path('bin/crest914/deep.cpp').write_text(s)
