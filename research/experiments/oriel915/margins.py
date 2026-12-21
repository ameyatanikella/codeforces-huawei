from thin import *
def margins(z=None,settings=None):
 z=z or lean()
 z=one(z,'static void mirror(State&',inc('margins')+'\nstatic void mirror(State&')
 z=z.replace('alternatives(s);makeCandidates();','alternatives(s);markets.init(s);makeCandidates();')
 z=one(z,' if(heat>.5&&N>=50)edgePrices(',''' markets.mode=atoi(envs("MODE","0"));markets.depth=atoi(envs("DP","5"));
 markets.fee=atof(envs("FEE",".43"));markets.geo=atof(envs("GEO",".18"));
 markets.blend=atof(envs("WT",".62"));markets.mix=atof(envs("MIX",".52"));markets.heat=atof(envs("CAP",".22"));
 if(heat>.5&&N>=50)edgePrices(''')
 z=one(z,'purse.fresh();\n relief.init();','if(N>=50&&(markets.mode&32))markets.init(s);purse.fresh();\n relief.init();')
 return z
if __name__=='__main__':build('margins',trial(margins()))
