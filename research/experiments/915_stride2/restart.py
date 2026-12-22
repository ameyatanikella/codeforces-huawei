from pathlib import Path
import sys
from build import build,base
d=Path(__file__).parent
def restart(s,mode):
 code='''   if(N>=100&&mobility>.15*N*N){
    anneal(cur,rng,TL*FRACTION,.7);
    cur=BEST;
    // Retain the incumbent in the current orientation. Give each pass
    // its own archive and temperature feedback. Previous successful
    // replies stay available to the next pass.
    net.n=0;net.next=net.start;
    memset(dead,0,sizeof dead);
    flow=Flow{};drift=Drift{};
    filter0.boundary=-.9926;
    tide.at+=2048;
    cutoff=max(.925,cutoff);
   }
'''
 s=s.replace('   anneal(cur,rng,TL*(N<50?',code.replace('FRACTION','.58' if mode=='warm' else '.46')+'   anneal(cur,rng,TL*(N<50?')
 if mode=='warm':
  s=s.replace('mainPass?0.38:0.135','mainPass?(heat>.8?.22:.38):0.135').replace('?.962:cutoff),.7);','?.962:cutoff),N>=100&&mobility>.15*N*N?.9:.7);')
 return s
v={'twice':restart(base,'base'),'warm':restart(base,'warm'),'twinrank':restart((d/'rank.cpp').read_text(),'base')}
v['duet']=v['twice'].replace('if(N>=100&&mobility>.15*N*N){','if(N>=100&&mobility>.15*N*N&&!BEST.p.empty()&&elapsed()<TL*.35){')
build(v,sys.argv[1:])
