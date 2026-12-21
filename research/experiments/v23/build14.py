from pathlib import Path
exec(Path('build13.py').read_text().split("\nPath('lab.cpp')")[0])
insert('static void anneal(','''static State stash[64];
static int ns=0;''')
rep('      recent.save(peak);','      recent.save(peak);if(!(iters&524287))stash[ns++%64]=peak;')
insert('static void diagram(',Path('splice.inc').read_text())
rep('   int loops=0,count=0;', '''   int loops=0,count=0;
   double start=BEST_F;
   if(N>=50&&!BEST.p.empty()){
    const double f=atof(envs("ARCH",".937"));
    for(int j=0;j<min(ns,64)&&elapsed()<TL*f;j+=2)
     splice(cur,stash[(ns-1-j)%64],TL*f,153,1.);
   }
   if(getenv("LOG"))fprintf(stderr," ae%.8f",BEST_F-start);''')
s=s.replace('envs("CUT",".922")','envs("CUT",".905")').replace('envs("FQ","13")','envs("FQ","13")')
rep(' if(heat>.5)edgePrices(1.0/max(1.0,Qsum+s.G));',' if(heat>.5&&N>=50)edgePrices(1.0/max(1.0,Qsum+s.G));')
rep(' if(N>=2&&!exact){',' if(N>=2&&!exact){')
rep('   anneal(cur,rng,TL*cutoff,0.7);','   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);')
Path('lab.cpp').write_text(s)
