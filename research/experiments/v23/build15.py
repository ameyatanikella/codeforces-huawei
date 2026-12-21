from pathlib import Path
s=Path('candidate.cpp').read_text()
s=s.replace('static State stash',Path('cone.inc').read_text()+'\nstatic State stash')
s=s.replace(' const int chance=4;', ''' const int chance=4;
 const int liftR=atoi(envs("LIFT","5")),early=atoi(envs("EARLY","0"));
 maxBlock=atoi(envs("LIMIT","3"));extendC=atoi(envs("GROW","0"));exploreC=atoi(envs("EXPL","0"));''')
s=s.replace('   if(d+coin+pressure*old<=0)continue;', '''   if(early&&!m.type&&int(rng.s>>50&1023)<early){
    if(lift(s,m,win,coin,price,pressure,rng)){accepted++;if(!win.total)offerBest(s);continue;}
   }
   if(d+coin+pressure*old<=0)continue;''')
s=s.replace('precedenceBlock(s,m)))continue;', '''precedenceBlock(s,m))){
    if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){
     accepted++;if(!win.total)offerBest(s);
    }
    continue;
   }''')
s=s.replace(' BADN=0;\n}', ''' if(getenv("LOG"))fprintf(stderr,"%d/%d",shiftsC,triesC);
 BADN=0;
}''')
Path('lab.cpp').write_text(s)
