exec(open("mixcost.py").read())
exec(open('market_graph.py').read().split('\n',1)[1])
for a,b in {'LIST':'15','DUAL':'.72','METRIC':'.22','WEIGHT':'0','BASE':'.91'}.items():
 q=re.findall(r'envs\("'+a+r'","[^"]+"\)',s)
 assert len(q)==1
 rep(q[0],'envs("'+a+'","'+b+'")')
