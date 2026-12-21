from pathlib import Path
exec(Path('build6.py').read_text().split("\nPath('lab.cpp')")[0])
insert('static void edgePrices(',Path('bundle.inc').read_text())
rep(' edgePrices(1.0/QG_EST);',' pen0=atof(envs("PEN",".37"));pen1=atof(envs("P2",".02"));if(pen0||pen1)bundle();edgePrices(1.0/QG_EST);')
rep('sv(u,v)*t-.002*rv(u,v):-1e9;', 'sv(u,v)*t-.002*rv(u,v)-pen0*charge[u][v]:-1e9;')
rep('double value=join-gammaX','double value=join-pen1*charge[u][v]-gammaX')
rep('  double scale=', '  double scale=') if False else None
s=s.replace('envs("LIVE","1")','envs("LIVE",".77")').replace('envs("KEEP","1.2")','envs("KEEP","1.35")').replace('envs("TERM",".6")','envs("TERM",".87")')
Path('lab.cpp').write_text(s)
