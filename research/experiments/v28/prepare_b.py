from pathlib import Path
p=Path
s=p('verify.cpp').read_text().replace('instrumented.inc','instrumented_b.inc')
s=s.replace(' int repairs=0',' int crossChecks=0,withChild=0,reconnections=0;\n int repairs=0')
s=s.replace('   for(int K:{',p('cross_test.inc').read_text()+'   for(int K:{')
s=s.replace(' printf("geometry', ' printf("cross tests %d with child %d reconnections %d\\n",crossChecks,withChild,reconnections);assert(withChild);\n printf("geometry')
p('verify_b.cpp').write_text(s)
p('trace_b.py').write_text(p('trace.py').read_text().replace('release.cpp','release_b.cpp').replace('instrumented.inc','instrumented_b.inc'))
s=p('validation.sh').read_text()
s=s[:s.index('python3 pack_h.py')]+s[s.index('python3 pack.py'):]
s=s.replace('python3 pack.py','python3 pack_merger.py').replace('python3 trace.py','python3 trace_b.py').replace('verify.cpp','verify_b.cpp').replace('/ic28/verify','/ic28/verify_b').replace('check.log','check_b.log').replace('release compact','release_b compact_b').replace('release|compact','release_b|compact_b').replace('release.body','release_b.body').replace('compact.body','compact_b.body').replace('compact.cpp','compact_b.cpp').replace('assembly.log','assembly_b.log').replace('ic28/v28\n','ic28/v28b\n').replace('smoke.csv','smoke_b.csv').replace('python3 oracle.py | tee oracle.log','python3 oracle_b.py | tee oracle_b.log')
p('validation_b.sh').write_text(s)
p('oracle_b.py').write_text(p('oracle.py').read_text().replace("'v28'","'v28b'").replace("oracle.csv","oracle_b.csv"))
p('default_b.py').write_text(p('default_time.py').read_text().replace("'v28'","'v28b'").replace('standard_restart.csv','standard_b.csv').replace("'orders'","'orders_b'"))
p('verify_b.py').write_text(p('verify_orders.py').read_text().replace('v28','v28b').replace('standard.csv','standard_b.csv').replace("'orders'","'orders_b'"))
p('paired_b.py').write_text(p('paired.py').read_text().replace("'v28'","'v28b'"))
