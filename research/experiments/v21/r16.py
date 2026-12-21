from pathlib import Path
s=Path('candidate.cpp').read_text()
s=s.replace('static void edgePrices(',Path('rank.inc').read_text()+'\nstatic void edgePrices(')
s=s.replace(' edgePrices(1.0/QG_EST);',' initBound();edgePrices(1.0/QG_EST);')
s=s.replace('sv(u,v)*t-.002*rv(u,v):-1e9;','sv(u,v)*t-.002*rv(u,v)-lambda1*paid[u][v]:-1e9;')
s=s.replace('double value=join-gammaX*forgone','double value=join-lambda2*paid[u][v]-gammaX*forgone')
s=s.replace(' const int local=1;', ' const int local=1;double skew=atof(envs("SKEW","0"));')
s=s.replace('price=1.0+initprice*extra','price=1.0+skew*(1-frac)+initprice*extra')
Path('lab.cpp').write_text(s)
