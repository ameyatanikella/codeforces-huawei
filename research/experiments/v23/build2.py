from pathlib import Path
exec(Path("build1.py").read_text().split("rep('static void polish")[0])
rep('static void polish(',Path('zone.inc').read_text().replace('static bool zone;','')+'\nstatic void polish(')
rep('   anneal(cur,rng,TL*0.865,0.7);','''   anneal(cur,rng,TL*atof(envs("START",".68")),0.7);
   if(!BEST.p.empty()&&N>=30){cur=BEST;regional(cur,rng,TL*atof(envs("END",".92")));}''')
Path('lab.cpp').write_text(s)
