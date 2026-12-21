inject('static int nextK,stepK;', '''
// Gate repeated attempts to rebuild the same join. A failed attempt
// should be short-lived when the path is still changing quickly.
static int failed[505][505],period=atoi(envs("PERIOD","1")),damp=atoi(envs("DAMP","1"));
static double work=atof(envs("WORK","1")),taxR=atof(envs("TAX",".4")),tilt=atof(envs("TILT","0")),local=atof(envs("LOCAL","0"));
static int smallK=atoi(envs("SMALL","3")),largeK=atoi(envs("LARGE","5"));
static int spanK=atoi(envs("SPAN","6")),gcnt=atoi(envs("GAPC","256"));
static int ca=atoi(envs("CA","4")),li=atoi(envs("LI","5"));''')
change('if(v==w.forbidden)return false;','''if(v==w.forbidden||room-v*pressure< -taxR*scal-1.4*extension)return false;''')
change('if(z<low)g=k,low=z;','z-=tilt*(res[x]+bid[y]);if(z<low)g=k,low=z;')
change('const int chance=8, GRate=256;', 'const int chance=8, GRate=gcnt;')
change('rare=13;activeP=4;oldP=4;GAP=6;coalP=5;','rare=13;activeP=4;oldP=ca;GAP=6;coalP=li;')
change('   if(N>=20&&(iters&16383)==0){', '''   invK=stepK=frac<.52?smallK:largeK;nextK=stepK*spanK;
   if(N>=20&&(iters&16383)==0){''')
change('if(d+grant>bump&&precedenceBlock(s,m)){','''if(d+grant*work>bump&&precedenceBlock(s,m)){
     int a=s.p[m.a],b=s.p[m.c];
     if(period&&tick-failed[a][b]<period&&((rng.s>>23)&7))return;''')
change('++accepted;if(!win.total)offerBest(s);\n     }','++accepted;if(!win.total)offerBest(s);\n     }else if(period)failed[a][b]=tick;')
change('int u=int((iters>>8)%N);','int u=int((iters>>8)%N);')
change('double nextMerge=.625,','double nextMerge=.625,') if False else None
change('double nextMerge=.625;', 'double nextMerge=.625+.16*local;')
change('nextMerge+=.085;', 'nextMerge+=.085+.05*local;')
change('if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));', 'if(net.n)net.solve(cur,min(TL*.968,tm+TL*0.05),max(0,net.n-int(3840-1900*local)));')
change('if(mainPass&&shortlist)net.save(s,frac);','if(mainPass&&shortlist)net.save(s,frac);')
