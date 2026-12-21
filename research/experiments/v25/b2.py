exec(open('base.py').read())
pre('static int nextK,stepK;', '''static int secondK,choose,addK,tries;
static long good,first,second;''')
pre(' nextK=48;stepK=4;', ''' secondK=atoi(envs("OTHER","1"));choose=atoi(envs("TOP","1"));addK=atoi(envs("ADD","0"));tries=atoi(envs("TR","0"));''')
rep(' nextK=48;stepK=4;',' nextK=atoi(envs("NK","48"));stepK=atoi(envs("SK","4"));')
rep(' invK=4;',' invK=stepK;')
rep('const double lose=2.8;', 'const double lose=atof(envs("X","2.8"));')
rep('const double ramp=2,pivot=.15;', 'const double ramp=atof(envs("RAMP","2")),pivot=atof(envs("WHEN",".15"));')
rep(' int g=-1;double low=1e5;', ' int g=-1,other=-1;double low=1e5,lo2=1e5;')
rep('  if(z<low)g=k,low=z;', '''  if(z<low)other=g,lo2=low,g=k,low=z;
  else if(z<lo2)other=k,lo2=z;''')
rep(' if(g>0){\n  int u=s.p[g-1]', ''' Move opt;int pen=0,count=0;double score=0;
 ++good;
 for(int d0=0;d0<=secondK&&g>0;d0++,g=other){
  int u=s.p[g-1]''')
rep('  for(int t=0;t<nextK&&span;++t){', '''  int bound=d0&&tries?tries:nextK;
  for(int t=0;t<bound&&span;++t){''')
rep('   if(rem+pressure*d<=0)continue;', '   if(rem+pressure*d<=score)continue;')
rep('   if(p==w.forbidden||room+deltaF(s,h,1,price)<=pressure*p||!precedenceBlock(s,h))continue;\n   applyMove(s,h);w.update(s,h,p);return true;\n  }\n }','''   double val=room+deltaF(s,h,1,price)-pressure*p;
   if(p==w.forbidden||val<=score||!precedenceBlock(s,h))continue;
   if(d0)second++;else first++;
   score=val;opt=h;pen=p;
   if(++count>=choose){applyMove(s,h);w.update(s,h,p);return true;}
  }
 }
 if(score>0){applyMove(s,opt);w.update(s,opt,pen);return true;}''')
rep('   applyMove(s,m);\n   win.update(s,m,diff);','''   if(!m.type&&int((rng.s>>40)&15)<addK&&fraction>=pivot&&pairStep(s,win,m,.0,price,pressure)){
    accepted++;if(!win.total)offerBest(s);continue;
   }
   applyMove(s,m);
   win.update(s,m,diff);''')
pre(' BADN=0;\n}', ''' if(getenv("LOG"))fprintf(stderr,"%ld/%ld/%ld/%ld/%ld",first,second,good,accepted,iters);''')
put("lab.cpp")
