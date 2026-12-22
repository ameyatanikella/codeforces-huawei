from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
r=Path('research/sources/former_names/solver_riptide.cpp').read_text()
if name in ['crosswind','gyre']:
 i=r.index('   double elapsedFrac=')
 j=r.index('   if(soft&&frac>=reflect',i)
 s=s.replace('   double frac=(t-start)*invDur;fraction=frac;',r[i:j]).replace(' double reflect=.45;', ' double reflect=.45;double burden=0,phase=0;')
 s=s.replace('pressure=scale*.075*.25*control*pow(2.0/.075,u*u);','pressure=scale*.075*.25*control*pow(2.0/.075,u*u)*clamp(1.+phase*9,.66,1.75);')
if name in ['gyre','marlin']:
 r=Path('research/sources/former_names/solver_sargasso.cpp').read_text()
 i=r.index('// Project the joint')
 j=r.index('static void makeCandidates()',i)
 s=s[:s.index('static void alternatives(')]+r[i:j]+s[s.index('static void makeCandidates()'):]
if name=='squall':
 s=s.replace('wave=.34','wave=.24').replace('frac+.036','frac+.019').replace('frac+.007','frac+.009').replace('1.8e6/invT','2.6e6/invT').replace('pivotRng.range(10)','pivotRng.range(6)').replace('trust[a]<8','trust[a]<6')
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
