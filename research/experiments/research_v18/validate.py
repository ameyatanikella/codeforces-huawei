from pathlib import Path
import csv,subprocess as sp,os,tempfile
import gen_param as gen
with tempfile.TemporaryDirectory() as t,open('checks.csv','w') as f:
    d=Path(t)
    group=sorted(Path('../ex').glob('*.in'))+sorted(Path('../tests').glob('*.in'))+sorted(Path('fresh/hard').glob('*.in'))[::4]+sorted(Path('fresh/fp').glob('*.in'))[::6]
    for i,n in enumerate([1,2,3,7,10,11,19,20,31,50,97,99,100,101,125,200,288,301,400,486,500,500,500]):
        p=gen.parse([]);p.update(edges=[0,.33,2,3,10][i%5],win=[0,.02,.25,.5,1][(i//2)%5],slack=[1,1.05,1.5][i%3],plant=[0,.6][i%2])
        if i==20:p.update(edges=10,win=.5,omax=50000,pin=10000,pout=10000)
        z=d/f'case{i}_{n}.in';z.write_text(gen.make(n,str(458170+i),p));group.append(z)
    w=csv.writer(f);w.writerow(['name','solver','points'])
    for exe in ['safe','solver_v18_submit']:
        for p in group:
            dest=d/'route'
            with p.open('rb') as inp,dest.open('wb') as out:
                sp.run(['./'+exe],stdin=inp,stdout=out,check=True,env=dict(os.environ,ROUTE_TL='0.3' if p.parent.name in ['hard','fp'] else '0.08',UBSAN_OPTIONS='halt_on_error=1'),timeout=12)
            r=sp.check_output(['./score',p,dest],text=True)
            assert 'valid: yes' in r
            w.writerow([p.name,exe,r.split('points: ')[1].strip()]);f.flush()
    print(len(group),'checks each')
