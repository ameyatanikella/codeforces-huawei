from pathlib import Path
exec(Path('build10.py').read_text().split("Path('lab.cpp')")[0])
s=s.replace(' int hit=0;',''' const double tax=atof(envs("TAX","1")),discount=atof(envs("DIS",".66"));
 int hit=0,prior=0;''')
s=s.replace('double rate=(accepted-last)/8192.0;', '''double rate=(accepted-last-tax*(hit-prior))/(8192.0*(1.-tax*capH/16));
    prior=hit;''')
s=s.replace('double coin=rng.uni();','double coin=rng.uni();if(via)coin=pow(coin,discount);')
s=s.replace('if(!(d>=0)&&!(rng.uni()<fastAccept(d*invT)))continue;', 'if(!(d>=0)&&!(rng.uni()<fastAccept(d*invT/(via?discount:1))))continue;')
Path('lab.cpp').write_text(s)
