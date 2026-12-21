exec(open('core.py').read())
pre(' const double lose=2.4;', ''' const double grantW=atof(envs("W",".84")),startCredit=atof(envs("AT",".49")),gateW=atof(envs("G",".6")),radiusW=atof(envs("R","1.5"));
 const int freq=atoi(envs("FR","16"));''')
rep('    if(d+grant>bump&&precedenceBlock(s,m)){','''    if(fraction>=startCredit&&d+grant<=bump&&int((rng.s>>34)&15)<freq){
     if(d+grant+radiusW*scal<=bump)return;
     auto loss=[&](int a,int b){
      if(a<0||b>=N)return 0.;
      int x=s.p[a],y=s.p[b];uint32_t e=junction[x][y];
      return res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002;
     };
     double opt=max({loss(m.a-1,m.b),loss(m.c,m.a),loss(m.b-1,m.c+1)});
     grant=gateW*grant+grantW*opt;
    }
    if(d+grant>bump&&precedenceBlock(s,m)){''')
put("lab.cpp")
