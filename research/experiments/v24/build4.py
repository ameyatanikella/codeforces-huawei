exec(open('build2.py').read().rsplit("put('lab.cpp')",1)[0])
rep('static int nextK,stepK;', '''static int nextK,stepK,layer,seq;
static double tunnel,tenure;''')
rep('double pressure,RNG&r){\n int old=w.before(m);','double pressure,RNG&r,int depth){\n int old=w.before(m);')
rep('  int u=s.p[g-1];int limit=', '''  Move pending;
  double high=-tunnel,credit=0;
  int u=s.p[g-1];int limit=''')
rep('int len=t>=2*limit?1+r.range(6):1+r.range(3);','int len=seq?1+t/(limit*2):t>=2*limit?1+r.range(6):1+r.range(3);')
rep('   if(rem+pressure*d<=0)continue;','''   if(rem+pressure*d<=(depth?high:0))continue;''')
rep('   if(p==w.forbidden||rem<=pressure*p||!precedenceBlock(s,h))continue;', '''   if(p==w.forbidden||rem-pressure*p<=(depth?high:0)||!precedenceBlock(s,h))continue;
   if(rem<=pressure*p){
    high=rem-pressure*p;credit=rem;pending=h;
    continue;
   }''')
rep('  }\n }\n Move inv;', '''  }
  if(depth&&pending.b&&pairStep(s,w,pending,credit,price,pressure,r,depth-1))return true;
 }
 Move inv;''')
rep('m,d+coin*(1+back),price,pressure,rng)', 'm,d+coin*(1+back),price,pressure,rng,layer)')
pre(' const int liftR=', ''' layer=atoi(envs("DEEP","2"));seq=atoi(envs("SEQ","0"));tenure=atof(envs("BARRIER","1.3"));''')
pre('  Move m;\n  double carry=-1;','''  tunnel=tenure/invT;''')
s=s.replace('envs("BR","9")','envs("BR","14")').replace('envs("X","1.95")','envs("X","2.3")').replace('envs("SK","5")','envs("SK","6")')
put('lab.cpp')
