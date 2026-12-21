exec(open('build7.py').read().rsplit("put('lab.cpp')",1)[0])
s=s.replace(' const double live=.62,kept=1.4,rho=.27,lambda=.05;', ''' const double live=atof(envs("LIVE",".62")),kept=atof(envs("KEPT","1.4")),rho=.27,lambda=.05;''')
rep(' double fraction=0;', ''' double fraction=0;
 const double debt=atof(envs("HEAL","1")),late=atof(envs("LATE",".45")),curve=atof(envs("CURVE","1"));
 widthT=atoi(envs("TRACK","10"));''')
rep(' double rate=(accepted-last)/8192.0;', ' double rate=(accepted-last)/8192.0;')
rep('pow(decay,frac*cooldown);','pow(decay,pow(frac,curve)*cooldown);')
rep('d+coin*(1+back),price,pressure,rng','d+coin*(back+debt+(late-1)*fraction),price,pressure,rng')
rep('if(((r>>48)&3)==0&&recent.count>=4)', 'if(int((r>>48)&31)<widthT&&recent.count>=4)')
s=s.replace('envs("RATE","256")','envs("RATE","384")').replace('envs("WHEN",".15")','envs("WHEN",".06")').replace('envs("SK","4")','envs("SK","5")').replace('envs("REV","4")','envs("REV","5")').replace('envs("NK","48")','envs("NK","60")')
pre("static inline bool quick(","static int widthT;")
put('lab.cpp')
