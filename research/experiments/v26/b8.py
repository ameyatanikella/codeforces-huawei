exec(open('b7.py').read().rsplit('put("lab.cpp")',1)[0])
pre('static int nextK,stepK;', '''static int extraNodes,altN,splitD;static double bandW;''')
pre(' const int liftR=5;', ''' altN=atoi(envs("NODES","2"));splitD=atoi(envs("SPLIT","2"));bandW=atof(envs("BAND",".4"));''')
rep('     prevDepth=fraction>=origin?layers:0;', '''     prevDepth=fraction>=origin?layers:0;extraNodes=altN;''')
rep('  Move more;', '''  Move more,other;double second=best,rem2=0;
  bool split=extraNodes&&depth&&depth+splitD>layers;''')
rep('    if(gain<=best||!precedenceBlock(s,h))continue;\n    best=gain;more=h;remain=val;bound=max(bound,best-ceiling);continue;', '''    if(gain<=(split?second:best)||!precedenceBlock(s,h))continue;
    if(gain>best){
     second=best;other=more;rem2=remain;
     best=gain;more=h;remain=val;
    }else if(more.a!=h.a||more.b!=h.b||more.c!=h.c)second=gain,other=h,rem2=val;
    bound=max(bound,(split?second:best)-ceiling);continue;''')
rep('  if(more.b&&chainStep(s,w,more,remain,price,pressure,depth-1))return true;', '''  if(more.b&&chainStep(s,w,more,remain,price,pressure,depth-1))return true;
  if(split&&other.b&&extraNodes&&best-second<=bandW*scal){
   --extraNodes;
   if(chainStep(s,w,other,rem2,price,pressure,depth-1))return true;
  }''')
s=s.replace('"SKIP","4"','"SKIP","0"')
put("lab.cpp")
