from pathlib import Path
from shrink import compact
s=Path('candidate.cpp').read_text()
bound=Path('rank.inc').read_text().replace('static double paid[505][505],lambda1,lambda2;','static double paid[505][505];').replace(' lambda1=atof(envs("X","1"));lambda2=atof(envs("Y","1"));','')
s=s.replace('static void edgePrices(',bound+'\nstatic void edgePrices(')
s=s.replace(' edgePrices(1.0/QG_EST);',' initBound();edgePrices(1.0/QG_EST);')
s=s.replace('sv(u,v)*t-.002*rv(u,v):-1e9;','sv(u,v)*t-.002*rv(u,v)-.3*paid[u][v]:-1e9;')
s=s.replace('double maxRowS=0;', 'double maxRowS=0;')
Path('rank.cpp').write_text(s)
c=compact(s)
print('rank size',len(c),len(c)+c.count('\n'))
