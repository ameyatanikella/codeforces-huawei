rep('static bool chainStep', '''static long entries,hits,attempts,eligible;
struct Memo { unsigned long long key;int batch;float credit; };
static Memo seen[1<<16];
static bool chainStep''')
rep(' int old=w.before(m);',' ++entries;int old=w.before(m);')
rep(' double fraction=0;', ''' const int life=atoi(envs("LIFE","4")),narrow=atoi(envs("NARROW","1")),exact=atoi(envs("CHECK","0"));
 const double mul=atof(envs("MUL","1."));
 unsigned serial=0;
 double fraction=0;''')
rep('    if(d+grant>bump&&precedenceBlock(s,m)){','''    if(d+grant>bump&&precedenceBlock(s,m)){
     ++attempts;
     unsigned long long h=s.p[m.a]+512*(s.p[m.b]+512*s.p[m.c]);
     if(narrow)h=(h<<27)+(s.at(m.a-1)+1)+512*(s.p[m.b-1]+512*(s.at(m.c+1)+1));
     h*=11995408973635179863ULL;
     auto& note=seen[h>>48];
     int batch=exact?int(serial):tick;
     if(note.key==h&&batch-note.batch<life){
      ++hits;
      if(note.credit>=coin*mul){++eligible;return;}
     }
     note={h,batch,float(coin)};''')
rep('++accepted;if(!win.total)offerBest(s);','note.batch=-999999;++serial;++accepted;if(!win.total)offerBest(s);')
rep('accepted++;if(!win.total)offerBest(s);','++serial;accepted++;if(!win.total)offerBest(s);')
rep('  accepted++;\n  if(!win.total','  ++serial;accepted++;\n  if(!win.total')
rep(' closeWindows();\n offerBest(s);',' fprintf(stderr,"%ld %ld %ld %ld %ld\\n",iters,attempts,hits,eligible,entries);\n closeWindows();\n offerBest(s);')
