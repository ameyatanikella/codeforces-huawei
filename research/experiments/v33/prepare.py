from pathlib import Path
for name in ['validationfast.sh','tracefast.py','defaultfast.py','checkfast.py','oraclefast.py','verifyfast.cpp']:
 s=Path('../v27',name).read_text().replace('ic27','ic33').replace('v27b','v33').replace('v26b','v27b').replace('release_b','release').replace('compact_b','compact').replace('instrumented_fast','instrumented').replace('fast','')
 if name=='verifyfast.cpp':
  s=s.replace(' int repairs=0',' long probes=0,passed=0;\n int repairs=0').replace('    int k=it%4;',Path('test.inc').read_text()+'\n    int k=it%4;').replace(' printf("conflict tests',' printf("targeted proposals %ld returned %ld\\n",probes,passed);assert(passed>0);\n printf("conflict tests')
 if name=='oraclefast.py':
  import re
  s=re.sub('random.Random\\([0-9]+\\)','random.Random(334198)',s)
 Path(name.replace('fast','')).write_text(s)
