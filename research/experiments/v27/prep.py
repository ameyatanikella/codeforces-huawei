from pathlib import Path
for name in ('validation.sh','final.sh','oracle.py','measure.py','verify_orders.py','verify.cpp','trace.py','paired.py','default_time.py','stats.py','fresh.py','axes.py','shift.py'):
 s=Path('../v26',name).read_text().replace('ic26','ic27').replace('v26','v27').replace('v25','v26b').replace('26266','27277').replace('shift.py 26','shift.py 27').replace('world26','world27').replace('260320473','270910383').replace('263907','273907').replace('517383','217139')
 if name=='oracle.py':s=s[:s.index("        if (base/'cuts')")]+s[s.index('        y=tuple'):]
 if name=='validation.sh':
  s=s[:s.index('python3 two.py')]+s[s.index('python3 oracle.py'):]
  s=s.replace('g++ -std=c++20 -Wall -DMOCK_WIN','g++ -std=c++17 -Wall -fsyntax-only compact.cpp\ng++ -std=c++23 -Wall -fsyntax-only compact.cpp\ng++ -std=c++20 -Wall -DMOCK_WIN')
 if name=='final.sh':s=s.replace('../v26b/release.cpp','../v26/release_b.cpp')
 if name=='verify.cpp':s=s.replace('bool accepted=chainStep(', 'bool accepted=!barrier&&chainStep(')
 Path(name).write_text(s)
