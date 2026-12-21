rep('static bool chainStep','''struct Tried{uint64_t signature;int at,visits;};
static Tried tries[32768];
static int offsetK,rankK,runs;
static long entries,hits,winHits,possible;
static bool chainStep''')
rep(' int old=w.before(m);',' ++entries;int old=w.before(m);')
rep(' double fraction=0;', ''' const int life=atoi(envs("LIFE","65")),kind=atoi(envs("KIND","1")),narrow=atoi(envs("FINE","1"));
 double fraction=0;''')
rep('    int z=(t>>1)%span;', '    int z=(t>>1)%span;')
rep('    if(z<limit)j=s.pos[PREF[u*24+z]&65535];','''    if(z<limit)j=s.pos[PREF[u*24+z+(PREFN[u]>=limit+rankK?rankK:0)]&65535];''')
rep('    else i=s.pos[invQ[v][z-limit]]+1;','    else i=s.pos[invQ[v][z-limit+(nr[v]>=n+rankK?rankK:0)]]+1;')
rep('int len=1+t/(2*span);','int len=1+offsetK+t/(2*span);')
rep('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     // Different choices of bridge length expose different third cuts.
     // Key by ordered endpoints of the three removed arcs. Entries
     // select a neighborhood only and can expire after a short time.
     uint64_t h=s.p[m.a]+512*(s.p[m.b]+512*s.p[m.c]);
     if(narrow)h=(h<<27)+(s.at(m.a-1)+1)+512*(s.p[m.b-1]+512*(s.at(m.c+1)+1));
     h*=11995408973635179863ULL;
     auto& note=tries[h>>49];
     int v=note.signature==h&&tick-note.at<life?note.visits:0;
     note={h,tick,v+1};
     possible++;hits+=v>0;offsetK=rankK=0;
     if(v){
      if(kind==1)offsetK=v%4;
      if(kind==2)rankK=(v%3)*3;
      if(kind==3)offsetK=(v&1),rankK=((v>>1)%3)*3;
      if(kind==4)offsetK=(v%5<2?0:v%5-1);
      if(kind==5)offsetK=v%3;
     }
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      winHits+=v>0;note.at=-100000;''')
rep(' closeWindows();\n offerBest(s);',' fprintf(stderr,"%ld %ld %ld %ld %ld\\n",iters,possible,hits,winHits,entries);\n closeWindows();\n offerBest(s);')
s=s.replace('offsetK,rankK,runs','offsetK,rankK')
