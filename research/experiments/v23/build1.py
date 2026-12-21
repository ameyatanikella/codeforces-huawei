from pathlib import Path
s=Path('base.cpp').read_text()
def rep(a,b):
 global s
 assert a in s,a
 s=s.replace(a,b)
rep('static void polish(',Path('worm.inc').read_text()+'\nstatic void polish(')
rep('   anneal(cur,rng,TL*0.865,0.7);','''   anneal(cur,rng,TL*atof(envs("START",".78")),0.7);
   if(!BEST.p.empty()){cur=BEST;tunnel(cur,rng,TL*atof(envs("END",".89")));}''')
Path('lab.cpp').write_text(s)
