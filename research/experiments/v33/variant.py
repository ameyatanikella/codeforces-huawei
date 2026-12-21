from pathlib import Path
import sys,re
t=sys.argv[1];v='v33'+t.lower()
for name in ['validationfast.sh','tracefast.py','defaultfast.py','checkfast.py','oraclefast.py','verifyfast.cpp','pairedfast.py']:
 s=Path('../v27',name).read_text().replace('ic27','ic33').replace('v27b',v).replace('v26b','v27b').replace('release_b','release'+t).replace('compact_b','compact'+t).replace('instrumented_fast','instrumented'+t).replace('fast',t)
 if name=='oraclefast.py':s=re.sub('random.Random\\([0-9]+\\)','random.Random('+str(334198+ord(t))+')',s)
 Path(name.replace('fast',t)).write_text(s)
s=Path('runfull.sh').read_text().replace('v33',v).replace('ic33'+t.lower(),'ic33')
for k in ['validation','compact','release','default','check','verify','baseD']:s=s.replace(k+'.',k+t+'.')
s=s.replace('python3 default','python3 default')
Path('full'+t+'.sh').write_text(s)
