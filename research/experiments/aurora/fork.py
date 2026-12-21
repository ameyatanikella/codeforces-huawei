# One alternate branch per attempted chain. When the best descendant
# fails, the route and all its penalties are already rolled back.
inject('static bool chainStep(', 'static bool retried;')
inject(' int old=w.before(m);\n oldKey[depth]', ' if(depth==prevDepth)retried=false;')
change('  Move more;int arg1=N,arg2=N;', '''  Move more,backup;int arg1=N,arg2=N;
  const bool branch=depth&&depth==prevDepth;
  double second=best,credit=0.;''')
change('    if(gain<=best)continue;\n    int x=s.p[L]', '    if(gain<=(branch?second:best))continue;\n    int x=s.p[L]')
change('    if(gain<=best||!precedenceBlock(s,h))continue;', '''    if(gain<=(branch?second:best)||!precedenceBlock(s,h))continue;''')
change('    best=gain;more=h;remain=val;arg1=x;arg2=y;bound=max(bound,best-ceiling);', '''    if(gain>best){
     if(branch)backup=more,second=best,credit=remain;
     best=gain;more=h;remain=val;arg1=x;arg2=y;
    }else if(h.a!=more.a||h.b!=more.b||h.c!=more.c){
     backup=h;second=gain;credit=val;
    }
    bound=max(bound,(branch?second:best)-ceiling);''')
change('   dead[arg1][arg2]=tick;', '''   dead[arg1][arg2]=tick;
   if(backup.b&&!retried){
    retried=true;
    if(chainStep(s,w,backup,credit,price,pressure,depth-1))return true;
   }''')
