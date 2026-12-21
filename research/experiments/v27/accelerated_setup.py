from pathlib import Path
p=Path
s=p('validation.sh').read_text().replace('python3 pack.py','python3 packfast.py').replace('python3 trace.py','python3 tracefast.py').replace('verify.cpp','verifyfast.cpp').replace('check.log','checkfast.log').replace('/verify ','/verifyfast ').replace('release compact','release_b compact_b').replace('release|compact','release_b|compact_b').replace('release.body','release_b.body').replace('compact.body','compact_b.body').replace('assembly.log','assemblyfast.log').replace('compact.cpp','compact_b.cpp').replace('/ic27/v27\n','/ic27/v27b\n').replace('smoke.csv','smokefast.csv').replace('python3 oracle.py | tee oracle.log','python3 oraclefast.py | tee oraclefast.log')
p('validationfast.sh').write_text(s)
p('tracefast.py').write_text(p('trace.py').read_text().replace('release.cpp','release_b.cpp').replace('instrumented.inc','instrumented_fast.inc'))
p('verifyfast.cpp').write_text(p('verify.cpp').read_text().replace('instrumented.inc','instrumented_fast.inc'))
p('oraclefast.py').write_text(p('oracle.py').read_text().replace("'v27'","'v27b'").replace('oracle.csv','oraclefast.csv'))
p('defaultfast.py').write_text(p('default_time.py').read_text().replace("'v27'","'v27b'").replace('standard_restart.csv','standardfast.csv').replace("'orders'","'ordersfast'"))
p('checkfast.py').write_text(p('verify_orders.py').read_text().replace('v27','v27b').replace('standard.csv','standardfast.csv').replace("'orders'","'ordersfast'"))
