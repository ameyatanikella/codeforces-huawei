from pathlib import Path
for name in ('validation.sh','final.sh','oracle.py','measure.py','verify_orders.py','verifyfast.cpp','trace.py','paired.py','default_time.py','stats.py','fresh.py','axes.py','shift.py'):
 s=Path('../v27',name).read_text().replace('ic27','ic28').replace('v27','v28').replace('v26b','v27b').replace('27277','28288').replace('shift.py 27','shift.py 28').replace('world27','world28').replace('270910383','280996473').replace('273907','283907').replace('217139','280293')
 if name=='final.sh':s=s.replace('../v26/release_b.cpp','../v27/release_b.cpp')
 if name=='verifyfast.cpp':
  name='verify.cpp';s=s.replace('instrumented_fast.inc','instrumented.inc')
 Path(name).write_text(s)
