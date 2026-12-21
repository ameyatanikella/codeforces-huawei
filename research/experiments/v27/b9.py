exec(open('b7.py').read().rsplit('put("lab.cpp")',1)[0])
pre('static unsigned short dead', '''static float model[505][505];
static double learnR,costR,rewardR;''') if False else None
pre('static unsigned short dead[505][505];','''static float model[505][505];
static double learnR,costR,rewardR;''')
pre(' const double lose=2.4;', ''' learnR=atof(envs("LR",".33"));costR=atof(envs("CL","1"));rewardR=atof(envs("REW","3"));''')
rep('    if(uint16_t(tick-dead[x][y])<timeoutR)gain-=caution*scal;', '''    if(focus==4)x=i3,y=j1;
    if(focus==5)x=u,y=v;
    if(focus==6)x=s.p[C],y=s.p[L];
    unsigned age=uint16_t(tick-dead[x][y]);
    if(age<unsigned(timeoutR))gain+=model[x][y]*(1.-double(age)/timeoutR)*caution*scal;''')
rep('    best=gain;more=h;remain=val;arg1=x;arg2=y;bound=max(bound,best-ceiling);','    best=gain;more=h;remain=val;arg1=x;arg2=y;bound=max(bound,best-ceiling-rewardR*caution*scal);')
rep('    if(gain<=best)continue;\n    int x=i1,y=j2;', '    if(gain+rewardR*caution*scal<=best)continue;\n    int x=i1,y=j2;')
rep('   if(chainStep(s,w,more,remain,price,pressure,depth-1))return true;\n   dead[arg1][arg2]=tick;', '''   bool ok=chainStep(s,w,more,remain,price,pressure,depth-1);
   float& y=model[arg1][arg2];
   unsigned age=uint16_t(tick-dead[arg1][arg2]);
   y=(1-learnR)*max(0.,1.-double(age)/timeoutR)*y+learnR*(ok?rewardR:-costR);
   dead[arg1][arg2]=tick;
   if(ok)return true;''')
s=s.replace('"LIFE","6"','"LIFE","74"').replace('"CT",".35"','"CT",".25"')
put("lab.cpp")
