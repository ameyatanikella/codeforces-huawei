# Ablation build: ABL bitmask turns compass add-ons off one at a time.
import sys
s=open('research/sources/former_names/solver_compass.cpp').read()
def rep(a,b):
 global s
 assert s.count(a)==1,a
 s=s.replace(a,b)
rep('static vector<char>IN;','static int ABL;\nstatic vector<char>IN;')
rep('RNG rng(strtoull(','ABL=atoi(envs("ABL","0"));\n RNG rng(strtoull(')
rep('if(soft&&frac>=reflect&&','if(!(ABL&1)&&soft&&frac>=reflect&&')
rep('if(soft&&frac>=archStart&&','if(!(ABL&2)&&soft&&frac>=archStart&&')
rep('if(frac>=startLag)ratio*=','if(!(ABL&4)&&frac>=startLag)ratio*=')
rep('else exactWindowDP(cur,','else if(!(ABL&8))exactWindowDP(cur,')
rep('    buildNetEdges();','    if(!(ABL&16))buildNetEdges();')
rep('else if(price<2.5&&elapsed()<stop)','else if(!(ABL&32)&&price<2.5&&elapsed()<stop)')
rep('if(fullCost(p)>B)costPrice=min(32.,costPrice*1.35);','if(ABL&64){if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);}else if(fullCost(p)>B)costPrice=min(32.,costPrice*1.35);')
rep('double cutoff=N>=150&&','double cutoff=!(ABL&128)&&N>=150&&')
rep('if(net.n&&BEST_F>preBF+1e-12&&','if(!(ABL&256)&&net.n&&BEST_F>preBF+1e-12&&')
open(sys.argv[1],'w').write(s)
