from pathlib import Path
exec(Path('build11.py').read_text().split("\nPath('lab.cpp')")[0])
exec(Path('trim.py').read_text())
insert('static void edgePrices(',Path('slot.inc').read_text())
rep(' edgePrices(1.0/QG_EST);',' toll=atof(envs("TOLL",".35"));slotPrices();edgePrices(1.0/QG_EST);')
rep('sv(u,v)*t-.002*rv(u,v):-1e9;','sv(u,v)*t-.002*rv(u,v)-toll*tax[u][v]:-1e9;')
rep('static void rerank(', '''static double rent;
static void rerank(''')
rep('  double value=join-gammaX','  double value=join-rent*tax[u][v]-gammaX')
insert(' const bool adapt=', ' rent=atof(envs("TAX",".05"));')
s=s.replace('envs("ACT","5")','envs("ACT","2")').replace('envs("RARE","12")','envs("RARE","10")').replace('envs("PR",".09")','envs("PR",".06")').replace('envs("CHANCE","8")','envs("CHANCE","4")').replace('envs("CUT",".932")','envs("CUT",".922")')
Path('lab.cpp').write_text(s)
