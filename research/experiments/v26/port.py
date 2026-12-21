from pathlib import Path
for f in 'validation.sh oracle.py measure.py verify_orders.py verify.cpp trace.py final.sh replay.sh replaycheck.sh archive.py paired.py'.split():
 s=Path('../v25',f).read_text().replace('ic25','ic26').replace('v25','v26').replace('v24','v25').replace('c++23','c++20').replace('25255','26266').replace('world25','world26').replace('shift.py 25','shift.py 26')
 s='\n'.join(l for l in s.splitlines() if not any(t in l for t in ['legacy24','python3 lang.py','python3 comparison.py','python3 transfer.py','python3 component.py']))+'\n'
 if f=='archive.py':
  s=s.replace('==100','==75').replace("files=set()","files={exp/'posted.txt'}")
  s=s.replace("research/experiments/v25/confirm.csv research/experiments/v25/release.cpp","research/experiments/v25/confirm.csv research/experiments/v25/release.cpp")
 if f=='oracle.py':
  s=s.replace('516755','263907').replace("        y=tuple",'''        if (base/'cuts').is_file() and n>1:
            subprocess.run([base/'cuts',out],input=s,text=True,capture_output=True,check=True)
        y=tuple''')
 Path(f).write_text(s)
Path('default_time.py').write_text(Path('../v24/default_time.py').read_text().replace("['v20','v23','v24']","['v20','v25','v26']"))
