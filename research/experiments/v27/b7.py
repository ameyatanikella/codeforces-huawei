exec(open('b5.py').read().rsplit('put("lab.cpp")',1)[0])
pre('static int nextK,stepK;', '''static int tick,timeoutR,focus;
static double caution;
static unsigned short dead[505][505];''')
pre(' const double lose=2.4;', ''' caution=atof(envs("CT",".35"));timeoutR=atoi(envs("LIFE","6"));focus=atoi(envs("FOC","1"));''')
pre('   if(t>deadline)break;\n   double frac=(t-start)*invDur;fraction=frac;', '''   tick=int((iters>>10)&65535);''')
rep('  Move more;\n  int span=limit+n;', '''  Move more;int arg1=N,arg2=N;
  int span=limit+n;''')
rep('    gain+=min(ceiling,weightR*opt);','''    gain+=min(ceiling,weightR*opt);
    if(gain<=best)continue;
    int x=i1,y=j2;
    if(weak(i2,j3)==opt)x=i2,y=j3;
    if(weak(i3,j1)==opt)x=i3,y=j1;
    if(focus==2)x=i1,y=j2;
    if(focus==3)x=s.p[L],y=s.p[D-1];
    if(uint16_t(tick-dead[x][y])<timeoutR)gain-=caution*scal;''')
rep('    best=gain;more=h;remain=val;bound=', '    best=gain;more=h;remain=val;arg1=x;arg2=y;bound=')
rep('  if(more.b&&chainStep(s,w,more,remain,price,pressure,depth-1))return true;', '''  if(more.b){
   if(chainStep(s,w,more,remain,price,pressure,depth-1))return true;
   dead[arg1][arg2]=tick;
  }''')
put("lab.cpp")
