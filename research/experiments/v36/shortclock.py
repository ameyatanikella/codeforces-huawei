exec(open("countgraph.py").read())
# Retain the original early stop for the current solver budget on all
# screen runs. Reduce the allowance slightly in ordinary production.
rep('atof(envs("ROUTE_TL","4.75"))','atof(envs("ROUTE_TL","4.69"))')
assert s.count('4.75/4.92')==2
s=s.replace('4.75/4.92','4.69/4.77')
