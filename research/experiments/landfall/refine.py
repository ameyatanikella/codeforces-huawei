from build import *
p=(d/'ice.inc').read_text().replace('x<=-unit','x<=-scal*3').replace('extension=unit;','extension=3*unit;').replace('  tick++;','  tick++;')
p=p.replace('   if(!quick(s,r,m))continue;','''   // Probe substitutions and restore a connection at the weak end.
   if(!quick(s,r,m))continue;''')
z=(d/'icetest.py').read_text()
z=z.replace("(d/'ice.inc').read_text()",repr(p)).replace("save('icebench'","save('glacierbench'")
exec(z)
