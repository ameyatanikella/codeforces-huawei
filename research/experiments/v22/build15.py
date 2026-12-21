from pathlib import Path
exec(Path('build13.py').read_text().split("Path('lab.cpp')")[0])
exec("rep('int type=0"+Path('setup_four.py').read_text().split("rep('int type=0")[1].split("insert(' const bool adapt")[0])
insert('static void anneal(', 'static State bank[128];static int records=0;')
rep('      recent.save(peak);','''      recent.save(peak);
      if(!(iters&262143))bank[(records++)%128]=peak;''')
rep(' const int speed=', ''' const int mode=atoi(envs("MODE","3")),near=atoi(envs("NEAR","1")),ratio=atoi(envs("FA","6"));
 const int speed=''')
rep('  if(shortlist&&int(rng.s>>60)<speed)', '''  if(shortlist&&int((rng.s>>46)&15)<near){
   int a=rng.range(N-1),w=min(N-a-1,4+rng.range(46));m.a=a;m.c=a+1+rng.range(w);
   m.b=(rng.next()&1)?a+1+rng.range(min(6,m.c-a)):m.c-rng.range(min(6,m.c-a));
   deltaBlock(s,m);
  }else if(shortlist&&int(rng.s>>60)<mode){if(!four(s,rng,m,4,ratio))continue;}
  else if(shortlist&&int(rng.s>>60)<speed)''')
insert('static void diagram(',Path('splice.inc').read_text())
i=s.index('   anneal(cur,rng,TL*0.865')
j=s.index('   const double maomStop=',i)
s=s[:i]+'''   const double frac=atof(envs("CUT",".915")),end=atof(envs("END",".945"));
   const int stride=atoi(envs("STRIDE","4")),limit=atoi(envs("LIMIT","155"));
   anneal(cur,rng,TL*frac,0.7);
   cur=BEST.p.empty()?cur:BEST;
   int n=0,c=0;
   double was=BEST_F;
   for(int k=0;k<min(128,records)&&elapsed()<TL*end&&!BEST.p.empty();k+=stride){
    int i=(records-1-k)%128;
    c+=splice(cur,bank[i],TL*end,limit,1);
    n++;
   }
   if(getenv("LOG"))fprintf(stderr," %.7f %d %d",BEST_F-was,n,c);
   exchangeSearch(cur,rng,TL*.963,lagMu);
   cur=BEST.p.empty()?cur:BEST;
   alternate.assign(N,-1);
   if(records)for(int k=1;k<N;++k)alternate[bank[(records-1)%128].p[k-1]]=bank[(records-1)%128].p[k];
'''+s[j:]
for a,b in [('SPEED","14','SPEED","15'),('SOFT",".94','SOFT",".96'),('WT",".28','WT",".15'),('FEE",".7','FEE",".95'),('SHOVE",".026','SHOVE",".012'),('LOCK",".2','LOCK",".08'),('REC",".1','REC",".03')]:s=s.replace(a,b)
Path('lab.cpp').write_text(s)
