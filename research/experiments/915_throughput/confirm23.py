from pathlib import Path
s=Path('span23.cpp').read_text().replace('static int reach=atoi(envs("TUNE","1"));','static bool unlocked;').replace('double best=-scal*(reach==1?.26:reach==2?.58:.92);','double best=unlocked?-.58*scal:0.;').replace('   anneal(cur,rng,','   unlocked=WARM==0;anneal(cur,rng,')
s=s.replace('if(ans.value<=0){','if(ans.value<=0){')
for a,b in [('static uint16_t netEdgeFreq','LX\nstatic void polish('),('static void considerRoute','HX\nAI VF sum8'),('static inline double wEdge','static double smithRatio')]:
 s=s[:s.index(a)]+s[s.index(b,s.index(a)):]
Path('confirm23.cpp').write_text(s)
