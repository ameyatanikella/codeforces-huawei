from pathlib import Path
exec(Path('build9.py').read_text().split("\nPath('lab.cpp')")[0])
insert('static void diagram(',Path('chart.inc').read_text())
replace_section('   anneal(cur,rng,TL*0.865','   const double maomStop=', '''   double cutoff=atof(envs("CUT",".91")),until=atof(envs("UNTIL",".963"));
   int len=atoi(envs("SPAN","22")),cap=atoi(envs("CAP","3")),skip=atoi(envs("SKIP","1"));
   anneal(cur,rng,TL*cutoff,0.7);
   cur=BEST.p.empty()?cur:BEST;
   int loops=0,count=0;
   double val=BEST_F;
   while(!BEST.p.empty()&&elapsed()<TL*until){
    int x=chart(cur,rng,len,cap,loops?2+rng.range(3):skip,TL*until,1.);
    if(x<0)break;
    loops++;count+=x;
   }
   if(getenv("LOG"))fprintf(stderr," C%d/%d/%.8f",loops,count,BEST_F-val);
   exchangeSearch(cur,rng,TL*.979,lagMu);
   cur=BEST.p.empty()?cur:BEST;
   alternate.assign(N,-1);
''')
s=s.replace('envs("CHANCE","12")','envs("CHANCE","8")').replace('envs("LIVE","1")','envs("LIVE",".62")').replace('envs("CH",".16")','envs("CH",".12")')
Path('lab.cpp').write_text(s)
