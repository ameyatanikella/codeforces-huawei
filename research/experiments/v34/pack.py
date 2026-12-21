"""Build from the readable v27b release. Remove experimental arms and knobs."""
from pathlib import Path
import re
exec(Path('new.py').read_text().rsplit("Path('new.cpp')",1)[0])
s=s.replace('Routing v27b.','Routing v34.')
i=s.index('    double w=res[x]+bid[y]-sv(x,y)*z.invQG')
j=s.index('    rank[j-1]',i)
s=s[:i]+'''    // Select persistent joins by age, with a little random tie breaking.
'''+s[j:]
s=s.replace('-(w+scale*(.04*aging[x]+.07*rng.uni()))','-scale*(.04*aging[x]+.07*rng.uni())')
s=s.replace(',variantM=atoi(envs("MODE","4"))','')
params=dict(PEN='.09',PART='.25',RATE='.06')
s=re.sub(r'at(?:oi|of)\(envs\("([A-Z]+)","([.0-9]+)"\)\)',lambda m:params.get(m[1],m[2]),s)
assert all('ROUTE_' in l or 'envs(const' in l or 'LOG' in l for l in s.splitlines()if 'envs("'in l)
s=s.replace('   SR[x*N+y]+=d*(1<<17);','''   // The largest marked risk is 1350 milli-units. The two tables
   // encode the same quantity, with different bit offsets.
   SR[x*N+y]+=d*(1<<17);''')
s=s.replace('   coin+=allowance-share*coin;', '''   // Give the delayed threshold a quarter of the acceptance budget.
   // The stored best always uses the original unmarked objective.
   coin+=allowance-share*coin;''')
s=s.replace('  if(debt)surcharge(s,false);','''  // Restore both risk tables even when interrupted mid-epoch.
  if(debt)surcharge(s,false);''')
Path('release.cpp').write_text(s)
exec(Path('fit.py').read_text())
