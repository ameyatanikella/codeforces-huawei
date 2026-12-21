from build import *
s=replace(base,'static void anneal(','''long long calls[10],hits[10],steps[10],counts[10];
static void anneal(''')
s=replace(s,'  extension=recovery/invT;', '''  int me=iters%GRate==0?0:(rng.s>>60)<(unsigned)mode?1:(rng.s>>60)<(unsigned)(mode+fq)?((rng.s>>48&15)<chance?2:3):4;
  calls[me]++;
  struct Trial{
   int m,yes;
   long ini;long&ok;clock_t start;
   ~Trial(){
    if(yes){steps[m]+=clock()-start;counts[m]++;}
    hits[m]+=ok>ini;
   }
  };
  int yes=(rng.s>>20&1023)==0;
  Trial trial{me,yes,accepted,accepted,yes?clock():0};
  extension=recovery/invT;''')
s=replace(s,'    if(d+grant>bump&&precedenceBlock(s,m)){','''    if(d+grant>bump&&precedenceBlock(s,m)){
     int ix=me+5;
     calls[ix]++;
     Trial cc{ix,yes,accepted,accepted,yes?clock():0};''')
s=replace(s,' closeWindows();\n offerBest(s);',''' for(int i=0;i<10;i++)fprintf(stderr,"%lld %lld %lld %lld\\n",calls[i],hits[i],counts[i],steps[i]);
 fprintf(stderr,"%.9f %d\\n",elapsed()-start,CLOCKS_PER_SEC);
 closeWindows();
 offerBest(s);''')
save('metereddy',s)
