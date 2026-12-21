from pathlib import Path
s=Path('base.cpp').read_text()
s=s.replace('static void anneal(','''static State bank[128];static int records=0;
static void anneal(''')
s=s.replace('      recent.save(peak);','''      recent.save(peak);
      if(!(iters&262143))bank[(records++)%128]=peak;''')
s=s.replace('static void diagram(',Path('splice.inc').read_text()+'\nstatic void diagram(')
i=s.index('   anneal(cur,rng,TL*0.865')
j=s.index('   const double maomStop=',i)
s=s[:i]+'''   const double frac=atof(envs("CUT",".866")),end=atof(envs("END",".94"));
   const int stride=atoi(envs("STRIDE","2")),limit=atoi(envs("LIMIT","500")),back=atoi(envs("BACK","0"));
   anneal(cur,rng,TL*frac,0.7);
   cur=BEST.p.empty()?cur:BEST;
   int n=0,c=0;
   double was=BEST_F;
   for(int k=0;k<min(128,records)&&elapsed()<TL*end&&!BEST.p.empty();k+=stride){
    int i=(records-1-k)%128;
    if(back&&n%2){
     State b=bank[i];
     splice(b,cur,TL*end,limit,1);
     cur=BEST;
    }else c+=splice(cur,bank[i],TL*end,limit,1);
    n++;
   }
   if(getenv("LOG"))fprintf(stderr,"%.7f %d %d",BEST_F-was,n,c);
   exchangeSearch(cur,rng,TL*.956,lagMu);
   cur=BEST.p.empty()?cur:BEST;
   alternate.assign(N,-1);
   if(records)for(int k=1;k<N;++k)alternate[bank[(records-1)%128].p[k-1]]=bank[(records-1)%128].p[k];
'''+s[j:]
Path('lab.cpp').write_text(s)
