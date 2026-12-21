rep('static bool chainStep','''struct Trail{unsigned sig;int stamp;};
static Trail trail[65536];
static int variant,shiftK;
static long counters[5];
static bool chainStep''')
rep(' int old=w.before(m);',' ++counters[1];int old=w.before(m);')
rep(' double fraction=0;', ''' const int life=atoi(envs("LIFE","35")),kind=atoi(envs("KIND","1"));
 const double rest=atof(envs("REST","0."));
 double fraction=0;''')
cut('  int trials=span?nextK:0;', '   if(h.a==m.a', '''  int trials=span?nextK:0;
  int r=0,len=1;
  for(int t=0;t<trials;t+=2){
   int z=(limit==n?r/2+((r&1)?limit:0):r);
   if(++r==span){r=0;}
   int i=g,j=g;
   if(z<limit){
    int q=z+(PREFN[u]>=limit+shiftK?shiftK:0);
    j=s.pos[PREF[u*24+q]&65535];
   }else{
    int q=z-limit+(nr[v]>=n+shiftK?shiftK:0);
    i=s.pos[invQ[v][q]]+1;
   }
   int size=len;if(!r)++len;
   if(j==i||j==i-1)continue;
   int a=min(i,j),b=max(i,j);
   for(int side=0;side<=1;side++){
    Move h;
    if(i>j){
     h.a=a;h.c=b-1;
     h.b=side?min(b-1,a+size):max(a+1,b-size);
    }else if(side){
     if(b==N)continue;
     h.a=a;h.b=b;h.c=min(N,b+size)-1;
    }else{
     if(a==0)continue;
     h.a=max(0,a-size);h.b=a;h.c=b-1;
    }
''')
rep('  if(more.b){','  }\n  if(more.b){')
rep('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     // For a recurring fragment request, use the past failure to choose
     // between the first list of candidate arcs and a fresh batch.
     unsigned h=(s.p[m.a]+512u*(s.p[m.b]+512u*s.p[m.c]))*2654435769u;
     Trail& j=trail[h>>16];
     bool same=j.sig==h&&tick-j.stamp<life;
     ++counters[0];shiftK=0;
     if(same){
      ++counters[2];
      if(kind==1||(kind==2&&coin<rest*scal)||(kind==3&&(rng.s&64)))return;
      shiftK=kind==4?3:5;
     }
     j={h,tick};
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      counters[3]+=same;j.stamp=-100000;''')
rep(' closeWindows();\n offerBest(s);',' fprintf(stderr,"%ld %ld %ld %ld %ld\\n",iters,counters[0],counters[1],counters[2],counters[3]);\n closeWindows();\n offerBest(s);')
s=s.replace('variant,shiftK','shiftK')
