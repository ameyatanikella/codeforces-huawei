from pathlib import Path
p=Path('oracleC.py').read_text()
f=p[:p.index('    for v in (')]+'''    out.write_text(' '.join(str(t+1)for t in x))
    a,c,gap,loose,tight=map(float,subprocess.check_output([base/'ceil',out],input=s,text=True).split())
    assert c==cost(x)and a+gap*B<=c+max(.01,B*1e-10)
    assert best<=tight+1e-8 and tight<=loose+1e-8
    wr.writerow([r,n,best,loose,tight])
with tempfile.TemporaryDirectory()as d,open('ceilcheck.csv','w')as f:
    wr=csv.writer(f);wr.writerow(['case','n','optimal','loose','priced'])
    src=Path(d)/'instance';out=Path(d)/'order'
    for r in range(180):check(2+r%7,r)
print('180 assignment bounds cover independent optima for n = 2..8')
'''
exec(f)
