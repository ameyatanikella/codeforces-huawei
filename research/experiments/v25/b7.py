exec(open('base.py').read())
pre('static int nextK,stepK;', '''static int layers;
static double origin,extension,recovery;
static long kk[10];''')
rep('const Move&m,double room,double price,double pressure){','const Move&m,double room,double price,double pressure,int depth){')
pre('  int span=limit+n;', '''  double best=depth?-extension:0.,remain=0;
  Move more;''')
cut('   if(rem+pressure*d<=0)continue;', ' Move inv;inv.a=m.a;', '''   if(rem+pressure*d<=best)continue;
   int p=w.delta(s,h,d,no);
   if(p==w.forbidden||rem<=pressure*p+best)continue;
   double val=room+deltaF(s,h,1,price);
   double gain=val-pressure*p;
   if(gain<=best||!precedenceBlock(s,h))continue;
   if(gain>0){applyMove(s,h);w.update(s,h,p);kk[layers-depth]++;return true;}
   best=gain;more=h;remain=val;
  }
  if(more.b&&pairStep(s,w,more,remain,price,pressure,depth-1))return true;
 }
''')
rep(' if(pairStep(s,win,m,d+coin,price,pressure)){', ''' if(pairStep(s,win,m,d+coin,price,pressure,fraction>=origin?layers:0)){''')
pre(' nextK=48;stepK=4;', ''' layers=atoi(envs("DP","2"));origin=atof(envs("START",".45"));recovery=atof(envs("BOUND","2.8"));''')
rep(' nextK=48;stepK=4;',' nextK=atoi(envs("NK","48"));stepK=atoi(envs("SK","4"));')
rep(' invK=4;',' invK=stepK;')
rep('const double lose=2.8;', 'const double lose=atof(envs("X","2.8"));')
rep('const double ramp=2,pivot=.15;', 'const double ramp=atof(envs("RAMP","2")),pivot=atof(envs("WHEN",".15"));')
pre('  Move m;\n  double carry=-1;','''  extension=recovery/invT;''')
pre(' BADN=0;\n}', ''' if(getenv("LOG"))fprintf(stderr,"%ld/%ld/%ld/%ld/%ld/%ld",kk[0],kk[1],kk[2],kk[3],accepted,iters);''')
put("lab.cpp")
