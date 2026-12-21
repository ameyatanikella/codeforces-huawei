from pathlib import Path
exec(Path('r8.py').read_text().split("Path('lab.cpp')")[0])
insert('static void anneal(','''static State bank[96];static int records=0;
'''+Path('twin.inc').read_text())
rep('recent.save(peak);','''recent.save(peak);
      if((iters&262143)==0)bank[records++%96]=peak;''')
rep('anneal(cur,rng,TL*0.865,0.7);','''double cut=atof(envs("CUT",".884"));
   anneal(cur,rng,TL*cut,0.7);
   double startG=BEST_F;int tried=0;
   int cross=atoi(envs("CROSS","1")),width=atoi(envs("BAND","64"));
   if(cross&&!BEST.p.empty()&&N>=50){
    int R=min(96,records);
    State z=BEST;
    for(int i=0;i<2*R&&elapsed()<TL*.952;++i){
     int k=(records-1-i/2)%96;
     twin(z,bank[k],i&1,TL*.952,width,1);tried++;
    }
   }
   if(getenv("LOG"))fprintf(stderr," merge%.7f/%d ",BEST_F-startG,tried);''')
rep('exchangeSearch(cur,rng,TL*0.90,lagMu);','exchangeSearch(cur,rng,TL*.972,lagMu);')
rep('anneal(b2,rng,TL*0.922,0.28,lagMu);','if(N<30)anneal(b2,rng,TL*0.922,0.28,lagMu);')
rep('TL*0.945,lagMu','TL*0.975,lagMu')
s=s.replace('envs("SOFT",".85")','envs("SOFT",".96")').replace('envs("EXTRA","1")','envs("EXTRA",".45")').replace('envs("CH","1")','envs("CH",".15")')
Path('lab.cpp').write_text(s)
