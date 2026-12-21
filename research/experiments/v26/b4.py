exec(open('base.py').read())
pre('static int nextK,stepK;', '''static double weightR,limitR,pruneR,scal;
static ll oldKey[24];
static int closure,prevDepth;''')
pre(' nextK=48;stepK=4;', ''' weightR=atof(envs("WR",".62"));limitR=atof(envs("LIM",".5"));pruneR=atof(envs("PR",".7"));scal=.001+38*min(.01,s.invQG);
 layers=atoi(envs("DP","4"));origin=atof(envs("STA",".42"));recovery=atof(envs("BO","2.2"));
 closure=atoi(envs("CL","1"));''')
rep(' nextK=48;stepK=4;', ' nextK=atoi(envs("NK","36"));stepK=atoi(envs("SK","3"));')
rep(' int old=w.before(m);\n auto no=', ''' int old=w.before(m);
 oldKey[depth]=s.cost+s.Gi*366019LL+s.Ei*3780123LL;
 if(depth==layers||!depth)prevDepth=depth;
 auto no=''')
rep('  double best=depth?-extension:0.,remain=0;', '''  double best=depth?-extension:0.,remain=0;
  double bound=depth?-extension-limitR*scal:0.;
  double ceiling=depth?pruneR*scal:0.;''')
rep('   if(rem+pressure*d<=best)continue;', '   if(rem+pressure*d<=bound)continue;')
rep('   if(p==w.forbidden||rem<=pressure*p+best)continue;', '   if(p==w.forbidden||rem<=pressure*p+bound)continue;')
rep('   if(gain<=best||!precedenceBlock(s,h))continue;','''   if(gain<=bound)continue;
   ll key=s.cost+h.dC+(s.Gi+h.dGi)*366019LL+(s.Ei+h.dEi)*3780123LL;
   int ix=depth;while(ix<=prevDepth&&oldKey[ix]!=key)ix++;
   if(ix<=prevDepth)continue;
   if(gain>0){if(!precedenceBlock(s,h))continue;}
   else{
    auto weak=[&](int x,int y){
     if(x==N||y==N)return 0.;
     double q=closure?res[x]+bid[y]:scal*.55;
     return q-sv(x,y)*s.invQG+.002*rv(x,y);
    };
    double opt=max({weak(i1,j2),weak(i2,j3),weak(i3,j1)});
    gain+=min(ceiling,weightR*opt);
    if(gain<=best||!precedenceBlock(s,h))continue;
    best=gain;more=h;remain=val;bound=max(bound,best-ceiling);continue;
   }''')
rep('   best=gain;more=h;remain=val;\n','')
rep('const double lose=2.2;', 'const double lose=atof(envs("X","2.2"));')
rep('const double ramp=4,pivot=.15;', 'const double ramp=atof(envs("Y","4")),pivot=.15;')
pre(' BADN=0;\n}', ''' if(getenv("LOG"))fprintf(stderr,"%ld/%ld",accepted,iters);''')
put("lab.cpp")
