from pathlib import Path
import csv,statistics as st
d=Path(__file__).parent
a=[]
for f in Path('bin/stride/diagwalk').glob('*.log'):
 r=list(map(int,f.read_text().split()))
 assert len(r)==11
 a.append([f.stem,*r])
assert len(a)==200
with (d/'repairs.csv').open('w',newline='')as f:
 w=csv.writer(f)
 w.writerow('case_seed_solver turns moved_cells with_penalty iterations accepted repairs entries commitments max_trials expanded closed'.split())
 w.writerows(sorted(a))
large=[r for r in a if r[1]]
print(len(large),'nonempty',*[round(st.mean(x))for x in zip(*(v[1:]for v in large))])
